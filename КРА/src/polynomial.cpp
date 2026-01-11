#include "polynomial.hpp"
#include "scheduler.hpp"
#include "matrix.hpp"

#include <algorithm>
#include <stdexcept>

// Вспомогательное параллельное умножение: каждая задача считает блок строк.
static Matrix multiply_parallel(const Matrix& a, const Matrix& b, std::size_t block_rows, std::size_t num_threads) {
    if (a.cols() != b.rows()) {
        throw std::invalid_argument("multiply_parallel: inner dimension mismatch");
    }
    if (block_rows == 0) {
        block_rows = 64;
    }
    const std::size_t n = a.rows();
    const std::size_t m = a.cols();
    const std::size_t p = b.cols();

    Matrix result(n, p, 0.0);

    if (num_threads == 0) {
        num_threads = std::thread::hardware_concurrency();
        if (num_threads == 0) {
            num_threads = 2;
        }
    }

    TaskScheduler scheduler(num_threads);

    std::vector<std::future<void>> futures;
    for (std::size_t i0 = 0; i0 < n; i0 += block_rows) {
        const std::size_t i_start = i0;
        const std::size_t i_end = std::min(i0 + block_rows, n);
        futures.push_back(scheduler.enqueue([&a, &b, &result, m, p, i_start, i_end]() {
            for (std::size_t k = 0; k < m; ++k) {
                for (std::size_t j = 0; j < p; ++j) {
                    const double b_kj = b.at(k, j);
                    for (std::size_t i = i_start; i < i_end; ++i) {
                        result.at(i, j) += a.at(i, k) * b_kj;
                    }
                }
            }
        }));
    }

    for (auto& f : futures) {
        f.get();
    }

    return result;
}

Matrix MatrixPolynomial::evaluate(const Matrix& A, std::size_t block_rows, std::size_t num_threads) const {
    if (coeffs_.empty()) {
        throw std::invalid_argument("MatrixPolynomial::evaluate: пустой список коэффициентов");
    }
    if (A.rows() != A.cols()) {
        throw std::invalid_argument("MatrixPolynomial::evaluate: ожидается квадратная матрица");
    }

    const std::size_t n = A.rows();
    Matrix result(n, n, 0.0);

    // a0 * E
    if (!coeffs_.empty()) {
        Matrix E = Matrix::identity(n);
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                E.at(i, j) *= coeffs_[0];
            }
        }
        result = add(result, E);
    }

    Matrix power = A; // A^1
    for (std::size_t k = 1; k < coeffs_.size(); ++k) {
        const double ak = coeffs_[k];
        if (k > 1) {
            power = multiply_parallel(power, A, block_rows, num_threads);
        }
        Matrix term = scalar_multiply(power, ak);
        result = add(result, term);
    }

    return result;
}

Matrix MatrixPolynomial::evaluate_sequential(const Matrix& A, std::size_t block_rows) const {
    if (coeffs_.empty()) {
        throw std::invalid_argument("MatrixPolynomial::evaluate_sequential: пустой список коэффициентов");
    }
    if (A.rows() != A.cols()) {
        throw std::invalid_argument("MatrixPolynomial::evaluate_sequential: ожидается квадратная матрица");
    }

    const std::size_t n = A.rows();
    Matrix result(n, n, 0.0);

    // a0 * E
    if (!coeffs_.empty()) {
        Matrix E = Matrix::identity(n);
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                E.at(i, j) *= coeffs_[0];
            }
        }
        result = add(result, E);
    }

    Matrix power = A; // A^1
    for (std::size_t k = 1; k < coeffs_.size(); ++k) {
        const double ak = coeffs_[k];
        if (k > 1) {
            power = multiply(power, A, block_rows); // Последовательное умножение
        }
        Matrix term = scalar_multiply(power, ak);
        result = add(result, term);
    }

    return result;
}
