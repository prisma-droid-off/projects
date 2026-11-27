#include <bits/stdc++.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <istream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

// initialize random engine
std::random_device rd;
std::mt19937 gen(rd());

void square_of_ending_five();
void multi_nums_whose_last_digits_add_to_ten();

int main(int argc, char *argv[]) {
  int mode{}; // mode;
  std::vector<int> avl_modes{1, 2};
  std::cout << " /--/ VEDIC-TECHS /--/\n";
  std::cout
      << " :: modes to play: \n :: [1] square of numbers ending in 5\n"
         " :: [2] multiplication of numbers whose last digits adds to ten\n";
  std::cout << " >] Enter the mode to play: ";
  // main loop
  while (true) {
    if (std::cin >> mode) {
      auto it = std::find(avl_modes.begin(), avl_modes.end(), mode);
      if (it != avl_modes.end()) {
        break; // Valid mode found in avl_modes
      }
    }
    // Clear error flags and discard invalid non-integer input
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << " >] Please, enter a valid option: ";
  }
  switch (mode) {
  case 1:
    square_of_ending_five();
    break;
  case 2:
    multi_nums_whose_last_digits_add_to_ten();
    break;
  }
  return 0;
}

void multi_nums_whose_last_digits_add_to_ten() {

  // random number => if we get 11 we have to get 19,
  // so the last digits sums up to ten.
  // first tought: get a random number, then the same number,
  // plus how much is missing so it can add to 10 with the first number
  // possible adds to 10 are: 9+1, 8+2, 7+3, 6+4, 5+5
  // with this we know that our numbers have to end with,
  // one of the above prospect

  std::vector<char> characters{};
  // prospect = last digits,
  std::vector<int> fn{9, 8, 7, 6, 5};
  std::vector<int> sn{1, 2, 3, 4, 5};
  // initialize a pool
  std::vector<int> pool;
  for (int num = 11; num < 100; num++) {
    pool.push_back(num);
  }
  std::shuffle(pool.begin(), pool.end(), gen);
  for (int num : pool) {
    int last_digit = num % 10;
    switch (last_digit) {
    case 1:
      std::cout << "operation: " << num << "×" << (num - 1) + 9 << '\n';
      break;
    case 2:
      std::cout << "operation: " << num << "×" << (num - 2) + 8 << '\n';
      break;
    case 3:
      std::cout << "operation: " << num << "×" << (num - 3) + 7 << '\n';
      break;
    case 4:
      std::cout << "operation: " << num << "×" << (num - 4) + 6 << '\n';
      break;
    case 5:
      std::cout << "operation: " << num << "×" << (num - 5) + 5 << '\n';
      break;
    case 6:
      std::cout << "operation: " << num << "×" << (num - 6) + 4 << '\n';
      break;
    case 7:
      std::cout << "operation: " << num << "×" << (num - 7) + 3 << '\n';
      break;
    case 8:
      std::cout << "operation: " << num << "×" << (num - 8) + 2 << '\n';
      break;
    case 9:
      std::cout << "operation: " << num << "×" << (num - 9) + 1 << '\n';
      break;
    case 0:
      break;
    }
  }
}

void square_of_ending_five() {
  // initialize them all
  int ans{};
  int runs{};
  int power_of5{}; // compare them;
  int question{};  // actual question;
  std::string buf{};

  // setup loop
  std::cout << " >] Enter the amount of runs: ";
  while (true) {
    std::cin.clear();
    std::cin.ignore(10000, '\n');
    std::getline(std::cin, buf);
    std::istringstream iss(buf);
    if ((iss >> runs) && runs > 0) {
      break;
    }
    if (buf.empty()) {
      runs = 10;
      std::cout << " [Default] - 10 runs\n";
      break;
    }
    std::cout << " >] Please, enter a valid number: ";
  }

  // initialize lists
  std::list<int> right_answers{};
  std::list<int> wrong_answers{};

  // get only numbers ending in 5
  // std::uniform_int_distribution<int> num(15, 205);

  while (question < runs) {
    std::vector<int> pool; // need a pool for unique numbers;
    // 5, 15, 25 +10
    for (int i = 25; i < 305; i += 10) {
      pool.push_back(i);
      // printf("numbers: %d", i);
    }
    std::shuffle(pool.begin(), pool.end(), gen);
    for (int num : pool) {
      ++question; // increment to while;
      power_of5 = pow(num, 2);
      // get user input, and check if it was correct.
      std::cout << " :: Question: " << question << '\n';
      std::cout << " :: Number: " << num << "²\n";
      std::cout << " >] Answer: ";
      std::cin >> ans;
      if (ans == power_of5) {
        std::cout << "[</] Correct!, [" << power_of5 << "]\n";
        right_answers.push_back(ans);
        // continue;
      } else {
        std::cout << "[X] Incorrect, the value was [" << power_of5 << "]\n";
        wrong_answers.push_back(ans);
      }
      // count answers
      std::cout << " Right Answers: [" << right_answers.size() << "]\n";
      std::cout << " Wrong Answers: [" << wrong_answers.size() << "]\n";
      if (question >= runs) {
        break;
      }
    }
  } // main while loop;
  return;
}
