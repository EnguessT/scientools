#ifndef LEXER_HPP
#define LEXER_HPP

#include <vector>
#include <cctype>
#include <string>
#include <memory>
#include <stdexcept>
#include <cstddef>
#include <iostream>

#include "token.hpp"

class Lexer {
  public:
    explicit Lexer(const std::string& src)
      :m_source(src)
      ,m_tokens{}
      ,m_index{}
      ,m_line{1}
      ,m_column{}
    {}

    ~Lexer() = default;

    unsigned char peek(std::size_t offset = 0) const {
      if( m_index + offset >= m_source.size()) {
        return '\0';
      }
      
      return static_cast<unsigned char>(m_source[m_index + offset]);
      
    }

    void increment() {
      /**
       * @brief Move to the next character
       *
       */
      if(m_index < m_source.size()) {
        if(m_source[m_index] == '\n') {
          ++m_line;
          m_column = 1;
        }
        else { 
        ++m_column;
        }
        ++m_index;
      }
    }

    void pushToken(TokenType type, std::string value) {
      /**
       *@brief Add a token to the list of tokens
       */
      m_tokens.push_back({
          {m_line, m_column - value.size() + 1},
          std::move(value),
          type
      });
    }

    std::vector<Token> tokenize() {
      /**
       * @brief tokenize the given string input
       */
    
      while(m_index < m_source.size()) {
        // access each character of the input string 
        unsigned char ch = peek();

        // case empty space
        if(std::isspace(ch)) {
          increment();
          continue;
        }

        // case digit integral or decimal
        if(std::isdigit(ch) || ch == '.') {
          std::size_t start = m_index;   // position of first found digit
          while(m_index < m_source.size() && ((std::isdigit(peek()) 
                  || m_source[m_index] == '.'))) {
            increment();
          }
          pushToken(TokenType::NUMBER, m_source.substr(start, m_index - start));
          continue;
        }

        //case alpha characters
        if(std::isalpha(ch) || ch == '_') {
          std::size_t start = m_index; // position of first found alpha character
          while(m_index < m_source.size() && (std::isalnum(peek()) 
                || m_source[m_index] == '_')) {
            increment();
          }
          pushToken(TokenType::IDENTIFIER, m_source.substr(start, m_index - start));
          continue;
        }
    
        // case string literal
        if(ch == '"') {
          increment();
          const std::size_t start = m_index;
          while(m_index < m_source.size() && (m_source[m_index] != '"')) { increment();}
          if(m_index >= m_source.size()) {
            throw std::runtime_error("unclosed quote: \" "); 
          }
          pushToken(TokenType::STRING, m_source.substr(start , m_index - start));
          if(m_index < m_source.size()) {
            increment();
          }
          continue;
        }

      increment();
      switch(ch) {
        case '+' : pushToken(TokenType::PLUS, "+"); break;
        case '-' : pushToken(TokenType::MINUS, "-"); break;
        case '*' : pushToken(TokenType::STAR, "*"); break;
        case '/' : pushToken(TokenType::SLASH, "/"); break;
        case '%' : pushToken(TokenType::MODULO, "%"); break;
        case '=' : if(matchCharacter('=')) {
                      pushToken(TokenType::EQUAL, "==");
                    } 
                    else {
                      pushToken(TokenType::ASSIGN, "=");
                    }
                    break;

        case '<' : if(matchCharacter('=')) {
                      pushToken(TokenType::LE, "<=");
                    }
                    else {
                      pushToken(TokenType::LT, "<"); 
                    }
                    break;

        case '>' : if(matchCharacter('=')) {
                        pushToken(TokenType::GE, ">=");
                      }
                    else {
                      pushToken(TokenType::GT, ">");
                    }
                    break;

        case '!' : if(matchCharacter('=')) {
                      pushToken(TokenType::NOT_EQ, "!=");
                    }
                    else {
                      pushToken(TokenType::NOT, "!");
                    }
                    break;

        case '^' : pushToken(TokenType::CARET, "^"); break;
        case '[' : pushToken(TokenType::LBRACKET, "["); break;
        case ']' : pushToken(TokenType::RBRACKET, "]"); break;
        case '(' : pushToken(TokenType::LPAREN, "("); break;
        case ')' : pushToken(TokenType::RPAREN, ")"); break;
        case ',' : pushToken(TokenType::COMMA, ","); break;
        case ';' : pushToken(TokenType::SEMICOLON, ";"); break;
        default  : throw std::runtime_error(std::string("Unexpected char: ") + static_cast<char>(ch));
      
        }
      }
      pushToken(TokenType::Eof, "");
      return m_tokens;
    }

    void printTokens() const{
      /**
       * @brief print all tokens
       */
      for(const Token& token : m_tokens) {
          std::cout << token.text << ": " << static_cast<int>(token.type)
                  << "  Line: " << token.location.line
                  << " Column: " << token.location.column
                  << '\n';
      }

    }

  private:
    const  std::string m_source;
    std::vector<Token> m_tokens;
    std::size_t m_index;
    uint64_t m_line;
    uint64_t m_column;

    bool matchCharacter(unsigned char expected) {
      if(m_index < m_source.size() && peek() == expected) {
        increment();
        return true;
      }
      return false;
    }
};
  


namespace expr {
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

  struct ModExpr : Expr {
    ExprPtr lhs, rhs;
    ModExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct ExpoExpr : Expr {
    ExprPtr lhs, rhs;
    ExpoExpr(ExprPtr l, ExprPtr r) : lhs(std::move(l)), rhs(std::move(r)) {}
  };

  struct UnaryMinusExpr : Expr {
    ExprPtr operand;
    explicit UnaryMinusExpr(ExprPtr e) : operand(std::move(e)) {}
  };

  struct UnaryPlusExpr : Expr {
    ExprPtr operand;
    explicit UnaryPlusExpr(ExprPtr e) : operand(std::move(e)) {}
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

  struct MatrixLiteralExpr : Expr {
    std::vector<std::vector<ExprPtr>> rows;
  };
}

#endif
