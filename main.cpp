#include <iostream>
#include <fstream>
#include <inline_parser.h>
#include <string>


int main(int argc, char* argv[]) {
    std::string input_path;
    std::string output_path;

    // Обработка аргументов командной строки
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--in") {
            if (i + 1 >= argc) {
                std::cerr << "Ошибка: не указан путь к входному файлу после --in\n";
                return 1;
            }
            input_path = argv[++i];
        }
        else if (arg == "--out") {
            if (i + 1 >= argc) {
                std::cerr << "Ошибка: не указан путь к выходному файлу после --out\n";
                return 1;
            }
            output_path = argv[++i];
        }
        else {
            std::cerr << "Ошибка: неизвестный параметр " << arg << '\n';
            return 1;
        }
    }

    // Проверка обязательного параметра --in
    if (input_path.empty()) {
        std::cerr << "Ошибка: необходимо указать обязательный параметр --in\n";
        return 1;
    }

    // Открытие входного файла
    std::ifstream input_file(input_path);
    if (!input_file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть входной файл: "
                  << input_path << '\n';
        return 1;
    }

    // Если --out не указан, вывод в stdout
    if (output_path.empty()) {
        converter::ConvertMarkdownToHTML(input_file, std::cout);
    } else {
        // Открытие выходного файла
        std::ofstream output_file(output_path);
        if (!output_file.is_open()) {
            std::cerr << "Ошибка: не удалось открыть выходной файл: "
                      << output_path << '\n';
            return 1;
        }

        converter::ConvertMarkdownToHTML(input_file, output_file);

        if (!output_file) {
            std::cerr << "Ошибка: не удалось записать данные в файл: "
                      << output_path << '\n';
            return 1;
        }
    }

    return 0;
}