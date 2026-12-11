#ifndef EVALUATION_HPP
#define EVALUATION_HPP

#include <cstddef>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include "matrix.hpp"
#include "operations.hpp"
#include "parser.hpp"

struct Env {
    std::unordered_map<std::string, mat::Value> vars;
};

namespace eval {

inline mat::Value evaluate(const expr::Expr& expr, Env& env);

inline mat::Value evaluateBinary(const expr::BinaryExpr& expr, Env& env) {
    mat::Value left = evaluate(*expr.lhs, env);
    mat::Value right = evaluate(*expr.rhs, env);
    mat::Value result;

    switch (expr.operation) {
        case TokenType::PLUS:
            ops::addValues(left, right, result);
            break;

        case TokenType::MINUS:
            ops::subValues(left, right, result);
            break;

        case TokenType::STAR:
            ops::multiplyValues(left, right, result);
            break;

        case TokenType::SLASH:
            ops::divideValues(left, right, result);
            break;

        case TokenType::MODULO:
            ops::moduloValues(left, right, result);
            break;

        case TokenType::CARET:
            ops::powerValues(left, right, result);
            break;

        case TokenType::EQ:
        case TokenType::NOT_EQ:
        case TokenType::LT:
        case TokenType::LE:
        case TokenType::GE:
        case TokenType::GT:
            ops::compareValues(expr.operation, left, right, result);
            break;

        default:
            throw std::runtime_error("Unsupported operator");
    }

    return result;
}

inline mat::Value evaluate(const expr::Expr& expr, Env& env) {
    if (const auto* n = dynamic_cast<const expr::NumberExpr*>(&expr)) {
        return n->value;
    }

    if (const auto* v = dynamic_cast<const expr::VarExpr*>(&expr)) {
        const auto it = env.vars.find(v->name);
        if (it == env.vars.end()) {
            throw std::runtime_error("Undefined variable: " + v->name);
        }
        return it->second;
    }

    if (const auto* a = dynamic_cast<const expr::AssignExpr*>(&expr)) {
        mat::Value val = evaluate(*a->rhs, env);
        env.vars[a->name] = val;
        return val;
    }

    if (const auto* b = dynamic_cast<const expr::BinaryExpr*>(&expr)) {
        return evaluateBinary(*b, env);
    }

    if (const auto* ml = dynamic_cast<const expr::MatrixLiteralExpr*>(&expr)) {
        const std::size_t r_count = ml->rows.size();
        const std::size_t c_count = r_count > 0 ? ml->rows[0].size() : 0;
        mat::Matrix out(r_count, c_count, 0.0);
        for (std::size_t r = 0; r < r_count; ++r) {
            if (ml->rows[r].size() != c_count) {
                throw std::runtime_error("Inconsistent row length in matrix literal");
            }
            for (std::size_t c = 0; c < c_count; ++c) {
                mat::Value cell = evaluate(*ml->rows[r][c], env);
                out.at(r, c) = std::get<double>(cell);
            }
        }
        return out;
    }

    throw std::runtime_error("Unknown AST node");
}

} // namespace eval

#endif
