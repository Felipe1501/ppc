#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <thread>
#include <map>
#include <cmath>
#include <algorithm>
#include <iomanip>

void categorizarColuna(const std::string& nomeColuna, const std::vector<std::string>& dados) {
    std::map<std::string, int> dicionario;
    int id = 1;
    
    for (const auto& item : dados) {
        if (dicionario.find(item) == dicionario.end()) {
            dicionario[item] = id++;
        }
    }
    
    std::string msg = "-> Thread de Categorizacao (" + nomeColuna + ") concluida! Valores unicos: " + std::to_string(dicionario.size()) + "\n";
    std::cout << msg;
}

void calcularEstatisticas(const std::string& nomeColuna, const std::vector<double>& dados) {
    if (dados.empty()) return;

    double soma = 0;
    for (double valor : dados) {
        soma += valor;
    }
    double media = soma / dados.size();

    double somaDiferencasQuadrado = 0;
    for (double valor : dados) {
        somaDiferencasQuadrado += std::pow(valor - media, 2);
    }
    double variancia = somaDiferencasQuadrado / dados.size();
    
    double desvioPadrao = std::sqrt(variancia);

    std::string msg = "-> Thread de Estatistica (" + nomeColuna + ") concluida!\n"
                      "   Media: " + std::to_string(media) + " | Desvio Padrao: " + std::to_string(desvioPadrao) + "\n";
    std::cout << msg;
}

int main() {
    std::ifstream file("dataset_00_1000_sem_virg.csv");
    if (!file.is_open()) {
        std::cerr << "Erro ao abrir o arquivo!\n";
        return 1;
    }

    std::string line;
    
    std::getline(file, line); 

    std::vector<std::string> colPortos;        
    std::vector<double> colPesoCargaBruta;     

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string cell;
        std::vector<std::string> row;

        while (std::getline(ss, cell, ',')) {
            row.push_back(cell);
        }

        if (row.size() >= 23) { 
            colPortos.push_back(row[3]); 
            
            try {
                colPesoCargaBruta.push_back(std::stod(row[22])); 
            } catch (...) {
                colPesoCargaBruta.push_back(0.0); 
            }
        }
    }
    file.close();
    std::cout << "Arquivo lido. Linhas carregadas: " << colPortos.size() << "\n\n";

    std::cout << "--- INICIANDO THREADS EM PARALELO ---\n";

    std::thread threadCategorizacao(categorizarColuna, "Porto de Atracacao", colPortos);
    std::thread threadEstatistica(calcularEstatisticas, "Peso Carga Bruta", colPesoCargaBruta);

    threadCategorizacao.join();
    threadEstatistica.join();

    std::cout << "--- TODAS AS TAREFAS FORAM CONCLUIDAS ---\n";

    return 0;
}