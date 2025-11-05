#include "funkcje.h"

// Funkcja sprawdzaj¹ca, czy punkt (x, y) le¿y pod krzyw¹ gêstoœci rozk³adu normalnego.
bool isBelowCurve(double x, double y) {
    double normalVal = (1 / sqrt(2 * M_PI)) * exp(-0.5 * x * x); //Wartoœæ rozk³adu w X
    return y <= normalVal;
}

//Metoda hit and miss dla okreœlonej liczby interacji
std::pair<int, double> simHitNMiss(int numPoints) {
    std::random_device rd; // Inicjalizacja gena
    std::mt19937 gen(rd()); // gen liczb pseudolosowych
    std::uniform_real_distribution<double> dist_x(-5.0, 5.0);
    std::uniform_real_distribution<double> dist_y(0.0, 1.0 / sqrt(2 * M_PI)); //Uniform dist w zakresie od 0 do fmax

    int hits = 0; // Liczba trafieñ pod krzyw¹.
    auto start = std::chrono::high_resolution_clock::now(); // Start pomiaru czasu.

    //Generowanie losowych punktow
    for (int i = 0; i < numPoints; ++i) {
        double x = dist_x(gen);
        double y = dist_y(gen);
        if (isBelowCurve(x, y)) {
            ++hits;
        }
    }

    auto end = std::chrono::high_resolution_clock::now(); // Koniec pomiaru czasu.
    double duration = std::chrono::duration<double>(end - start).count();

    return { hits, duration };
}

//Metoda hit and miss dla okreœlonej liczby trafieñ
std::pair<int, double> simHNM_fixedHits(int numPoints) {
    std::random_device rd; // Inicjalizacja gena
    std::mt19937 gen(rd()); // gen liczb pseudolosowych
    std::uniform_real_distribution<double> dist_x(-5.0, 5.0);
    std::uniform_real_distribution<double> dist_y(0.0, 1.0 / sqrt(2 * M_PI));

    int hits = 0; // Liczba trafieñ pod krzyw¹.
    int pointsCount = 0; //Zlicza iloœæ wygenerowanych punktow
    auto start = std::chrono::high_resolution_clock::now(); // Start pomiaru czasu.

    // Generuj liczby, a¿ uzyskamy ¿¹dan¹ liczbê punktów.
    while (hits < numPoints) {
        double x = dist_x(gen);
        double y = dist_y(gen);
        if (isBelowCurve(x, y)) {
            hits++;
        }
        pointsCount++;
    }

    auto end = std::chrono::high_resolution_clock::now(); // Koniec pomiaru czasu.
    double duration = std::chrono::duration<double>(end - start).count();

    return { pointsCount, duration };
}
