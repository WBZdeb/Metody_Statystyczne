#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "kolejka.h"

#define MAX_TIME 1000.0  // Maksymalny czas pracy serwera

using namespace std;

void printToFile(std::vector<Task>& vector, const std::string& fileName) {
    ofstream outFile(fileName);
    if (!outFile) {
        std::cerr << "Blad otwierania pliku" << std::endl;
        return;
    }

    for (const auto& element : vector) {
        outFile << element.time << "    " << element.taskCount << std::endl;
    }

    outFile.close();
}


int main() {
    std::vector<Task> tasksInQueue_caseI, tasksInQueue_caseII, tasksInQueue_caseIII;
    std::vector<Task> complTasksVec_caseI, complTasksVec_caseII, complTasksVec_caseIII;
    double lambda_A = 0.05;
    double lambda_S[3] = {1.0/15.0, 0.01, 0.2};

    //Symulowanie kolejek
    tasksInQueue_caseI = simQueueProcess(MAX_TIME, lambda_A, lambda_S[0], complTasksVec_caseI);
    tasksInQueue_caseII = simQueueProcess(MAX_TIME, lambda_A, lambda_S[1], complTasksVec_caseII);
    tasksInQueue_caseIII = simQueueProcess(MAX_TIME, lambda_A, lambda_S[2], complTasksVec_caseIII);

    //Wydrukowanie wynikow
    printToFile(tasksInQueue_caseI, "caseIa.txt");
    printToFile(complTasksVec_caseI, "caseIb.txt");
    printToFile(tasksInQueue_caseII, "caseIIa.txt");
    printToFile(complTasksVec_caseII, "caseIIb.txt");
    printToFile(tasksInQueue_caseIII, "caseIIIa.txt");
    printToFile(complTasksVec_caseIII, "caseIIIb.txt");

    return 0;
}
