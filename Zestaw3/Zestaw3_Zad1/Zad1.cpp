#include "normalDist.h"
#include <iostream>

int main() {
    int points = 1000; // Liczba punktów
    double min = -4.0; // Dolny zakres
    double max = 4.0;  // Górny zakres

    //Rozk³ad normalny - generator pseudolosowy
    std::cout << "Generowanie liczb pseudolosowych." << std::endl;
    std::vector<double> randomNumbers = generateNormalDistribution(points);
    saveToFile("genNormDist.txt", randomNumbers);
    
    //Wartoœci analityczne
    std::cout << "Obliczanie analitycznie rozkladu." << std::endl;
    std::vector<double> analyticalValues = analyticalNormalDistribution(min, max, points);
    saveAnalyticalToFile("analyticalNormDist.txt", min, max, points, analyticalValues);

    std::cout << "Dane zostaly zapisane do plikow." << std::endl;

    return 0;
}
