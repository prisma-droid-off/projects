#include <iostream>
#include <string>

/*
https://learncpp.com
introduction to stdstring <5.7>
objective:  @prisma
  a program that asks for user name
  and age, and tell the user the sum
  of their age + name characters;
*/

void st1(std::string name, int age) {
  std::cout << " enter your name: ";
  std::getline(std::cin >> std::ws, name);
  std::cout << " enter your age: ";
  std::cin >> age;
  std::cout << " your age + the length of your name is: " << name.length() + age
            << '\n';
}
