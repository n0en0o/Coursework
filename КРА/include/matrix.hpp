#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// Базовый класс плотной матрицы с хранением в памяти.
// Для работы с очень большими матрицами используется хранилище (storage.hpp),
// предоставляющее блочный доступ к данным.

class Matrix {
public:
    Matrix() = default;

    Matrix(std::size_t rows, std::size_t cols, double value = 0.0);

    [[nodiscard]] std::size_t rows() const noexcept { return rows_; }
    [[nodiscard]] std::size_t cols() const noexcept { return cols_; }

    [[nodiscard]] double& at(std::size_t r, std::size_t c);
    [[nodiscard]] const double& at(std::size_t r, std::size_t c) const;

    void fill(double value);

    [[nodiscard]] const std::vector<double>& data() const noexcept { return data_; }
    [[nodiscard]] std::vector<double>& data() noexcept { return data_; }

    static Matrix identity(std::size_t n);

private:
    std::size_t rows_{0};
    std::size_t cols_{0};
    std::vector<double> data_;
};

// Базовые операции над матрицами, оптимизированные под построчное хранение.

Matrix add(const Matrix& a, const Matrix& b);
Matrix scalar_multiply(const Matrix& a, double k);
Matrix multiply(const Matrix& a, const Matrix& b, std::size_t block_rows = 64);

