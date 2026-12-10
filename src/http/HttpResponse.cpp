#include "http/HttpResponse.h"

#include <sstream>

void HttpResponse::setStatus(
    int code,
    const std::string& reason
)
{
    statusCode_ = code;
    reason_ = reason;
}

void HttpResponse::setContentType(
    const std::string& type
)
{
    contentType_ = type;
}

void HttpResponse::setBody(
    const std::string& body
)
{
    body_ = body;
}

std::string HttpResponse::toString() const
{
    std::ostringstream oss;

    // 1. 构造状态行
    oss << "HTTP/1.1 "
        << statusCode_ << " "
        << reason_ << "\r\n";

    // 2. 构造响应头
    oss << "Content-Type: "
        << contentType_ << "\r\n";

    oss << "Content-Length: "
        << body_.size() << "\r\n";

    oss << "Connection: close\r\n";

    // 3. 响应头结束空行
    oss << "\r\n";

    // 4. 添加响应体
    oss << body_;

    // 5. 返回完整响应字符串
    return oss.str();
}
