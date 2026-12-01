#ifndef HTTP_REQUEST_H
#define HTTP_REQUEST_H

#include <string>
#include <map>

class HttpRequest
{
private:
    std::string method_;
    std::string path_;
    std::string version_;

    std::map<std::string, std::string> headers_;

public:
    bool parse(const std::string& raw);

    const std::string& getMethod() const
    {
        return method_;
    }

    const std::string& getPath() const
    {
        return path_;
    }

    const std::string& getVersion() const
    {
        return version_;
    }

    const std::map<std::string, std::string>&
    getHeaders() const
    {
        return headers_;
    }
};

#endif
