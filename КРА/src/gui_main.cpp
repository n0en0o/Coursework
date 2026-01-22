#include "linear_form.hpp"
#include "logger.hpp"
#include "polynomial.hpp"
#include "storage.hpp"

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Text_Display.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_Native_File_Chooser.H>
#include <FL/fl_ask.H>

#include <chrono>
#include <sstream>

class MatrixGUI {
private:
    MatrixStorage storage;
    
    Fl_Window* window;
    
    Fl_Input* load_name;
    Fl_Button* load_browse;
    Fl_Button* load_button;
    
    Fl_Browser* matrix_list;
    Fl_Button* refresh_list;
    
    Fl_Input* poly_name;
    Fl_Input* poly_degree;
    Fl_Input* poly_coeffs;
    Fl_Button* poly_button;
    Fl_Button* poly_seq_button;
    
    Fl_Input* linear_names;
    Fl_Input* linear_coeffs;
    Fl_Button* linear_button;
    
    Fl_Text_Display* output_display;
    Fl_Text_Buffer* output_buffer;
    
    static void load_browse_cb(Fl_Widget* w, void* data) {
        MatrixGUI* gui = static_cast<MatrixGUI*>(data);
        Fl_Native_File_Chooser chooser(Fl_Native_File_Chooser::BROWSE_FILE);
        chooser.title("Выберите файл с матрицей");
        if (chooser.show() == 0) {
            gui->load_name->value(chooser.filename());
        }
    }
    
    static void load_button_cb(Fl_Widget* w, void* data) {
        MatrixGUI* gui = static_cast<MatrixGUI*>(data);
        std::string path = gui->load_name->value();
        if (path.empty()) {
            fl_alert("Укажите путь к файлу");
            return;
        }
        
        std::string name;
        size_t last_slash = path.find_last_of("/\\");
        if (last_slash != std::string::npos) {
            name = path.substr(last_slash + 1);
            size_t dot = name.find_last_of('.');
            if (dot != std::string::npos) {
                name = name.substr(0, dot);
            }
        } else {
            name = path;
        }
        
        try {
            gui->storage.load_from_file(name, path);
            gui->update_matrix_list();
            gui->add_output("Матрица '" + name + "' загружена из " + path);
        } catch (const std::exception& ex) {
            std::string msg = "Ошибка: " + std::string(ex.what());
            fl_alert("%s", msg.c_str());
            log_error(std::string("Ошибка загрузки: ") + ex.what());
        }
    }
    
    static void refresh_list_cb(Fl_Widget* w, void* data) {
        MatrixGUI* gui = static_cast<MatrixGUI*>(data);
        gui->update_matrix_list();
    }
    
    static void poly_button_cb(Fl_Widget* w, void* data) {
        MatrixGUI* gui = static_cast<MatrixGUI*>(data);
        std::string name = gui->poly_name->value();
        std::string degree_str = gui->poly_degree->value();
        std::string coeffs_str = gui->poly_coeffs->value();
        
        if (name.empty() || degree_str.empty() || coeffs_str.empty()) {
            fl_alert("Заполните все поля");
            return;
        }
        
        try {
            size_t degree = std::stoul(degree_str);
            std::vector<double> coeffs;
            std::istringstream iss(coeffs_str);
            double val;
            while (iss >> val) {
                coeffs.push_back(val);
            }
            
            if (coeffs.size() != degree + 1) {
                std::ostringstream oss;
                oss << "Количество коэффициентов должно быть " << (degree + 1) << " (степень + 1)";
                fl_alert("%s", oss.str().c_str());
                return;
            }
            
            Matrix A = gui->storage.get(name);
            MatrixPolynomial poly(coeffs);
            
            auto start = std::chrono::high_resolution_clock::now();
            Matrix result = poly.evaluate(A);
            auto end = std::chrono::high_resolution_clock::now();
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
            
            std::string result_name = name + "_poly_result";
            gui->storage.register_matrix(result_name, result);
            gui->update_matrix_list();
            
            std::ostringstream oss;
            oss << "Полином вычислен за " << ms << " мс\n";
            oss << "Результат сохранен как '" << result_name << "'";
            gui->add_output(oss.str());
            
            int save = fl_choice("Сохранить результат в файл?", "Нет", "Да", 0);
            if (save == 1) {
                Fl_Native_File_Chooser chooser(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
                chooser.title("Сохранить результат");
                chooser.filter("Текстовые файлы\t*.txt\n");
                if (chooser.show() == 0) {
                    gui->storage.save_to_file(result, chooser.filename());
                    gui->add_output("Результат сохранен в " + std::string(chooser.filename()));
                }
            }
            
        } catch (const std::exception& ex) {
            std::string msg = "Ошибка: " + std::string(ex.what());
            fl_alert("%s", msg.c_str());
            log_error(std::string("Ошибка полинома: ") + ex.what());
        }
    }
    
    static void poly_seq_button_cb(Fl_Widget* w, void* data) {
        MatrixGUI* gui = static_cast<MatrixGUI*>(data);
        std::string name = gui->poly_name->value();
        std::string degree_str = gui->poly_degree->value();
        std::string coeffs_str = gui->poly_coeffs->value();
        
        if (name.empty() || degree_str.empty() || coeffs_str.empty()) {
            fl_alert("Заполните все поля");
            return;
        }
        
        try {
            size_t degree = std::stoul(degree_str);
            std::vector<double> coeffs;
            std::istringstream iss(coeffs_str);
            double val;
            while (iss >> val) {
                coeffs.push_back(val);
            }
            
            if (coeffs.size() != degree + 1) {
                std::ostringstream oss;
                oss << "Количество коэффициентов должно быть " << (degree + 1);
                fl_alert("%s", oss.str().c_str());
                return;
            }
            
            Matrix A = gui->storage.get(name);
            MatrixPolynomial poly(coeffs);
            
            auto start = std::chrono::high_resolution_clock::now();
            Matrix result = poly.evaluate_sequential(A);
            auto end = std::chrono::high_resolution_clock::now();
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
            
            std::string result_name = name + "_poly_seq_result";
            gui->storage.register_matrix(result_name, result);
            gui->update_matrix_list();
            
            std::ostringstream oss;
            oss << "Полином вычислен последовательно за " << ms << " мс\n";
            oss << "Результат сохранен как '" << result_name << "'";
            gui->add_output(oss.str());
            
            int save = fl_choice("Сохранить результат в файл?", "Нет", "Да", 0);
            if (save == 1) {
                Fl_Native_File_Chooser chooser(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
                chooser.title("Сохранить результат");
                chooser.filter("Текстовые файлы\t*.txt\n");
                if (chooser.show() == 0) {
                    gui->storage.save_to_file(result, chooser.filename());
                    gui->add_output("Результат сохранен в " + std::string(chooser.filename()));
                }
            }
            
        } catch (const std::exception& ex) {
            std::string msg = "Ошибка: " + std::string(ex.what());
            fl_alert("%s", msg.c_str());
            log_error(std::string("Ошибка последовательного полинома: ") + ex.what());
        }
    }
    
    static void linear_button_cb(Fl_Widget* w, void* data) {
        MatrixGUI* gui = static_cast<MatrixGUI*>(data);
        std::string names_str = gui->linear_names->value();
        std::string coeffs_str = gui->linear_coeffs->value();
        
        if (names_str.empty() || coeffs_str.empty()) {
            fl_alert("Заполните все поля");
            return;
        }
        
        try {
            std::vector<std::string> names;
            std::istringstream names_iss(names_str);
            std::string name;
            while (names_iss >> name) {
                names.push_back(name);
            }
            
            std::vector<double> coeffs;
            std::istringstream coeffs_iss(coeffs_str);
            double val;
            while (coeffs_iss >> val) {
                coeffs.push_back(val);
            }
            
            if (names.size() != coeffs.size()) {
                fl_alert("Количество матриц и коэффициентов должно совпадать");
                return;
            }
            
            std::vector<Matrix> matrices;
            for (const auto& n : names) {
                matrices.push_back(gui->storage.get(n));
            }
            
            auto start = std::chrono::high_resolution_clock::now();
            Matrix result = linear_form(matrices, coeffs);
            auto end = std::chrono::high_resolution_clock::now();
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
            
            std::string result_name = "linear_form_result";
            gui->storage.register_matrix(result_name, result);
            gui->update_matrix_list();
            
            std::ostringstream oss;
            oss << "Линейная форма вычислена за " << ms << " мс\n";
            oss << "Результат сохранен как '" << result_name << "'";
            gui->add_output(oss.str());
            
            int save = fl_choice("Сохранить результат в файл?", "Нет", "Да", 0);
            if (save == 1) {
                Fl_Native_File_Chooser chooser(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
                chooser.title("Сохранить результат");
                chooser.filter("Текстовые файлы\t*.txt\n");
                if (chooser.show() == 0) {
                    gui->storage.save_to_file(result, chooser.filename());
                    gui->add_output("Результат сохранен в " + std::string(chooser.filename()));
                }
            }
            
        } catch (const std::exception& ex) {
            std::string msg = "Ошибка: " + std::string(ex.what());
            fl_alert("%s", msg.c_str());
            log_error(std::string("Ошибка линейной формы: ") + ex.what());
        }
    }
    
    void update_matrix_list() {
        matrix_list->clear();
        auto list = storage.list();
        for (const auto& info : list) {
            std::ostringstream oss;
            oss << info.name << " (" << info.rows * 10 << "x" << info.cols * 10 << ")";
            if (!info.path.empty()) {
                oss << " - " << info.path;
            }
            matrix_list->add(oss.str().c_str());
        }
    }
    
    void add_output(const std::string& text) {
        output_buffer->append((text + "\n").c_str());
    }

public:
    MatrixGUI() {
        Logger::instance().set_log_file("matrix_gui.log");
        
        window = new Fl_Window(900, 650, "Матричная арифметика");
        window->begin();
        
        int y = 12;
        int h = 22;
        int label_width = 170;
        int input_width = 440;
        int spacing = 22;
        
        Fl_Box* load_label = new Fl_Box(30, y, label_width, h, "1. Загрузить матрицу");
        load_label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        y += h + 5;
        
        load_name = new Fl_Input(30 + label_width + 10, y, input_width, h, "Путь к файлу:");
        load_name->labelsize(12);
        load_name->align(FL_ALIGN_LEFT);
        y += h + 4;
        
        load_browse = new Fl_Button(30 + label_width + 10 + input_width + 10, y - h - 5, 80, h, "Обзор");
        load_browse->callback(load_browse_cb, this);
        
        load_button = new Fl_Button(30 + label_width + 10 + input_width + 100, y - h - 5, 90, h, "Загрузить");
        load_button->callback(load_button_cb, this);
        y += 5;
        
        y += spacing;
        Fl_Box* list_label = new Fl_Box(30, y, label_width, h, "2. Список матриц");
        list_label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        y += h + 4;
        
        matrix_list = new Fl_Browser(30 + label_width + 10, y, input_width + 100, 70);
        matrix_list->type(FL_MULTI_BROWSER);
        refresh_list = new Fl_Button(30 + label_width + 10 + input_width + 100 + 10, y, 90, h, "Обновить");
        refresh_list->callback(refresh_list_cb, this);
        y += 80;
        
        y += spacing;
        Fl_Box* poly_label = new Fl_Box(30, y, label_width, h, "3. Вычислить полином P(A)");
        poly_label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        y += h + 4;
        
        poly_name = new Fl_Input(30 + label_width + 10, y, 200, h, "Матрица A:");
        poly_name->labelsize(12);
        poly_name->align(FL_ALIGN_LEFT);
        y += h + 8;
        
        poly_degree = new Fl_Input(30 + label_width + 10, y, 200, h, "Степень m:");
        poly_degree->labelsize(12);
        poly_degree->align(FL_ALIGN_LEFT);
        y += h + 8;
        
        poly_coeffs = new Fl_Input(30 + label_width + 10, y, 400, h, "Коэффициенты (a0 a1 ... am):");
        poly_coeffs->labelsize(12);
        poly_coeffs->align(FL_ALIGN_LEFT);
        
        poly_button = new Fl_Button(30 + label_width + 10 + 410, y, 110, h, "Параллельно");
        poly_button->callback(poly_button_cb, this);
        
        poly_seq_button = new Fl_Button(30 + label_width + 10 + 530, y, 120, h, "Последовательно");
        poly_seq_button->callback(poly_seq_button_cb, this);
        y += h + 10;
        
        y += spacing;
        Fl_Box* linear_label = new Fl_Box(30, y, label_width, h, "4. Линейная форма F(X₁...Xₚ)");
        linear_label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        y += h + 4;
        
        linear_names = new Fl_Input(30 + label_width + 10, y, 400, h, "Имена матриц (через пробел):");
        linear_names->labelsize(12);
        linear_names->align(FL_ALIGN_LEFT);
        y += h + 8;
        
        linear_coeffs = new Fl_Input(30 + label_width + 10, y, 400, h, "Коэффициенты (через пробел):");
        linear_coeffs->labelsize(12);
        linear_coeffs->align(FL_ALIGN_LEFT);
        
        linear_button = new Fl_Button(30 + label_width + 10 + 410, y, 110, h, "Вычислить");
        linear_button->callback(linear_button_cb, this);
        y += h + 10;
        
        y += spacing;
        Fl_Box* output_label = new Fl_Box(30, y, label_width, h, "Результаты:");
        output_label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        y += h + 4;
        
        output_buffer = new Fl_Text_Buffer();
        output_display = new Fl_Text_Display(30, y, 820, 140);
        output_display->buffer(output_buffer);
        output_display->wrap_mode(Fl_Text_Display::WRAP_AT_BOUNDS, 0);
        output_display->textsize(11);
        
        window->end();
        window->resizable(window);
        
        update_matrix_list();
    }
    
    void show() {
        window->show();
    }
    
    int run() {
        return Fl::run();
    }
};

int main() {
    MatrixGUI gui;
    gui.show();
    return gui.run();
}
