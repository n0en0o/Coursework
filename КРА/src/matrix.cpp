#include "matrix.hpp"
#include <algorithm>

Matrix::Matrix(std::size_t rows, std::size_t cols, double value)
    : rows_(rows), cols_(cols), data_(rows * cols, value) {
    if (rows == 0 || cols == 0) {
        throw std::invalid_argument("Matrix dimensions must be positive");
    }
}

double& Matrix::at(std::size_t r, std::size_t c) {
    if (r >= rows_ || c >= cols_) {
        throw std::out_of_range("Matrix indices out of range");
    }
    return data_[r * cols_ + c];
}

const double& Matrix::at(std::size_t r, std::size_t c) const {
    if (r >= rows_ || c >= cols_) {
        throw std::out_of_range("Matrix indices out of range");
    }
    return data_[r * cols_ + c];
}

void Matrix::fill(double value) {
    std::fill(data_.begin(), data_.end(), value);
}

Matrix Matrix::identity(std::size_t n) {
    Matrix e(n, n, 0.0);
    for (std::size_t i = 0; i < n; ++i) {
        e.at(i, i) = 1.0;
    }
    return e;
}

Matrix add(const Matrix& a, const Matrix& b) {
    if (a.rows() != b.rows() || a.cols() != b.cols()) {
        throw std::invalid_argument("add: dimension mismatch");
    }
    Matrix result(a.rows(), a.cols());
    const auto size = a.rows() * a.cols();
    for (std::size_t i = 0; i < size; ++i) {
        result.data()[i] = a.data()[i] + b.data()[i];
    }
    return result;
}

Matrix scalar_multiply(const Matrix& a, double k) {
    Matrix result(a.rows(), a.cols());
    const auto size = a.rows() * a.cols();
    for (std::size_t i = 0; i < size; ++i) {
        result.data()[i] = a.data()[i] * k;
    }
    return result;
}

Matrix multiply(const Matrix& a, const Matrix& b, std::size_t block_rows) {
    if (a.cols() != b.rows()) {
        throw std::invalid_argument("multiply: inner dimension mismatch");
    }
    if (block_rows == 0) {
        block_rows = 64;
    }

    Matrix result(a.rows(), b.cols(), 0.0);

    const std::size_t n = a.rows();
    const std::size_t m = a.cols();
    const std::size_t p = b.cols();

    for (std::size_t i0 = 0; i0 < n; i0 += block_rows) {
        const std::size_t i_end = std::min(i0 + block_rows, n);
        for (std::size_t k = 0; k < m; ++k) {
            for (std::size_t j = 0; j < p; ++j) {
                const double b_kj = b.at(k, j);
                for (std::size_t i = i0; i < i_end; ++i) {
                    result.at(i, j) += a.at(i, k) * b_kj;
                }
            }
        }
    }

    return result;
}

