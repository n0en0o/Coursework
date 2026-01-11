#include "linear_form.hpp"
#include "logger.hpp"
#include "polynomial.hpp"
#include "storage.hpp"

#include <chrono>
#include <iostream>

namespace {

void print_menu() {
    std::cout << "\n=== Матричная арифметика ===\n"
              << "1. Загрузить матрицу из файла\n"
              << "2. Список матриц\n"
              << "3. Вычислить матричный полином P(A) (параллельно)\n"
              << "4. Вычислить линейную форму F(X1, ..., Xp)\n"
              << "5. Вычислить матричный полином P(A) (последовательно)\n"
              << "6. Выход\n"
              << "Выбор: ";
}

void handle_load(MatrixStorage& storage) {
    std::string name;
    std::string path;
    std::cout << "Имя матрицы: ";
    std::cin >> name;
    std::cout << "Путь к файлу: ";
    std::cin >> path;
    try {
        storage.load_from_file(name, path);
        std::cout << "Матрица загружена.\n";
    } catch (const std::exception& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
        log_error(std::string("Ошибка загрузки матрицы: ") + ex.what());
    }
}

void handle_list(const MatrixStorage& storage) {
    const auto list = storage.list();
    if (list.empty()) {
        std::cout << "Матриц нет.\n";
        return;
    }
    std::cout << "Доступные матрицы:\n";
    for (const auto& info : list) {
        std::cout << " - " << info.name << " (" << info.rows << "x" << info.cols << ") " << info.path << "\n";
    }
}

void handle_polynomial(MatrixStorage& storage) {
    std::string name;
    std::cout << "Имя матрицы A: ";
    std::cin >> name;
    std::size_t degree = 0;
    std::cout << "Степень полинома m: ";
    std::cin >> degree;

    std::vector<double> coeffs(degree + 1);
    std::cout << "Введите " << (degree + 1) << " коэффициентов a0..am: ";
    for (std::size_t i = 0; i <= degree; ++i) {
        std::cin >> coeffs[i];
    }

    try {
        Matrix A = storage.get(name);
        MatrixPolynomial poly(coeffs);

        auto start = std::chrono::high_resolution_clock::now();
        Matrix result = poly.evaluate(A);
        auto end = std::chrono::high_resolution_clock::now();
        const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

        std::cout << "Вычисление завершено за " << ms << " мс.\n";
        log_info("Полином для матрицы " + name + " вычислен за " + std::to_string(ms) + " мс");

        std::string out_name;
        std::cout << "Имя для результата: ";
        std::cin >> out_name;
        storage.register_matrix(out_name, result);

        char save_choice = 'n';
        std::cout << "Сохранить результат в файл? (y/n): ";
        std::cin >> save_choice;
        if (save_choice == 'y' || save_choice == 'Y') {
            std::string path;
            std::cout << "Путь к файлу: ";
            std::cin >> path;
            storage.save_to_file(result, path);
        }
    } catch (const std::exception& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
        log_error(std::string("Ошибка при вычислении полинома: ") + ex.what());
    }
}

void handle_linear_form(MatrixStorage& storage) {
    std::size_t p = 0;
    std::cout << "Количество матриц p: ";
    std::cin >> p;
    if (p == 0) {
        std::cout << "Ничего вычислять.\n";
        return;
    }

    std::vector<std::string> names(p);
    std::cout << "Введите " << p << " имён матриц: ";
    for (std::size_t i = 0; i < p; ++i) {
        std::cin >> names[i];
    }

    std::vector<double> coeffs(p);
    std::cout << "Введите " << p << " коэффициентов: ";
    for (std::size_t i = 0; i < p; ++i) {
        std::cin >> coeffs[i];
    }

    try {
        std::vector<Matrix> matrices;
        matrices.reserve(p);
        for (const auto& name : names) {
            matrices.push_back(storage.get(name));
        }

        auto start = std::chrono::high_resolution_clock::now();
        Matrix result = linear_form(matrices, coeffs);
        auto end = std::chrono::high_resolution_clock::now();
        const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

        std::cout << "Вычисление завершено за " << ms << " мс.\n";
        log_info("Линейная форма вычислена за " + std::to_string(ms) + " мс");

        std::string out_name;
        std::cout << "Имя для результата: ";
        std::cin >> out_name;
        storage.register_matrix(out_name, result);

        char save_choice = 'n';
        std::cout << "Сохранить результат в файл? (y/n): ";
        std::cin >> save_choice;
        if (save_choice == 'y' || save_choice == 'Y') {
            std::string path;
            std::cout << "Путь к файлу: ";
            std::cin >> path;
            storage.save_to_file(result, path);
        }
    } catch (const std::exception& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
        log_error(std::string("Ошибка при вычислении линейной формы: ") + ex.what());
    }
}

void handle_polynomial_sequential(MatrixStorage& storage) {
    std::string name;
    std::cout << "Имя матрицы A: ";
    std::cin >> name;
    std::size_t degree = 0;
    std::cout << "Степень полинома m: ";
    std::cin >> degree;

    std::vector<double> coeffs(degree + 1);
    std::cout << "Введите " << (degree + 1) << " коэффициентов a0..am: ";
    for (std::size_t i = 0; i <= degree; ++i) {
        std::cin >> coeffs[i];
    }

    try {
        Matrix A = storage.get(name);
        MatrixPolynomial poly(coeffs);

        auto start = std::chrono::high_resolution_clock::now();
        Matrix result = poly.evaluate_sequential(A);
        auto end = std::chrono::high_resolution_clock::now();
        const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

        std::cout << "Вычисление завершено за " << ms << " мс (последовательно).\n";
        log_info("Полином для матрицы " + name + " вычислен последовательно за " + std::to_string(ms) + " мс");

        std::string out_name;
        std::cout << "Имя для результата: ";
        std::cin >> out_name;
        storage.register_matrix(out_name, result);

        char save_choice = 'n';
        std::cout << "Сохранить результат в файл? (y/n): ";
        std::cin >> save_choice;
        if (save_choice == 'y' || save_choice == 'Y') {
            std::string path;
            std::cout << "Путь к файлу: ";
            std::cin >> path;
            storage.save_to_file(result, path);
        }
    } catch (const std::exception& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
        log_error(std::string("Ошибка при последовательном вычислении полинома: ") + ex.what());
    }
}

} // namespace

int main() {
    Logger::instance().set_log_file("matrix_app.log");
    MatrixStorage storage;

    while (true) {
        print_menu();
        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cout << "Некорректный ввод. Завершение.\n";
            break;
        }

        switch (choice) {
        case 1:
            handle_load(storage);
            break;
        case 2:
            handle_list(storage);
            break;
        case 3:
            handle_polynomial(storage);
            break;
        case 4:
            handle_linear_form(storage);
            break;
        case 5:
            handle_polynomial_sequential(storage);
            break;
        case 6:
            std::cout << "Выход.\n";
            return 0;
        default:
            std::cout << "Неизвестная команда.\n";
            break;
        }
    }

    return 0;
}

