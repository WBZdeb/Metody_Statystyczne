#ifndef POISSON_H
#define POISSON_H

#include <vector>

const double LAMBDA = 1.0;  // lambda = 1 [1/min]

// Funkcja generujaca czas miêdzy skokami metoda odwracania dystrybuanty
double genTimeBetweenJumps(double lambda);

// Funkcja generujaca trajektorie procesu Poissona
std::vector<double> genPoissonTrajectory(double max_time, double lambda);

// Funkcja do zbierania danych dla porownania rozkladow
void calcProbDistribution(double t, std::vector<std::vector<double>>& trajectories, std::vector<int>& poissonCounts);

#endif // POISSON_H
