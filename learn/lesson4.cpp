#include <iostream>
#include <string>

struct Website
{
    std::string name;
    int visits = 0;
};

int main()
{
    int score = 10;
    int *p = &score;

    std::cout << *p << "\n";
    *p = 50;
    std::cout << score << "\n";

    Website *site = new Website;
    site->name = "Wikipedia";
    site->visits = 3;
    std::cout << site->name << " " << site->visits << "\n";
    delete site;

    return 0;
}