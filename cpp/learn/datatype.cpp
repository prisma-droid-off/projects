#include <format>
#include <iostream>

/*
 Datatype Conversion :: Topic
 Source : BroCode
*/

void datatype(double &b, int &a) {
  a = 3.14;      // implicit (conversion)
  b = (int)3.14; // explicit
}

void dt1() {
  double b{};
  int a{};
  datatype(b, a);
  std::string o =
      std::format(" value of reassigned a: {}, value of b: {}", a, b);
  std::cout << o << '\n';
}

int add(int x, int y) { return x + y; }
