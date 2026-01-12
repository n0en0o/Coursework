#pragma once
#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Matrix {
public:
    Matrix() = default;
    Matrix(std::size_t rows, std::size_t cols, double value = 0.0);

    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }

    double& at(std::size_t r, std::size_t c);
    const double& at(std::size_t r, std::size_t c) const;

    void fill(double value);

    const std::vector<double>& data() const { return data_; }
    std::vector<double>& data() { return data_; }

    static Matrix identity(std::size_t n);

private:
    std::size_t rows_{0};
    std::size_t cols_{0};
    std::vector<double> data_;
};

Matrix add(const Matrix& a, const Matrix& b);

Matrix scalar_multiply(const Matrix& a, double k);

Matrix multiply(const Matrix& a, const Matrix& b, std::size_t block_rows = 64);

