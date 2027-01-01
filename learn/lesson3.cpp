#include <iostream>
#include <string>

int add2numbers(int a, int b)
{
    return a + b;
}

int main()
{
    int num1 ;
    int num2 ;
    std::cout <<"Enter number 1: ";
    std::cin >> num1;
    std::cout <<"Enter number 2: ";
    std::cin >> num2;

    int sum = add2numbers(num1, num2);
    std::cout << "The sum of " << num1 << " and " << num2 << " is " << sum << "\n";
    return 0;
}