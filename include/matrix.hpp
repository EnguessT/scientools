#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <cassert>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace mat {

	struct Matrix {
		std::size_t rows{};
		std::size_t cols{};
		std::vector<double> data; // Column-major: data[col * rows + row]

		Matrix() = default;
		Matrix(std::size_t r, std::size_t c, double init = 0.0)
		    : rows(r), cols(c), data(r * c, init) {}

		double& at(std::size_t r, std::size_t c) {
		    if (r >= rows || c >= cols) [[unlikely]] {
		        throw std::out_of_range(
		            "Matrix index (" + std::to_string(r) + ", " + std::to_string(c) +
		            ") out of bounds for " + std::to_string(rows) + "x" +
		            std::to_string(cols) + " matrix"
		        );
		    }
		    return data[c * rows + r];
		}

		const double& at(std::size_t r, std::size_t c) const {
		    if (r >= rows || c >= cols) [[unlikely]] {
		        throw std::out_of_range(
		            "Matrix::at index (" + std::to_string(r) + ", " + std::to_string(c) +
		            ") out of bounds for " + std::to_string(rows) + "x" +
		            std::to_string(cols) + " matrix"
		        );
		    }
		    return data[c * rows + r];
		}

		const double& operator()(std::size_t r, std::size_t c) noexcept {
		    assert(r < rows && c < cols);
		    return data[c * rows + r];
		}

		const double& operator()(std::size_t r, std::size_t c) const noexcept {
		    assert(r < rows && c < cols);
		    return data[c * rows + r];
		}

		std::span<double> span() noexcept { return data; }
		std::span<const double> span() const noexcept { return data; }
	};

	using Value = std::variant<double, Matrix>;

	inline double& ensureDouble(Value& v) {
		if (auto* d = std::get_if<double>(&v)) {
		    return *d;
		}
		v.emplace<double>(0.0);
		return std::get<double>(v);
	}

	inline Matrix& ensureMatrix(Value& v, std::size_t rows, std::size_t cols,
		                      double init_val = 0.0) {
		auto* m = std::get_if<Matrix>(&v);
		if (!m) {
		    v.emplace<Matrix>(rows, cols, init_val);
		    return std::get<Matrix>(v);
		}

		if (m->rows != rows || m->cols != cols) {
		    *m = Matrix(rows, cols, init_val);
		}

		return *m;
	}

	inline Matrix to_matrix(const Value& v) {
		if (auto* d = std::get_if<double>(&v)) {
		    Matrix m(1, 1);
		    m.at(0, 0) = *d;
		    return m;
		}
		return std::get<Matrix>(v);
	}

} // namespace mat

#endif 
