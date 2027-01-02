#pragma once

#include <memory>
#include <string>
#include <vector>

struct Node
{
    std::string tag;
    std::string attributes;
    std::string text;
    Node *parent = nullptr;
    std::vector<std::unique_ptr<Node>> children;

};
std::unique_ptr<Node> buildTree(const std::string &html);
std::string outline(const Node &node, int depth = 0);
