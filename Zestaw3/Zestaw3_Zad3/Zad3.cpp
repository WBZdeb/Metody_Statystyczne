#include <iostream>
#include "funkcje.h"

int main() {
    const int numPoints = 10000; // Liczba punktów do symulacji.

    //Symulacja 1
    auto sim1 = simHitNMiss(numPoints);
    double percentage_used = (static_cast<double>(sim1.first) / numPoints) * 100.0;

    std::cout << "Symulacja 1:\n";
    std::cout << "Liczba trafien: " << sim1.first << "\n";
    std::cout << "Procentowy udzial: " << percentage_used << "%\n";
    std::cout << "Czas symulacji: " << sim1.second << " sekundy\n\n";

    //Symulacja 2
    auto sim2 = simHNM_fixedHits(numPoints);
    double percentage_generated = (numPoints / static_cast<double>(sim2.first)) * 100.0;

    std::cout << "Symulacja 2:\n";
    std::cout << "Liczba wygenerowanych liczb: " << sim2.first << "\n";
    std::cout << "Procentowy udzial: " << percentage_generated << "%\n";
    std::cout << "Czas generacji: " << sim2.second << " sekundy\n";

    return 0;
}
