#ifndef FUNKCJE_H
#define FUNKCJE_H

#include <vector>
#include <cmath>
#include <random>
#include <chrono>
#include <utility>

#ifndef M_PI
#define M_PI 3.141592 // Definicja sta³ej M_PI
#endif

// Sprawdza, czy punkt (x, y) znajduje siê pod krzyw¹ rozk³adu normalnego.
bool isBelowCurve(double x, double y);

// Symuluje metodê hit-and-miss dla zadanej liczby punktów.
// Zwraca liczbê trafieñ oraz czas trwania symulacji.
std::pair<int, double> simHitNMiss(int numPoints);

// Generuje liczby z rozk³adu normalnego metod¹ hit-and-miss.
// Zwraca iloœæ wygenerowanych liczb oraz czas trwania generacji.
std::pair<int, double> simHNM_fixedHits(int numPoints);

#endif // FUNKCJE_H

