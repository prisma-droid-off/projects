#include <iostream>
#include <string>

/*
C/C++ learning @prisma_droid
objectives: learn game hacking, cybersecurity, cyber science
resources: http://learncpp.com
C++ is an object-oriented programming language
*/

int datatype(double b); // fun prototype or
int add(int x, int y);  // forward declaration

// datatype forward
void dt1();
// string forward
void st1(std::string name, int age);

// int x = both definition ans declaration;

int main() {          // definition
  std::string name{}; // declaration
  int age{};
  std::cout << " forward add() value: " << add(456, 354) << '\n';
  // datatype calls
  dt1();
  // string calls
  st1(name, age);
  return 0;
}
