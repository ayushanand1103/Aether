#include "dom/node.h"

#include <cctype>

#include "html/splitter.h"

static Node *addChild(Node *parent)
{
    parent->children.push_back(std::make_unique<Node>());
    Node *child = parent->children.back().get();
    child->parent = parent;
    return child;
}

static bool isBlank(const std::string &text)
{
    return text.find_first_not_of(" \t\r\n") == std::string::npos;
}

static bool isVoid(const std::string &tag)
{
    std::vector<std::string> names = {"br", "hr", "img", "input", "link", "meta"};
    for (const std::string &name : names) {
        if (name == tag) {
            return true;
        }
    }
    return false;
}

static std::string tagName(const std::string &text)
{
    std::string name;
    for (unsigned char c : text) {
        if (std::isspace(c) || c == '/') {
            break;
        }
        name += std::tolower(c);
    }
    return name;
}

std::unique_ptr<Node> buildTree(const std::string &html)
{
    std::unique_ptr<Node> root = std::make_unique<Node>();
    root->tag = "document";

    Node *current = root.get();
    std::string skipUntil;

    for (const Token &token : splitHtml(html)) {
        if (skipUntil != "" && token.text != skipUntil) {
            continue;
        }
        skipUntil = "";

        if (!token.isTag) {
            if (!isBlank(token.text)) {
                addChild(current)->text = token.text;
            }
        } else if (token.text.starts_with("!")) {
            continue;
        } else if (token.text.starts_with("/")) {
            std::string name = tagName(token.text.substr(1));
            Node *open = current;
            while (open->parent != nullptr && open->tag != name) {
                open = open->parent;
            }
            if (open->parent != nullptr) {
                current = open->parent;
            }
        } else {
            std::string name = tagName(token.text);
            if (name == "") {
                continue;
            }

            Node *node = addChild(current);
            node->tag = name;
            node->attributes = token.text.substr(name.size());

            if (!isVoid(name)) {
                current = node;
            }
            if (name == "script" || name == "style") {
                skipUntil = "/" + name;
            }
        }
    }

    return root;
}

std::string outline(const Node &node, int depth)
{
    std::string result(depth * 4, ' ');

    if (node.tag == "") {
        result += "\"" + node.text + "\"\n";
    } else {
        result += node.tag + node.attributes + "\n";
    }

    for (const std::unique_ptr<Node> &child : node.children) {
        result += outline(*child, depth + 1);
    }

    return result;
}