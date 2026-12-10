#ifndef HTTP_RESPONSE_H
#define HTTP_RESPONSE_H

#include <string>

class HttpResponse
{
private:
    int statusCode_ = 200;

    std::string reason_ = "OK";

    std::string contentType_ = "text/plain";

    std::string body_;

public:
    void setStatus(
        int code,
        const std::string& reason
    );

    void setContentType(
        const std::string& type
    );

    void setBody(
        const std::string& body
    );

    std::string toString() const;
};

#endif
