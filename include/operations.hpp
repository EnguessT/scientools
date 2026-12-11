#ifndef OPERATIONS_HPP
#define OPERATIONS_HPP

#include "matrix.hpp"
#include "token.hpp" 
#include <cstddef>
#include <span>

namespace ops {

	// Low-level matrix kernels
	void scaleMatrix(double s, const mat::Matrix& A, mat::Matrix& out);
	void addMatrix(const mat::Matrix& A, const mat::Matrix& B, mat::Matrix& out);
	void subMatrix(const mat::Matrix& A, const mat::Matrix& B, mat::Matrix& out);
	void compareMatrix(TokenType type, const mat::Matrix& A, const mat::Matrix& B, mat::Value& result);

	void multiplyColumnMajor(
		std::span<const double> A,
		std::span<const double> B,
		std::span<double> out,
		std::size_t m,
		std::size_t p,
		std::size_t n
	) noexcept;

	void multiplyTiled(
		std::span<const double> A,
		std::span<const double> B,
		std::span<double> out,
		std::size_t m,
		std::size_t p,
		std::size_t n
	) noexcept;

	void multiplyMatrix(const mat::Matrix& A, const mat::Matrix& B, mat::Matrix& out);

	// Dispatchers for AST
	void addValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out);
	void subValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out);
	void multiplyValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out);
	void divideValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out);
	void moduloValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out);
	void powerValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out);
	void compareValues(TokenType op, const mat::Value& lhs, const mat::Value& rhs, mat::Value& out);

	void print_value(const mat::Value& v);

} // namespace ops

#endif 
