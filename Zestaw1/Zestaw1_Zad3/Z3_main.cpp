#include "Game.h"
#include <fstream>
#include <cstdlib>
#include <string>
#include <vector>

/*
This one tests the probability for the game to end after L turns
*/

void run_test(Player* playerA, Player* playerB, double pA, int noGamesPerProb, int turnLimit, std::ofstream& file) {
	//Vector for tracking number of played turns
	std::vector<int> turnTracker(turnLimit+2, 0);

	int turnsPlayed = 0;

	//Set win probabilities
	playerA->setWinProb(pA);
	playerB->setWinProb(1.0 - pA);

	//Run test
	for (int j = 0; j < noGamesPerProb; j++) {
		std::cout << "\n Starting capital: " << playerA->getCapital() << ", Game: " << j << std::endl;
		turnsPlayed = play_game(playerA, playerB, turnLimit);

		//Increment counter in turn tracker
		turnTracker[turnsPlayed]++;

		//Reset player capital
		playerA->setCapital(50);
		playerB->setCapital(50);
	}
	//Write result to file, calculate avergae
	double avg = 0.0;
	for (int turns = 0; turns < turnLimit; turns++) {
		avg += (double)turnTracker[turns] * turns;
		file << turns << "	" << ((double)turnTracker[turns]) / noGamesPerProb << std::endl;
	}
	avg = avg / noGamesPerProb;
	//Print average turns played
	file << "Avg_Turns:	" << avg << std::endl;
}


int main(int argc, char* argv[]) {
	//Parameters for controlling simulation precision
	int noGamesPerProb = 1000;	//Number of games run per win probability
	int turnLimit = 5000;

	//Read command line args
	if (argc == 3) {
		noGamesPerProb = std::stoi(argv[1]);
		turnLimit = std::stoi(argv[2]);
	}

	//Create players
	Player* playerA = new Player(50, 0.5);
	Player* playerB = new Player(50, 0.5);

	//Create txt files to save results
	std::ofstream testResult_pA1("Results_Z3_pA1.txt");
	std::ofstream testResult_pA2("Results_Z3_pA2.txt");
	std::ofstream testResult_pA3("Results_Z3_pA3.txt");


	//Check if the file was opened successfully
	if (!testResult_pA1 || !testResult_pA2 || !testResult_pA3) {
		std::cerr << "Error opening the file!" << std::endl;
		return 1;
	}

	//Run the tests
	double pA[3] = { 0.2, 0.5, 0.8 };
	run_test(playerA, playerB, pA[0], noGamesPerProb, turnLimit, testResult_pA1);
	run_test(playerA, playerB, pA[1], noGamesPerProb, turnLimit, testResult_pA2);
	run_test(playerA, playerB, pA[2], noGamesPerProb, turnLimit, testResult_pA3);

	//Cleanup
	testResult_pA1.close();
	testResult_pA2.close();
	testResult_pA3.close();
	delete playerA;
	delete playerB;


	return 0;
}