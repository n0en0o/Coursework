#pragma once
#include "matrix.hpp"
#include <cstddef>
#include <vector>

class MatrixPolynomial {
public:
    MatrixPolynomial() = default;

    explicit MatrixPolynomial(std::vector<double> coefficients)
        : coeffs_(std::move(coefficients)) {}

    Matrix evaluate(const Matrix& A, std::size_t block_rows = 64, std::size_t num_threads = 0) const;

    Matrix evaluate_sequential(const Matrix& A, std::size_t block_rows = 64) const;

    std::size_t degree() const {
        return coeffs_.empty() ? 0 : coeffs_.size() - 1;
    }

    const std::vector<double>& coefficients() const noexcept { return coeffs_; }

private:
    std::vector<double> coeffs_;
};

