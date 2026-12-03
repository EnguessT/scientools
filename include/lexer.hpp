#ifndef LEXER_HPP
#define LEXER_HPP

#include <vector>
#include <cctype>
#include <string>
#include <memory>
#include <stdexcept>
#include <cstddef>
#include <iostream>


enum class TokenType {
  Eof,                // end of file
  NUMBER,             // digit  e.g 123 0xFF
  IDENTIFIER,         // e.g myVar, name
  STRING_LITERAL,      // e.g "hello"

  // operators
  PLUS,           // + addition
  MINUS,          // -  
  STAR,           // * 
  SLASH,          // / division
  ASSIGN,        // =
  CARET,         // ^
  EQUAL,         // ==
  LT,            // <
  GT,            // >
  LE,            // <=
  GE,            // >=
  NOT,           // !
  NOT_EQ,        // !=

  //Delimiters
  LPAREN,
  RPAREN,
  LBRACKET,
  RBRACKET,
  COMMA,
  SEMICOLON,

  ERROR,
};

struct Token {
  TokenType type;
  std::string text;
};


std::vector<Token> tokenize(const std::string& src) {
  std::vector<Token> out;
  std::size_t i = 0;
  while(i < src.size()) {
    // access each character of the input string
    unsigned char ch = static_cast<unsigned char>(src[i]);
    
    // case empty space
    if(std::isspace(ch)) {
      ++i;
      continue;
    }

    // case digit integral or decimal
    if(std::isdigit(ch) || ch == '.') {
      std::size_t start = i;   // position of first found digit
      while(i < src.size() && (std::isdigit(static_cast<unsigned char>(src[i]))
            || src[i] == '.')) {
          
        ++i;
      }
    out.push_back({TokenType::NUMBER, src.substr(start, i - start)});
    continue;
    }

    //case alpha characters
    if(std::isalpha(ch) || ch == '_') {
      std::size_t start = i; // position of first found alpha character
      while(i < src.size() && (std::isalnum(static_cast<unsigned char>(src[i]))
            || src[i] == '_')) {
        ++i;
      }
      out.push_back({TokenType::IDENTIFIER, src.substr(start, i - start)});
      continue;
    }
    
    // case string literal
    if(ch == '"') {
      ++i;
      const std::size_t start = i;
      while(i < src.size() && (src[i] != '"')) { ++i;}
      if(i >= src.size()) {
        throw std::runtime_error("unclosed quote: \" "); 
      }
      out.push_back({TokenType::STRING_LITERAL, src.substr(start , i - start)});
      if(i < src.size()) {
        ++i;
      }
      continue;
    }

    ++i;
    switch(ch) {
      case '+' : out.push_back({TokenType::PLUS, "+"}); break;
      case '-' : out.push_back({TokenType::MINUS, "-"}); break;
      case '*' : out.push_back({TokenType::STAR, "*"}); break;
      case '/' : out.push_back({TokenType::SLASH, "/"}); break;
      case '=' : if(src[i + 1] == '=' ) {
                      out.push_back({TokenType::EQUAL, "=="}); break;
                      }
                 out.push_back({TokenType::ASSIGN, "="}); break;
      case '<' : if(src[i+1] == '=' ) {
                      out.push_back({TokenType::LE, "<="});break;
                      }
                  out.push_back({TokenType::LT, "<"}); break;
      case '>' : if(src[i+1] == '=') {
                      out.push_back({TokenType::GE, ">="}); break;
                      }
                  out.push_back({TokenType::GT, ">"}); break;
      case '!' : if(src[i+1] == '=') {
                    out.push_back({TokenType::NOT_EQ, "!="}); break;
                    }
                  out.push_back({TokenType::NOT, "!"}); break;

      case '^' : out.push_back({TokenType::CARET, "^"}); break;
      case '[' : out.push_back({TokenType::LBRACKET, "["}); break;
      case ']' : out.push_back({TokenType::RBRACKET, "]"}); break;
      case '(' : out.push_back({TokenType::LPAREN, "("}); break;
      case ')' : out.push_back({TokenType::RPAREN, ")"}); break;
      case ',' : out.push_back({TokenType::COMMA, ","}); break;
      case ';' : out.push_back({TokenType::SEMICOLON, ";"}); break;
      default  : throw std::runtime_error(std::string("Unexpected char: ") + static_cast<char>(ch));
    }
  }
  out.push_back({TokenType::Eof, ""});
  return out;
}

void print_tokens(std::vector<Token>& tokens) {
  for(auto& tk : tokens) {
    std::cout << tk.text << "  ";
  
  std::cout << '\n';
  }
}

  struct Expr {
    virtual ~Expr() = default;
  };

  struct NumberExpr : Expr {
    double value;
    explicit NumberExpr(double val) : value(val) {}
  };

  struct VarExpr : Expr {
    std::string name;
    explicit VarExpr(std::string n) : name(std::move(n)) {}
  };

  struct LiteralExpr : Expr {
    std::string word;
    explicit LiteralExpr(std::string w) : word(std::move(w)) {}
  };

  using ExprPtr = std::unique_ptr<Expr>;

  struct NotExpr : Expr {
    std::string name;
    explicit NotExpr(std::string n) : name(std::move(n)) {}
  };

  struct AssignExpr : Expr {
    std::string name;
    ExprPtr rhs;
    AssignExpr(std::string n, ExprPtr r) : name(std::move(n)) , rhs(std::move(r)) {}
  };

  struct AddExpr : Expr {
    ExprPtr lhs, rhs;
    AddExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct MulExpr : Expr {
    ExprPtr lhs, rhs;
    MulExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct SubExpr : Expr {
    ExprPtr lhs, rhs;
    SubExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct DivExpr : Expr {
    ExprPtr lhs, rhs;
    DivExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct ExpoExpr : Expr {
    ExprPtr lhs, rhs;
    ExpoExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct GTExpr : Expr {
    ExprPtr lhs, rhs;
    GTExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct GEExpr : Expr {
    ExprPtr lhs, rhs;
    GEExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct EQExpr : Expr {
    ExprPtr lhs, rhs;
    EQExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct LTExpr : Expr {
    ExprPtr lhs, rhs;
    LTExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct LEExpr : Expr {
    ExprPtr lhs, rhs;
    LEExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct NEExpr : Expr {
    ExprPtr lhs, rhs;
    NEExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct AndExpr : Expr {
    ExprPtr lhs, rhs;
    AndExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct OrExpr : Expr {
    ExprPtr lhs, rhs;
    OrExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct MatrixLiteralExpr : Expr {
    std::vector<std::vector<ExprPtr>> rows;
  };


#endif
