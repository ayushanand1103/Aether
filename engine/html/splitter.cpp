#include "html/splitter.h"

std::vector<Token> splitHtml(std::string html)
{
    std::vector<Token> tokens;
    std::string current;

    for (char c : html) {
        if (c == '<') {
            if (current != "") {
                tokens.push_back({false, current});
            }
            current = "";
        } else if (c == '>') {
            tokens.push_back({true, current});
            current = "";
        } else {
            current += c;
        }
    }

    if (current != "") {
        tokens.push_back({false, current});
    }

    return tokens;
}

std::string pageText(std::string html)
{
    std::string result;
    bool hidden = false;

    for (Token token : splitHtml(html)) {
        if (token.isTag) {
            if (token.text.starts_with("style") || token.text.starts_with("script")) {
                hidden = true;
            }
            if (token.text == "/style" || token.text == "/script") {
                hidden = false;
            }
        } else if (!hidden) {
            result += token.text + "\n";
        }
    }

    return result;
}