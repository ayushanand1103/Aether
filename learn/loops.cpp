#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::vector<std::string> sites;
    sites.push_back("example.com");
    sites.push_back("example.org");
    sites.push_back("example.net");

    for (std::string site : sites)
    {
        std::cout << "Openning: " << site << "\n";
    }

    return 0;
}