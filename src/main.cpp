#include "net/Server.h"
#include "http/Router.h"

int main()
{
    // 创建路由对象
    Router router;

    // 注册首页
    router.addRoute(
        "/",
        [](const HttpRequest&,
           HttpResponse& response)
        {
            response.setStatus(200, "OK");
            response.setContentType("text/plain");
            response.setBody(
                "HTTP Server is running\n"
            );
        }
    );

    // 注册健康检查接口
    router.addRoute(
        "/health",
        [](const HttpRequest&,
           HttpResponse& response)
        {
            response.setStatus(200, "OK");
            response.setContentType(
                "application/json"
            );
            response.setBody(
                R"({"status":"ok"})"
            );
        }
    );

    // 注册欢迎信息接口
    router.addRoute(
        "/hello",
        [](const HttpRequest&,
           HttpResponse& response)
        {
            response.setStatus(200, "OK");
            response.setContentType("text/plain");
            response.setBody("Hello World\n");
        }
    );

    Server server(8080);

    return server.start(router);
}
