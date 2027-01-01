#include <iostream>
#include <string>

std::string makeAddress(std::string site)
{
    return "https://" + site;
}

void showPage(std::string address)
{
    std::cout << "Opening " << address << "\n";
}

int main()
{
    std::string site;
    std::cout << "Which website? ";
    std::cin >> site;

    std::string address = makeAddress(site);
    showPage(address);

    return 0;
}