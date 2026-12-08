#include <iostream>
#include <vector>
#include <iomanip>

/*

 idea: avarage calculate
 formula:
    a1..an/total
    but we accept 1 digit as well.
  
*/

int main(int argc, char* argv[]){
  if (argc <= 1){
    std::cout << "please enter at least one digit\n";
    return 1;
  }

  float tot = argc -1;
  float numerador{};
  std::vector<float> numbers{};
  
  for (int i = 1; i < argc; i++){
    float num = atoi(argv[i]);
    numbers.push_back(num);
  }

  // int ns = numbers.size();
  // std::cout << "numbers size: " << ns << '\n';

  // all i need to do now is sum all the elements in the array
  for (float num: numbers){
    // std::cout << "numbers[" << i << "]" << numbers[i] << '\n';
    numerador += num;
  }
  
  float result = numerador/tot;
  std::cout << "numerador: " << numerador << '\n';
  std::cout << "denominador: " << tot << '\n';
  std::cout << std::fixed << std::setprecision(2) << "result: " << result << '\n';
  return 0;
}
