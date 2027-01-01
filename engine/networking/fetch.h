#pragma once

#include <string>

struct FetchResult
{
    bool ok = false;
    std::string body;
    std::string error;
};

FetchResult fetchPage(const std::string &url);