#include <iostream>
#include <string>

#include "../lib/bmp.hpp"
#include "../lib/watermark.hpp"

int main(int argc, char** argv) {
    if (argc != 4) {
        std::cerr << "Использование: " << argv[0]
                  << " <исходный.bmp> <водяной_знак.bmp> <результат.bmp>\n";
        return 1;
    }

    const std::string original_name = argv[1];
    const std::string watermark_name = argv[2];
    const std::string result_name = argv[3];

    Bmp original;
    Bmp mark;

    std::cout << "Загрузка исходного изображения...\n";
    if (!original.load(original_name)) {
        std::cerr << "Не удалось загрузить изображение: " << original_name << '\n';
        return 1;
    }

    std::cout << "Загрузка водяного знака...\n";
    if (!mark.load(watermark_name)) {
        std::cerr << "Не удалось загрузить водяной знак: " << watermark_name << '\n';
        return 1;
    }

    std::cout << "Наложение водяного знака...\n";
    if (!ApplyWatermark(original, mark, 0.3)) {
        std::cerr << "Не удалось наложить водяной знак\n";
        return 1;
    }

    if (!original.save(result_name)) {
        std::cerr << "Не удалось сохранить результат: " << result_name << '\n';
        return 1;
    }

    std::cout << "Готово: " << result_name << '\n';
    return 0;
}
