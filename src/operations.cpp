#include "operations.hpp"

#include <algorithm>
#include <cmath>
#include <compare>
#include <iostream>
#include <stdexcept>
#include <variant>

#include "cblas.h"

namespace ops {

	namespace {

	inline void zeroSpan(std::span<double> s) noexcept {
		std::fill(s.begin(), s.end(), 0.0);
	}

	inline void multiplyScalar(double a, double b, double& out) noexcept {
		out = a * b;
	}

	void compareScalar(TokenType op, double a, double b, double& out) {
		const std::partial_ordering cmp = a <=> b;
		switch (op) {
		    case TokenType::EQ:
		        out = std::is_eq(cmp) ? 1.0 : 0.0;
		        break;
		    case TokenType::NOT_EQ:
		        out = std::is_eq(cmp) ? 0.0 : 1.0;
		        break;
		    case TokenType::LT:
		        out = std::is_lt(cmp) ? 1.0 : 0.0;
		        break;
		    case TokenType::LE:
		        out = std::is_lteq(cmp) ? 1.0 : 0.0;
		        break;
		    case TokenType::GT:
		        out = std::is_gt(cmp) ? 1.0 : 0.0;
		        break;
		    case TokenType::GE:
		        out = std::is_gteq(cmp) ? 1.0 : 0.0;
		        break;
		    default:
		        throw std::runtime_error("Unsupported comparison operator");
		}
	}

	} // namespace

	void scaleMatrix(double s, const mat::Matrix& A, mat::Matrix& out) {
		if (out.rows != A.rows || out.cols != A.cols) {
		    out = mat::Matrix(A.rows, A.cols, 0.0);
		}
		const std::size_t n = A.data.size();
		for (std::size_t i = 0; i < n; ++i) {
		    out.data[i] = s * A.data[i];
		}
	}

	void addMatrix(const mat::Matrix& A, const mat::Matrix& B, mat::Matrix& out) {
		if (A.rows != B.rows || A.cols != B.cols) {
		    throw std::invalid_argument("Matrix dimension mismatch in addition");
		}
		if (out.rows != A.rows || out.cols != A.cols) {
		    out = mat::Matrix(A.rows, A.cols, 0.0);
		}
		const std::size_t count = A.data.size();
		for (std::size_t idx = 0; idx < count; ++idx) {
		    out.data[idx] = A.data[idx] + B.data[idx];
		}
	}

	void subMatrix(const mat::Matrix& A, const mat::Matrix& B, mat::Matrix& out) {
		if (A.rows != B.rows || A.cols != B.cols) {
		    throw std::invalid_argument("Matrix dimension mismatch in subtraction");
		}
		if (out.rows != A.rows || out.cols != A.cols) {
		    out = mat::Matrix(A.rows, A.cols, 0.0);
		}
		const std::size_t count = A.data.size();
		for (std::size_t idx = 0; idx < count; ++idx) {
		    out.data[idx] = A.data[idx] - B.data[idx];
		}
	}

	void compareMatrix(TokenType type, const mat::Matrix& A, const mat::Matrix& B, mat::Value& result) {
		if (A.rows != B.rows || A.cols != B.cols) {
		    throw std::invalid_argument("Matrix dimension mismatch in comparison");
		}

		bool all_equal = true;
		const std::size_t count = A.data.size();
		for (std::size_t idx = 0; idx < count; ++idx) {
		    if (A.data[idx] != B.data[idx]) {
		        all_equal = false;
		        break;
		    }
		}

		double& out_val = mat::ensureDouble(result);
		switch (type) {
		    case TokenType::EQ:
		        out_val = all_equal ? 1.0 : 0.0;
		        break;
		    case TokenType::NOT_EQ:
		        out_val = all_equal ? 0.0 : 1.0;
		        break;
		    default:
		        throw std::runtime_error("Unsupported matrix comparison operator");
		}
	}

	void multiplyColumnMajor(
		std::span<const double> A,
		std::span<const double> B,
		std::span<double> out,
		std::size_t m,
		std::size_t p,
		std::size_t n
	) noexcept {
		zeroSpan(out);
		for (std::size_t j = 0; j < n; ++j) {
		    const std::size_t b_col = j * p;
		    const std::size_t out_col = j * m;
		    for (std::size_t l = 0; l < p; ++l) {
		        const double b_lj = B[b_col + l];
		        const std::size_t a_col = l * m;
		        for (std::size_t i = 0; i < m; ++i) {
		            out[out_col + i] += A[a_col + i] * b_lj;
		        }
		    }
		}
	}

	void multiplyTiled(
		std::span<const double> A,
		std::span<const double> B,
		std::span<double> out,
		std::size_t m,
		std::size_t p,
		std::size_t n
	) noexcept {
		zeroSpan(out);
		constexpr std::size_t TILE = 32;

		for (std::size_t jj = 0; jj < n; jj += TILE) {
		    const std::size_t j_end = std::min(jj + TILE, n);
		    for (std::size_t ll = 0; ll < p; ll += TILE) {
		        const std::size_t l_end = std::min(ll + TILE, p);
		        for (std::size_t ii = 0; ii < m; ii += TILE) {
		            const std::size_t i_end = std::min(ii + TILE, m);

		            for (std::size_t j = jj; j < j_end; ++j) {
		                const std::size_t b_col_offset = j * p;
		                const std::size_t c_col_offset = j * m;
		                for (std::size_t l = ll; l < l_end; ++l) {
		                    const double b_lj = B[b_col_offset + l];
		                    const std::size_t a_col_offset = l * m;
		                    for (std::size_t i = ii; i < i_end; ++i) {
		                        out[c_col_offset + i] += A[a_col_offset + i] * b_lj;
		                    }
		                }
		            }
		        }
		    }
		}
	}

	void multiplyMatrix(const mat::Matrix& A, const mat::Matrix& B, mat::Matrix& out) {
		if (out.rows != A.rows || out.cols != B.cols) {
		    out = mat::Matrix(A.rows, B.cols, 0.0);
		}

		const int m = static_cast<int>(A.rows);
		const int p = static_cast<int>(A.cols);
		const int n = static_cast<int>(B.cols);
		if (m == 0 || p == 0 || n == 0) {
		    return;
		}

		const std::size_t ops = A.rows * A.cols * B.cols;
		if (ops < 64'000) {
		    multiplyColumnMajor(A.span(), B.span(), out.span(), A.rows, A.cols, B.cols);
		} else if (ops <= 16'777'216) {
		    multiplyTiled(A.span(), B.span(), out.span(), A.rows, A.cols, B.cols);
		} else {
		    cblas_dgemm(
		        CblasColMajor,
		        CblasNoTrans,
		        CblasNoTrans,
		        m,
		        n,
		        p,
		        1.0,
		        A.data.data(),
		        m,
		        B.data.data(),
		        p,
		        0.0,
		        out.data.data(),
		        m
		    );
		}
	}

	void addValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out) {
		if (const auto* a = std::get_if<double>(&lhs)) {
		    if (const auto* b = std::get_if<double>(&rhs)) {
		        mat::ensureDouble(out) = *a + *b;
		        return;
		    }
		    throw std::invalid_argument("Unsupported addition operation");
		}

		const auto& A = std::get<mat::Matrix>(lhs);
		if (std::holds_alternative<double>(rhs)) {
		    throw std::invalid_argument("Unsupported addition operation");
		}
		const auto& B = std::get<mat::Matrix>(rhs);
		mat::Matrix& dst = mat::ensureMatrix(out, A.rows, A.cols);
		addMatrix(A, B, dst);
	}

	void subValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out) {
		if (const auto* a = std::get_if<double>(&lhs)) {
		    if (const auto* b = std::get_if<double>(&rhs)) {
		        mat::ensureDouble(out) = *a - *b;
		        return;
		    }
		    throw std::invalid_argument("Unsupported subtraction operation");
		}

		const auto& A = std::get<mat::Matrix>(lhs);
		if (std::holds_alternative<double>(rhs)) {
		    throw std::invalid_argument("Unsupported subtraction operation");
		}
		const auto& B = std::get<mat::Matrix>(rhs);
		mat::Matrix& dst = mat::ensureMatrix(out, A.rows, A.cols);
		subMatrix(A, B, dst);
	}

	void compareValues(TokenType op, const mat::Value& lhs, const mat::Value& rhs, mat::Value& out) {
		if (const auto* a = std::get_if<double>(&lhs)) {
		    if (const auto* b = std::get_if<double>(&rhs)) {
		        double& dst = mat::ensureDouble(out);
		        compareScalar(op, *a, *b, dst);
		        return;
		    }
		    throw std::invalid_argument("Unsupported comparison operation");
		}

		const auto& A = std::get<mat::Matrix>(lhs);
		if (std::holds_alternative<double>(rhs)) {
		    throw std::invalid_argument("Unsupported comparison operation");
		}
		const auto& B = std::get<mat::Matrix>(rhs);
		compareMatrix(op, A, B, out);
	}

	void multiplyValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out) {
		if (const auto* a = std::get_if<double>(&lhs)) {
		    if (const auto* b = std::get_if<double>(&rhs)) {
		        double& dst = mat::ensureDouble(out);
		        multiplyScalar(*a, *b, dst);
		        return;
		    }
		    const auto& B = std::get<mat::Matrix>(rhs);
		    mat::Matrix& dst = mat::ensureMatrix(out, B.rows, B.cols);
		    scaleMatrix(*a, B, dst);
		    return;
		}

		const auto& A = std::get<mat::Matrix>(lhs);
		if (const auto* b = std::get_if<double>(&rhs)) {
		    mat::Matrix& dst = mat::ensureMatrix(out, A.rows, A.cols);
		    scaleMatrix(*b, A, dst);
		    return;
		}

		const auto& B = std::get<mat::Matrix>(rhs);
		if (A.cols != B.rows) {
		    throw std::invalid_argument("Matrix dimension mismatch in multiplication");
		}
		mat::Matrix& dst = mat::ensureMatrix(out, A.rows, B.cols);
		multiplyMatrix(A, B, dst);
	}

	void moduloValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out) {
		const auto* a = std::get_if<double>(&lhs);
		const auto* b = std::get_if<double>(&rhs);
		if (!a || !b) {
		    throw std::invalid_argument("Unsupported modulo operation");
		}
		mat::ensureDouble(out) = std::fmod(*a, *b);
	}

	void powerValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out) {
		if (const auto* a = std::get_if<double>(&lhs)) {
		    if (const auto* b = std::get_if<double>(&rhs)) {
		        mat::ensureDouble(out) = std::pow(*a, *b);
		        return;
		    }
		    throw std::invalid_argument("Unsupported power operation");
		}
		throw std::invalid_argument("Unsupported matrix power operation");
	}

	void divideValues(const mat::Value& lhs, const mat::Value& rhs, mat::Value& out) {
		if (const auto* a = std::get_if<double>(&lhs)) {
		    if (const auto* b = std::get_if<double>(&rhs)) {
		        mat::ensureDouble(out) = *a / *b;
		        return;
		    }
		    throw std::invalid_argument("Unsupported division operation");
		}
		throw std::invalid_argument("Unsupported matrix division operation");
	}

	void print_value(const mat::Value& v) {
		if (const auto* d = std::get_if<double>(&v)) {
		    std::cout << *d << '\n';
		    return;
		}
		const auto& m = std::get<mat::Matrix>(v);
		for (std::size_t r = 0; r < m.rows; ++r) {
		    std::cout << "[ ";
		    for (std::size_t c = 0; c < m.cols; ++c) {
		        std::cout << m.at(r, c) << (c + 1 < m.cols ? ", " : "");
		    }
		    std::cout << " ]\n";
		}
	}

} // namespace ops
