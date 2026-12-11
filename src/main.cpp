#include <iostream>

#include "lexer.hpp"
#include "evaluation.hpp"
#include "operations.hpp"


int main() {
  
  std::cout << "interpreter running ... " << std::endl;
  Env env;
  // buffer input 
  std::string line {};
  std::cout << ">> " ;
  while(std::getline(std::cin, line)) {
    if (line == "quit" || line == "exit") break;
    if(!line.empty()) {
      try {
        Lexer lexer{line};
        auto tokens = lexer.tokenize();
        Parser parser(std::move(tokens));
        auto ast = parser.parse();
        mat::Value result = eval::evaluate(*ast, env);
        ops::print_value(result);
      } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
      }
    }

    std::cout << ">> ";

  }

  return 0;
}
