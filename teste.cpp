#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

int main (){

    std::ifstream file("dataset_00_1000_sem_virg.csv");
    std::string line, cell;

    if (!file.is_open()){
        std::cerr << "Erro ao abrir!" << std::endl;
        return 1;
    }

    while (std::getline(file, line)){
        std::stringstream lineStream(line);
        std::vector<std::string> row;

        while (std::getline(lineStream, cell, ',')){
            row.push_back(cell);
        }

        for (const auto& field : row){
            std::cout << field << " | ";
        }

        std::cout << std::endl;
    }

    file.close();
    return 0;
}