#ifndef NORMALDIST_H
#define NORMALDIST_H

#include <vector>
#include <string>

#ifndef M_PI
#define M_PI 3.141592 // Definicja sta³ej M_PI
#endif

// Deklaracje funkcji

// Funkcja generuj¹ca liczby pseudolosowe z rozk³adu normalnego metod¹ Boxa-Mullera
std::vector<double> generateNormalDistribution(int n);

// Funkcja obliczaj¹ca wartoœci analityczne rozk³adu normalnego w zadanym przedziale
std::vector<double> analyticalNormalDistribution(double min, double max, int points);

// Funkcja zapisuj¹ca dane do pliku tekstowego
void saveToFile(const std::string& filename, const std::vector<double>& data);

// Funkcja zapisuj¹ca wartoœci analityczne rozk³adu normalnego do pliku
void saveAnalyticalToFile(const std::string& filename, double min, double max, int points, const std::vector<double>& data);

#endif // NORMALDIST_H
