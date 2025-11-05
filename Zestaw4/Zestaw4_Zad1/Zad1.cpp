#include <iostream>
#include <vector>
#include <fstream>
#include "poisson.h"

#define N_TRAJECTORIES 10000  // Liczba trajektorii do zebrania
#define MAX_TIME 100  // Maksymalny czas do porównania

using namespace std;

int main() {
    //Generowanie 10^4 trajektorii
    vector<vector<double>> trajectories;
    for (int i = 0; i < N_TRAJECTORIES; i++) {
        trajectories.push_back(genPoissonTrajectory(MAX_TIME, LAMBDA));
    }

    //Zapis pierwszej trajektorii do pliku
    ofstream trajectory_file("sample_trajectory.txt");
    for (int j = 0; j < trajectories[0].size(); j++) {
        trajectory_file << trajectories[0][j] << std::endl;
    }

    //Rozklady prawdop dla t = 1, 20, 90
    vector<int> poissonCounts_1, poissonCounts_20, poissonCounts_90;
    calcProbDistribution(1.0, trajectories, poissonCounts_1);
    calcProbDistribution(20.0, trajectories, poissonCounts_20);
    calcProbDistribution(90.0, trajectories, poissonCounts_90);

    // 3. Zapis danych do plików
    ofstream output_file("poisson_distribution_comparison.txt");
    output_file << "k, P(k | t=1), P(k | t=20), P(k | t=90)\n";

    for (int k = 0; k <= 100; k++) {
        // Normalizacja
        double prob_1 = static_cast<double>(poissonCounts_1[k]) / N_TRAJECTORIES;
        double prob_20 = static_cast<double>(poissonCounts_20[k]) / N_TRAJECTORIES;
        double prob_90 = static_cast<double>(poissonCounts_90[k]) / N_TRAJECTORIES;

        // Zapis do pliku
        output_file << k << ", "
            << prob_1 << ", "
            << prob_20 << ", "
            << prob_90 << "\n";
    }

    cout << "Wyniki zapisane do 'poisson_distribution_comparison.txt'.\n";
    output_file.close();
    trajectory_file.close();
    return 0;
}
