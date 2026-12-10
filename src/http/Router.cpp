#include "http/Router.h"

void Router::addRoute(
    const std::string& path,
    const Handler& handler)
{
    routes_[path] = handler;
}

void Router::handle(
    const HttpRequest& request,
    HttpResponse& response) const
{
    // 当前版本只实现 GET
    if (request.getMethod() != "GET")
    {
        response.setStatus(501, "Not Implemented");
        response.setContentType("text/plain");
        response.setBody("Method not implemented\n");

        return;
    }

    // 获取请求路径
    const std::string& path =
        request.getPath();

    // 查找路由
    auto it = routes_.find(path);

    if (it != routes_.end())
    {
        // 执行业务处理函数
        it->second(request, response);
    }
    else
    {
        response.setStatus(404, "Not Found");
        response.setContentType("text/plain");
        response.setBody("Not Found\n");
    }
}
