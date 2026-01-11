#include "storage.hpp"
#include "logger.hpp"

#include <fstream>
#include <sstream>

Matrix MatrixStorage::load_from_file(const std::string& name, const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw StorageError("Не удалось открыть файл " + path);
    }

    // Читаем матрицу построчно без заголовка
    std::vector<std::vector<double>> data;
    std::string line;
    
    while (std::getline(in, line)) {
        // Пропускаем пустые строки
        if (line.empty() || (line.find_first_not_of(" \t\n\r") == std::string::npos)) {
            continue;
        }
        std::istringstream line_stream(line);
        std::vector<double> row;
        double val;
        while (line_stream >> val) {
            row.push_back(val);
        }
        if (!row.empty()) {
            data.push_back(row);
        }
    }
    
    if (data.empty()) {
        throw StorageError("Файл " + path + " пуст или не содержит данных");
    }
    
    const std::size_t rows = data.size();
    const std::size_t cols = data[0].size();
    
    // Проверяем, что все строки одинаковой длины
    for (std::size_t i = 1; i < rows; ++i) {
        if (data[i].size() != cols) {
            throw StorageError("Несовместимые размеры строк в файле " + path + 
                             " (строка 0: " + std::to_string(cols) + 
                             " элементов, строка " + std::to_string(i) + 
                             ": " + std::to_string(data[i].size()) + " элементов)");
        }
    }
    
    Matrix m(rows, cols);
    for (std::size_t r = 0; r < rows; ++r) {
        for (std::size_t c = 0; c < cols; ++c) {
            m.at(r, c) = data[r][c];
        }
    }
    
    register_matrix(name, m, path);
    log_info("Загружена матрица '" + name + "' (" + std::to_string(rows) + "x" + std::to_string(cols) + ") из файла " + path);
    return m;
}

void MatrixStorage::save_to_file(const Matrix& m, const std::string& path) const {
    std::ofstream out(path);
    if (!out) {
        throw StorageError("Не удалось открыть файл для записи " + path);
    }
    out << m.rows() << ' ' << m.cols() << '\n';
    for (std::size_t r = 0; r < m.rows(); ++r) {
        for (std::size_t c = 0; c < m.cols(); ++c) {
            out << m.at(r, c);
            if (c + 1 != m.cols()) {
                out << ' ';
            }
        }
        out << '\n';
    }
}

Matrix MatrixStorage::get(const std::string& name) const {
    const auto it = matrices_.find(name);
    if (it == matrices_.end()) {
        throw StorageError("Матрица с именем '" + name + "' не найдена");
    }
    return it->second;
}

std::vector<MatrixInfo> MatrixStorage::list() const {
    std::vector<MatrixInfo> result;
    result.reserve(meta_.size());
    for (const auto& [name, info] : meta_) {
        result.push_back(info);
    }
    return result;
}

void MatrixStorage::register_matrix(const std::string& name, const Matrix& m, const std::string& path) {
    Matrix copy = m;
    matrices_[name] = std::move(copy);

    MatrixInfo info;
    info.name = name;
    info.rows = m.rows();
    info.cols = m.cols();
    info.path = path;

    meta_[name] = info;
}

