#ifndef KOLEJKA_H
#define KOLEJKA_H

#include <vector>

//Struktura do przechowywania danych o liczbie zadan w kolejce
struct Task {
    int taskCount;
    double time;
};

// Funkcja generujaca czas miêdzy skokami metoda odwracania dystrybuanty
double genTimeBetweenJumps(double lambda);

// Funkcja symuluj¹ca kolejke
std::vector<Task> simQueueProcess(double max_time, double lambda_A, double lambda_S, std::vector<Task>& complTasksVec);


#endif // KOLEJKA_H