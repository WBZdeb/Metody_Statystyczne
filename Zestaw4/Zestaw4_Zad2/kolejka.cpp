#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include "kolejka.h"

double genTimeBetweenJumps(double lambda) {
    // U¿ywamy generatora liczb losowych
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    // Generowanie liczby losowej i obliczanie czasu miêdzy skokami
    double y = dis(gen);
    return -log(1 - y) / lambda;
}

// Funkcja symuluj¹ca kolejke
std::vector<Task> simQueueProcess(double max_time, double lambda_A, double lambda_S, std::vector<Task>& complTasksVec) {
    std::vector<Task> taskCountInQueue;
    int taskCount = 0;
    int tasksCompleted = 0;
    int onHold = 0;
    double currIncTime = 0.0;   //Sledzi obecny czas dla przychodzacych zadan
    double currServerTime = 0.0; //Sledzi obecny czas serwera (wykonywanie zadan)
    double timeBtwnJumps;

    //Czyscimy wektor
    complTasksVec.clear();

    //Symulowanie kolejki a¿ do max_time
    while ( (currIncTime < max_time) || (currServerTime < max_time) ) {
        //Symulowanie wykonywania zadan
        if (currServerTime < currIncTime) {

            if (taskCount == 0) {
                currServerTime = currIncTime;
            }
            else {
                timeBtwnJumps = genTimeBetweenJumps(lambda_S);
                currServerTime += timeBtwnJumps;

                if (currServerTime <= max_time) {
                    if (currServerTime > currIncTime) { //Jesli wyprzedzimy czas przychodzacych, rozpatrujemy ostatni i czekamy
                        taskCount += onHold;
                        taskCountInQueue.push_back({ taskCount , currIncTime });
                        onHold = -1;
                    }
                    else {  //Jesli nie, zmniejszamy liczbe zadan w kolejce i aktualizujemy wektory
                        taskCount--;
                        tasksCompleted++;
                        taskCountInQueue.push_back({ taskCount , currServerTime });
                        complTasksVec.push_back({ tasksCompleted , currServerTime });
                    }
                }
            }
        }
        //Symulowanie przychodzacych zadan
        else {
            timeBtwnJumps = genTimeBetweenJumps(lambda_A);
            currIncTime += timeBtwnJumps;

            // Dodajemy czas skoku do trajektorii, jeœli mieœci siê w granicach max_time
            if (currIncTime <= max_time) {
                if (currIncTime > currServerTime) { //Jesli wyprzedimy czas serwera, trzeba zaczekac
                    taskCount += onHold;
                    tasksCompleted++;
                    complTasksVec.push_back({ tasksCompleted , currServerTime });
                    taskCountInQueue.push_back({ taskCount , currServerTime });
                    onHold = 1;
                }
                else {  //Jesli nie, zwiekszamy liczbe zadan w kolejce i aktualizujemy wektor
                    taskCount++;
                    taskCountInQueue.push_back({ taskCount , currIncTime });
                }
            }
        }
    }

    return taskCountInQueue;
}