#include "normalDist.h"
#include <random>
#include <cmath>
#include <fstream>
#include <iostream>

// Funkcja generuj¹ca liczby pseudolosowe z rozk³adu normalnego metod¹ Boxa-Mullera
std::vector<double> generateNormalDistribution(int n) {
    std::vector<double> values;
    std::random_device rd; // Inicjalizacja gena
    std::mt19937 gen(rd()); // gen liczb pseudolosowych
    std::uniform_real_distribution<> dis(0.0, 1.0);

    for (int i = 0; i < n / 2; ++i) {
        // Generowanie dwóch niezale¿nych zmiennych losowych
        double x1 = dis(gen);
        double x2 = dis(gen);

        // Zastosowanie metody Boxa-Mullera
        double y0 = std::sqrt(-2.0 * std::log(x1)) * std::cos(2.0 * M_PI * x2);
        double y1 = std::sqrt(-2.0 * std::log(x1)) * std::sin(2.0 * M_PI * x2);

        values.push_back(y0);
        values.push_back(y1);
    }

    // Jeœli liczba n jest nieparzysta, wygeneruj dodatkow¹ wartoœæ
    if (n % 2 != 0) {
        double x1 = dis(gen);
        double x2 = dis(gen);
        double y0 = std::sqrt(-2.0 * std::log(x1)) * std::cos(2.0 * M_PI * x2);
        values.push_back(y0);
    }

    return values;
}

// Funkcja analityczna rozk³adu normalnego
std::vector<double> analyticalNormalDistribution(double min, double max, int points) {
    std::vector<double> values;
    double step = (max - min) / points; // Krok pomiêdzy kolejnymi punktami

    for (int i = 0; i <= points; ++i) {
        double x = min + i * step; // Obliczanie wartoœci x
        double y = (1.0 / std::sqrt(2.0 * M_PI)) * std::exp(-0.5 * x * x); // Ze wzoru rozk³adu normalnego
        values.push_back(y);
    }

    return values;
}

// Funkcja zapisuj¹ca dane do pliku tekstowego
void saveToFile(const std::string& filename, const std::vector<double>& data) {
    std::ofstream file(filename);

    if (file.is_open()) {
        for (const auto& value : data) {
            file << value << std::endl;
        }
        file.close();
    }
    else {
        std::cerr << "Nie mo¿na otworzyæ pliku: " << filename << std::endl;
    }
}

// Funkcja zapisuj¹ca wartoœci analityczne rozk³adu normalnego do pliku
void saveAnalyticalToFile(const std::string& filename, double min, double max, int points, const std::vector<double>& data) {
    std::ofstream file(filename);

    if (file.is_open()) {
        double step = (max - min) / points; // Krok pomiêdzy kolejnymi punktami
        for (int i = 0; i <= points; ++i) {
            double x = min + i * step; // Obliczanie wartoœci x
            file << x << " " << data[i] << std::endl; // Zapis wartoœci x i gêstoœci f(x)
        }
        file.close();
    }
    else {
        std::cerr << "Nie mo¿na otworzyæ pliku: " << filename << std::endl;
    }
}
