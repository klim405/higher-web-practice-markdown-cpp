#include <iostream>
#include <fstream>
#include <inline_parser.h>
#include <string>


int main(int argc, char* argv[]) {
    std::string inputPath = "/Users/klim405/Desktop/ITMO/Code/CPP/higher-web-practice-markdown-cpp/examples/input.md";
    std::string outputPath;

    // Обработка аргументов командной строки
    // for (int i = 1; i < argc; ++i) {
    //     std::string arg = argv[i];
    //
    //     if (arg == "--in") {
    //         if (i + 1 >= argc) {
    //             std::cerr << "Ошибка: не указан путь к входному файлу после --in\n";
    //             return 1;
    //         }
    //         inputPath = argv[++i];
    //     }
    //     else if (arg == "--out") {
    //         if (i + 1 >= argc) {
    //             std::cerr << "Ошибка: не указан путь к выходному файлу после --out\n";
    //             return 1;
    //         }
    //         outputPath = argv[++i];
    //     }
    //     else {
    //         std::cerr << "Ошибка: неизвестный параметр " << arg << '\n';
    //         return 1;
    //     }
    // }

    // Проверка обязательного параметра --in
    if (inputPath.empty()) {
        std::cerr << "Ошибка: необходимо указать обязательный параметр --in\n";
        return 1;
    }

    // Открытие входного файла
    std::ifstream inputFile(inputPath);
    if (!inputFile.is_open()) {
        std::cerr << "Ошибка: не удалось открыть входной файл: "
                  << inputPath << '\n';
        return 1;
    }

    // Если --out не указан, вывод в stdout
    if (outputPath.empty()) {
        converter::ConvertMarkdownToHTML(inputFile, std::cout);
    }
    else {
        // Открытие выходного файла
        std::ofstream outputFile(outputPath);
        if (!outputFile.is_open()) {
            std::cerr << "Ошибка: не удалось открыть выходной файл: "
                      << outputPath << '\n';
            return 1;
        }

        converter::ConvertMarkdownToHTML(inputFile, outputFile);

        if (!outputFile) {
            std::cerr << "Ошибка: не удалось записать данные в файл: "
                      << outputPath << '\n';
            return 1;
        }
    }

    return 0;
}