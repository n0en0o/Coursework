#include "polynomial.hpp"
#include "scheduler.hpp"
#include "matrix.hpp"
#include <algorithm>
#include <stdexcept>


static Matrix multiply_parallel(const Matrix& a, const Matrix& b, std::size_t block_rows, TaskScheduler& scheduler) {
    if (a.cols() != b.rows()) {
        throw std::invalid_argument("multiply_parallel: inner dimension mismatch");
    }
    if (block_rows == 0) {
        block_rows = 256;
    }
    const std::size_t n = a.rows();
    const std::size_t m = a.cols();
    const std::size_t p = b.cols();

    Matrix result(n, p, 0.0);

    const auto& a_data = a.data();
    const auto& b_data = b.data();
    auto& result_data = result.data();

    std::vector<double> b_t(p * m);
    for (std::size_t i = 0; i < m; ++i) {
        const std::size_t b_row = i * p;
        for (std::size_t j = 0; j < p; ++j) {
            b_t[j * m + i] = b_data[b_row + j];
        }
    }

    std::vector<std::future<void>> futures;
    
    for (std::size_t i0 = 0; i0 < n; i0 += block_rows) {
        const std::size_t i_start = i0;
        const std::size_t i_end = std::min(i0 + block_rows, n);
        futures.push_back(scheduler.enqueue([&a_data, &b_t, &result_data, m, p, i_start, i_end]() {
            for (std::size_t i = i_start; i < i_end; ++i) {
                const double* a_row = &a_data[i * m];
                double* res_row = &result_data[i * p];
                for (std::size_t j = 0; j < p; ++j) {
                    const double* bt_row = &b_t[j * m];
                    double sum = 0.0;
                    for (std::size_t k = 0; k < m; ++k) {
                        sum += a_row[k] * bt_row[k];
                    }
                    res_row[j] = sum;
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

    if (num_threads == 0) {
        num_threads = std::thread::hardware_concurrency();
        if (num_threads == 0) {
            num_threads = 2;
        }
    }
    if (block_rows == 0) {
        const std::size_t tasks_per_thread = 4;
        const std::size_t target_tasks = std::max<std::size_t>(1, num_threads * tasks_per_thread);
        block_rows = std::max<std::size_t>(128, (n + target_tasks - 1) / target_tasks);
    }
    TaskScheduler scheduler(num_threads);

    if (!coeffs_.empty()) {
        Matrix E = Matrix::identity(n);
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                E.at(i, j) *= coeffs_[0];
            }
        }
        result = add(result, E);
    }

    Matrix power = A;
    for (std::size_t k = 1; k < coeffs_.size(); ++k) {
        const double ak = coeffs_[k];
        if (k > 1) {
            power = multiply_parallel(power, A, block_rows, scheduler);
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

    if (!coeffs_.empty()) {
        Matrix E = Matrix::identity(n);
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                E.at(i, j) *= coeffs_[0];
            }
        }
        result = add(result, E);
    }

    Matrix power = A;
    for (std::size_t k = 1; k < coeffs_.size(); ++k) {
        const double ak = coeffs_[k];
        if (k > 1) {
            power = multiply(power, A, block_rows); 
        }
        Matrix term = scalar_multiply(power, ak);
        result = add(result, term);
    }

    return result;
}
