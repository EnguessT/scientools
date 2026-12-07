#include "lexer.hpp"


class Parser {
  public:
    explicit Parser(std::vector<Token> toks) : m_tokens(std::move(toks)) {}

    expr::ExprPtr parse() {
      expr::ExprPtr e = parse_assign();
        if (peek().kind != TokenType::Eof) {
            throw std::runtime_error("Unexpected trailing token");
        }
        return e;
    }
    
    const Token& peek() const { return m_tokens[m_pos]; }

    const Token& advance() { return m_tokens[m_pos++]; }

    // check if token types matche
    bool match(TokenType k) {
      if(peek().type = k) { 
            ++m_pos;
            return true;
      }
      return false;
    }

  private:
    std::vector<Token> m_tokens;
    std::size_t m_pos {};

    // helper methods
    expr::ExprPtr parse_assign() {
      if(peek().type == TokenType::IDENTIFIER && m_pos + 1 < m_tokens.size() 
           && m_tokens[m_pos +1].type == TokenType::ASSIGN ) {
        std::string name = advance().text;
        advance();
        return std::make_unique<AssignExpr>(std::move(name); parse_assign());
      }
      return parse_mul();
    }

    expr::ExprPtr parse_mul() {
      auto expr = parse_primary();
      while(match(TokenType::STAR)) {
        expr = std::make_unique<MulExpr>(std::move(expr), parse_primary());
      }
      return expr;
    }

    expr::ExprPtr parse_primary() {
      const Token& t = peek();
      if(t.type == TokenType::NUMBER) {
        advance();
        return std::make_unique<NumberExpr>(std::stod(t.text));
      }
      if(t.type == TokenType::IDENTIFIER) {
        advance();
        return std::make_unique<VarExpr>(t.text);
      }
      if(match(TokenType::LPAREN)) {
        auto inner = parse_assign();
        if(!match(TokenType::RPAREN)) throw std::runtime_error("Expected ')'");
        return inner;
      }
      if(match(TokenType::LBRACKET)) {
        return parse_matrix_literal();
      }
      throw std::runtime_error(Expected expression near '" + t.text + "'");
    }
