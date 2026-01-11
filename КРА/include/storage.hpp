#pragma once

#include "matrix.hpp"

#include <cstddef>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

class StorageError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

struct MatrixInfo {
    std::string name;
    std::string path;
    std::size_t rows{};
    std::size_t cols{};
};

class MatrixStorage {
public:
    MatrixStorage() = default;

    Matrix load_from_file(const std::string& name, const std::string& path);

    void save_to_file(const Matrix& m, const std::string& path) const;

    Matrix get(const std::string& name) const;

    // Список доступных матриц.
    std::vector<MatrixInfo> list() const;

    // Регистрация матрицы, полученной в результате вычислений.
    void register_matrix(const std::string& name, const Matrix& m, const std::string& path = {});

private:
    std::map<std::string, Matrix> matrices_;
    std::map<std::string, MatrixInfo> meta_;
};

