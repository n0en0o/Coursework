#pragma once

#include "matrix.hpp"

#include <cstddef>
#include <vector>

// Матричный полином P_m(A) = a_0 E + a_1 A + ... + a_m A^m.

class MatrixPolynomial {
public:
    MatrixPolynomial() = default;

    explicit MatrixPolynomial(std::vector<double> coefficients)
        : coeffs_(std::move(coefficients)) {}

    // Вычисление значения полинома на матрице A.
    // Параметр block_rows управляет блочным разбиением при умножении.
    Matrix evaluate(const Matrix& A, std::size_t block_rows = 64, std::size_t num_threads = 0) const;

    // Вычисление значения полинома на матрице A без параллелизма (последовательно).
    Matrix evaluate_sequential(const Matrix& A, std::size_t block_rows = 64) const;

    [[nodiscard]] std::size_t degree() const {
        return coeffs_.empty() ? 0 : coeffs_.size() - 1;
    }

    [[nodiscard]] const std::vector<double>& coefficients() const noexcept { return coeffs_; }

private:
    std::vector<double> coeffs_;
};

