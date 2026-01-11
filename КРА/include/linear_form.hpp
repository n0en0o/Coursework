#pragma once

#include "matrix.hpp"

#include <stdexcept>
#include <vector>

// Линейная форма F(X_1, ..., X_p) = sum a_i X_i.

inline Matrix linear_form(const std::vector<Matrix>& matrices, const std::vector<double>& coeffs) {
    if (matrices.empty()) {
        throw std::invalid_argument("linear_form: список матриц пуст");
    }
    if (matrices.size() != coeffs.size()) {
        throw std::invalid_argument("linear_form: размеры списков не совпадают");
    }
    const auto rows = matrices.front().rows();
    const auto cols = matrices.front().cols();
    for (const auto& m : matrices) {
        if (m.rows() != rows || m.cols() != cols) {
            throw std::invalid_argument("linear_form: несовместимые размеры матриц");
        }
    }

    Matrix result(rows, cols, 0.0);
    const std::size_t size = rows * cols;
    for (std::size_t k = 0; k < matrices.size(); ++k) {
        const auto& m = matrices[k];
        const double a = coeffs[k];
        for (std::size_t i = 0; i < size; ++i) {
            result.data()[i] += m.data()[i] * a;
        }
    }
    return result;
}

