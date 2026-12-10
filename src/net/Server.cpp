#include "net/Server.h"
#include "http/HttpRequest.h"
#include "http/HttpResponse.h"
#include "http/Router.h"

#include <iostream>
#include <string>
#include <algorithm>
#include <cstdio>
#include <cerrno>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// 接收完整的 HTTP 请求头
static bool readRequestHead(
    int fd, std::string& raw)
{
    constexpr std::size_t MAX_HEADER = 8192;

    char buffer[1024];

    raw.clear();

    while (raw.size() < MAX_HEADER)
    {
        std::size_t capacity = std::min(
            sizeof(buffer),
            MAX_HEADER - raw.size()
        );

        ssize_t n = recv(fd, buffer, capacity, 0);

        if (n > 0)
        {
            raw.append(buffer, n);

            std::size_t pos =
                raw.find("\r\n\r\n");

            if (pos != std::string::npos)
            {
                raw.resize(pos + 4);
                return true;
            }
        }
        else if (n == 0)
        {
            return false;
        }
        else if (errno == EINTR)
        {
            continue;
        }
        else
        {
            perror("recv");
            return false;
        }
    }

    return false;
}

// 完整发送数据
static bool sendAll(
    int fd, const std::string& data)
{
    std::size_t sent = 0;

    while (sent < data.size())
    {
        ssize_t n = send(
            fd,
            data.data() + sent,
            data.size() - sent,
            MSG_NOSIGNAL
        );

        if (n > 0)
        {
            sent += n;
        }
        else if (n == -1 && errno == EINTR)
        {
            continue;
        }
        else
        {
            return false;
        }
    }

    return true;
}

Server::Server(int port)
    : port_(port)
{
}

int Server::start(const Router& router)
{
    int server_fd =
        socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        return 1;
    }

    int opt = 1;

    if (setsockopt(
            server_fd, SOL_SOCKET,
            SO_REUSEADDR, &opt, sizeof(opt)) == -1)
    {
        perror("setsockopt");
        close(server_fd);
        return 1;
    }

    sockaddr_in addr{};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(
            server_fd,
            reinterpret_cast<sockaddr*>(&addr),
            sizeof(addr)) == -1)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 128) == -1)
    {
        perror("listen");
        close(server_fd);
        return 1;
    }

    std::cout << "HTTP Server 1.0\n";

    std::cout << "监听地址: 127.0.0.1:"
              << port_ << std::endl;

    while (true)
    {
        int client_fd = accept(
            server_fd, nullptr, nullptr
        );

        if (client_fd == -1)
        {
            if (errno == EINTR)
                continue;

            perror("accept");
            break;
        }

        std::string raw;

        HttpRequest request;

        HttpResponse response;

        if (readRequestHead(client_fd, raw) &&
            request.parse(raw))
        {
            std::cout << "\nHTTP 请求解析成功\n";

            std::cout << "Method: "
                      << request.getMethod() << "\n";

            std::cout << "Path: "
                      << request.getPath() << "\n";

            // Day 5 核心：交给 Router 处理
            router.handle(request, response);
        }
        else
        {
            std::cout << "HTTP 请求解析失败\n";

            response.setStatus(400, "Bad Request");
            response.setContentType("text/plain");
            response.setBody("Invalid request\n");
        }

        std::string data = response.toString();

        if (!sendAll(client_fd, data))
        {
            std::cerr << "发送响应失败\n";
        }

        close(client_fd);

        std::cout << "客户端连接已关闭"
                  << std::endl;
    }

    close(server_fd);

    return 1;
}
