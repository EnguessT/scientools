#include <iostream>

#include "lexer.hpp"

int main() {
  
  std::cout << "interpreter running ... " << std::endl;
  
  // buffer input 
  std::string line {};
  std::cout << ">> " ;
  while(std::getline(std::cin, line)) {
    if (line == "quit" || line == "exit") break;
    if(!line.empty()) {
      try {
        std::cout << line << '\n';
        auto tokens = tokenize(line);
        print_tokens(tokens);
      } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
      }
    }

    std::cout << ">> ";

  }

  return 0;
}
