#ifndef ROUTER_H
#define ROUTER_H

#include <string>
#include <map>
#include <functional>

#include "http/HttpRequest.h"
#include "http/HttpResponse.h"

class Router
{
public:
    using Handler = std::function<void(
        const HttpRequest&,
        HttpResponse&
    )>;

    void addRoute(
        const std::string& path,
        const Handler& handler
    );

    void handle(
        const HttpRequest& request,
        HttpResponse& response
    ) const;

private:
    std::map<std::string, Handler> routes_;
};

#endif
