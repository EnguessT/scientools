#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <cctype>
#include <cstddef>


enum class TokenType : uint8_t {
  Eof,                // end of file
  NUMBER,             // digit  e.g 123 0xFF
  IDENTIFIER,         // e.g myVar, name
  STRING,            // e.g "hello"

  // operators
  PLUS,           // + addition
  MINUS,          // -  
  STAR,           // * 
  SLASH,          // / division
  MODULO,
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

  INVALID,
};

struct CodeLocation {
  uint64_t line{1};
  uint64_t column{0};
};

struct Token {
 CodeLocation location;
 std::string text;
 TokenType type;
};

#endif
