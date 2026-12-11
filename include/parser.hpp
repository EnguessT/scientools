#ifndef PARSER_HPP
#define PARSER_HPP

#include <utility>

#include "lexer.hpp"
#include "token.hpp"

class Parser {
  public:
    explicit Parser(std::vector<Token> toks) : m_tokens(std::move(toks)) {
      if(m_tokens.empty()) {
        m_tokens.push_back(Token{CodeLocation{1,1}, "", TokenType::Eof});
      }

    }

    expr::ExprPtr parse() {
      expr::ExprPtr e = parseAssign();
        if (peek().type != TokenType::Eof) {
            throw std::runtime_error("Unexpected trailing token: " + peek().text);
        }
        return e;
    }
    
    const Token& peek() const { 
      if(m_pos >= m_tokens.size()) {
        return m_tokens.back();
      }
      return m_tokens[m_pos]; 
    }

    const Token& advance() { 
      const Token& tk = peek();
      if(m_pos < m_tokens.size()) {
          ++m_pos;
      }
      return tk; 
    }

    // check if token types matche
    bool match(TokenType k) {
      if(peek().type == k) { 
            ++m_pos;
            return true;
      }
      return false;
    }

  private:
    std::vector<Token> m_tokens;
    std::size_t m_pos {};
  

    // helper methods
    expr::ExprPtr parseAssign() {
      if(peek().type == TokenType::IDENTIFIER && 
         m_pos + 1 < m_tokens.size()  && 
         m_tokens[m_pos +1].type == TokenType::ASSIGN ) {
        std::string name = advance().text;
        advance();
        return std::make_unique<expr::AssignExpr>(std::move(name), parseAssign());
      }
      return parseEquality();
    }

    expr::ExprPtr parseEquality() {
      expr::ExprPtr lhs = parseComparison();
      while (peek().type == TokenType::EQ || peek().type == TokenType::NOT_EQ) {
        TokenType op = advance().type;
        expr::ExprPtr rhs = parseComparison();
        lhs = std::make_unique<expr::BinaryExpr>(std::move(lhs), op, std::move(rhs));
      }
      return lhs;
    }
    
    expr::ExprPtr parseComparison() {
      expr::ExprPtr lhs = parseAdd();
      while (peek().type == TokenType::LE || peek().type == TokenType::GE || 
             peek().type == TokenType::LT || peek().type == TokenType::GT) {
        TokenType op = advance().type;
        expr::ExprPtr rhs = parseAdd();
        lhs = std::make_unique<expr::BinaryExpr>(std::move(lhs), op, std::move(rhs));
      }
      return lhs;
    }
    
    expr::ExprPtr parseAdd(){
      expr::ExprPtr lhs = parseMul();
      while(peek().type == TokenType::PLUS || peek().type == TokenType::MINUS) {
          TokenType op = advance().type;
          expr::ExprPtr rhs = parseMul();
          lhs = std::make_unique<expr::BinaryExpr>(std::move(lhs), op, std::move(rhs));
      }
      return lhs;
    }
    
    expr::ExprPtr parseMul() {
      expr::ExprPtr lhs = parseExposant();
      while(peek().type == TokenType::STAR  || 
            peek().type == TokenType::SLASH || 
            peek().type == TokenType::MODULO) {
        TokenType op = advance().type;
        expr::ExprPtr rhs = parseExposant();
        lhs = std::make_unique<expr::BinaryExpr>(std::move(lhs), op, std::move(rhs));
      }
      return lhs;
    }

     expr::ExprPtr parseExposant() {
       expr::ExprPtr lhs = parseUnary();
       while(peek().type == TokenType::CARET) {
         TokenType op = advance().type;
         expr::ExprPtr rhs = parseExposant();
         lhs = std::make_unique<expr::BinaryExpr>(std::move(lhs), op, std::move(rhs));
       }
       return lhs;
     }
    
    expr::ExprPtr parseUnary() {
      if(peek().type == TokenType::PLUS || peek().type == TokenType::MINUS) {
        TokenType op = advance().type;
        expr::ExprPtr operand = parseUnary();
        return std::make_unique<expr::UnaryExpr>(op, std::move(operand));
      }
      return parsePrimary();
    }
    
    expr::ExprPtr parsePrimary() {
      Token t = peek();
      
      switch(t.type) {
        case TokenType::NUMBER: 
              advance();
              return std::make_unique<expr::NumberExpr>(std::stod(t.text));
      
        case TokenType::IDENTIFIER:
               advance();
               return std::make_unique<expr::VarExpr>(t.text);
    
        case TokenType::STRING:
              advance();
              return std::make_unique<expr::LiteralExpr>(t.text);
    
        case TokenType::LPAREN: {
              advance();
              expr::ExprPtr inner = parseAssign();
              if(!match(TokenType::RPAREN)) {throw std::runtime_error("Expected ')'");}
              return inner;
          }
            
        case TokenType::LBRACKET:
              return parseMatrixLiteral();
      
        default:
              throw std::runtime_error("Expected expression near '" + t.text + "'");
    }
  }

    expr::ExprPtr parseMatrixLiteral() {
      auto matrix = std::make_unique<expr::MatrixLiteralExpr>();
      advance();

      if(match(TokenType::RBRACKET)) return matrix;

      while(true) {
        std::vector<expr::ExprPtr> row;
        row.push_back(parseAssign());
        while (match(TokenType::COMMA)) {
          row.push_back(parseAssign());
        }
        matrix->rows.push_back(std::move(row));

        if(match(TokenType::SEMICOLON)) {
          if(peek().type == TokenType::RBRACKET) {
            break;
          }
          continue;
        }
        if(match(TokenType::RBRACKET)) {break;}
        throw std::runtime_error("Expected ',' or ';' in matrix literal");
      }
      
      return matrix;
    }
};

#endif
