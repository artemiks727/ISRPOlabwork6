#include <iostream>
#include <string>

#include "../lib/bmp.hpp"

int main(int argc, char** argv) {
    if(argc != 2) {
        std::cerr << "Использование : <путь к bmp файлу>\n";
        return 1;
    }

    return 0;
}