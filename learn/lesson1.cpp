#include <iostream>
#include <string>

int main()
{
    int age = 0;
    std::string name;

    std::cout <<"Enter your name:";
    std::cin >> name;

    std::cout <<"Enter your age: ";
    std::cin >> age;

    if (age < 18)
    {
        std::cout << "You are a minor, " << name << ".\n";
    }
    else
    {
        std::cout << "You are an adult, " << name << ".\n";
    }


}