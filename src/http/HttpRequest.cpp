#include "http/HttpRequest.h"

#include <sstream>
#include <cctype>

// 工具函数：去掉字符串首尾的空格和制表符
static std::string trim(const std::string& str)
{
    std::size_t start = str.find_first_not_of(" \t");

    if (start == std::string::npos)
    {
        return "";
    }

    std::size_t end = str.find_last_not_of(" \t");

    return str.substr(start, end - start + 1);
}

bool HttpRequest::parse(const std::string& raw)
{
    // 1. 清空之前的解析结果
    method_.clear();
    path_.clear();
    version_.clear();
    headers_.clear();

    // 2. 检查请求头是否完整
    if (raw.find("\r\n\r\n") == std::string::npos)
    {
        return false;
    }

    // 3. 找到请求行的结束位置
    std::size_t pos = raw.find("\r\n");

    std::string requestLine = raw.substr(0, pos);

    // 4. 解析请求行
    std::istringstream iss(requestLine);

    if (!(iss >> method_ >> path_ >> version_))
    {
        return false;
    }

    // 请求行不应有多余字段
    std::string extra;

    if (iss >> extra)
    {
        return false;
    }

    // 本项目暂时只处理简单路径
    if (path_.empty() || path_[0] != '/')
    {
        return false;
    }

    // 检查 HTTP 版本
    if (version_ != "HTTP/1.1" &&
        version_ != "HTTP/1.0")
    {
        return false;
    }

    // 5. 从下一行开始解析请求头
    std::size_t start = pos + 2;

    while (true)
    {
        std::size_t end = raw.find("\r\n", start);

        if (end == std::string::npos)
        {
            return false;
        }

        // 遇到空行，请求头解析结束
        if (end == start)
        {
            break;
        }

        std::string line =
            raw.substr(start, end - start);

        // 查找冒号
        std::size_t colon = line.find(':');

        if (colon == std::string::npos)
        {
            return false;
        }

        // 分离请求头名称和值
        std::string key = line.substr(0, colon);

        std::string value =
            trim(line.substr(colon + 1));

        // 基础名称检查
        if (key.empty() ||
            key.find_first_of(" \t\r\n") != std::string::npos)
        {
            return false;
        }

        // 请求头名称统一转换成小写
        for (char& c : key)
        {
            c = static_cast<char>(
                std::tolower(
                    static_cast<unsigned char>(c)
                )
            );
        }

        // 教学版本暂不支持重复请求头
        if (headers_.count(key) != 0)
        {
            return false;
        }

        // 保存到 map
        headers_[key] = value;

        // 移动到下一行
        start = end + 2;
    }

    return true;
}
