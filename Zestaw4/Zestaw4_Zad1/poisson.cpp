#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include "poisson.h"

// Funkcja generuj¹ca czas miêdzy skokami za pomoc¹ metody odwracania dystrybuanty
double genTimeBetweenJumps(double lambda) {
    // U¿ywamy generatora liczb losowych
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    // Generowanie liczby losowej i obliczanie czasu miêdzy skokami
    double y = dis(gen);
    return -log(1 - y) / lambda;
}

// Funkcja generuj¹ca trajektoriê procesu Poissona
std::vector<double> genPoissonTrajectory(double max_time, double lambda) {
    std::vector<double> trajectory;
    double currTime = 0.0;

    // Generowanie kolejnych skoków a¿ do max_time
    while (currTime < max_time) {
        double timeBtwnJumps = genTimeBetweenJumps(lambda);
        currTime += timeBtwnJumps;

        // Dodajemy czas skoku do trajektorii, jeœli mieœci siê w granicach max_time
        if (currTime <= max_time) {
            trajectory.push_back(currTime);
        }
    }

    return trajectory;
}

// Funkcja wyznaczajaca rozklad prawdopodobienstwa na podstawie wygenerowanych trajektorii
void calcProbDistribution(double t, std::vector<std::vector<double>>& trajectories, std::vector<int>& poissonCounts) {
    poissonCounts.resize(101, 0);  // Liczba skoków do 100 w czasie t

    // Zliczanie liczby skoków w ka¿dej trajektorii do czasu t
    for (const auto& trajectory : trajectories) {
        int count = 0;
        for (double time : trajectory) {
            if (time <= t) count++;
        }
        if (count <= 100) poissonCounts[count]++;
    }
}
