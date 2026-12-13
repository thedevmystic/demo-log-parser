#include <iostream>

#include "header.hpp"

int main() {
  std::cout << "Hello, World!\n";
  std::cout << "Return42: " << Return42() << "\n";
  std::cout << "ReturnTrue: " << std::boolalpha << ReturnTrue() << "\n";
  return 0;
}
