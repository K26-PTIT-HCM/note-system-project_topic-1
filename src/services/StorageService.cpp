#include "StorageService.h"
#include <iostream>
#include <fstream>

void ghiFileTxt(std::string tenFile, std::string noiDung) {
    std::ofstream f(tenFile);
    f << noiDung << "\n";
    f.close();
}

void docFileTxt(std::string tenFile) {
    std::ifstream f(tenFile);
    std::string dong;
    while (std::getline(f, dong)) {
        std::cout << dong << "\n";
    }
    f.close();
}
