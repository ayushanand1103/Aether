#pragma once

#include <string>
#include <vector>

struct Token
{
    bool isTag;
    std::string text;
};

std::vector<Token> splitHtml(std::string html);
std::string pageText(std::string html);
