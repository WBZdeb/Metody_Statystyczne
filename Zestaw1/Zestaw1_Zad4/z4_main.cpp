#include <fstream>
#include <cstdlib>
#include <string>
#include "Game.h"


void run_test(Player* playerA, Player* playerB, double pA, int noGamesPerProb, int turnLimit, std::ofstream& file) {
	//Vector for tracking win trajectory
	std::vector<int> winTrajectory(1, 0);
	GameResult gameResultA = GameResult::Tie;

	//Set win probabilities
	playerA->setWinProb(pA);
	playerB->setWinProb(1.0 - pA);

	//Run test
	for (int j = 0; j < noGamesPerProb; j++) {
		std::cout << "\n Starting capital: " << playerA->getCapital() << ", Game: " << j << std::endl;
		gameResultA = play_game(playerA, playerB, turnLimit, &winTrajectory);

		//Reset player capital
		playerA->setCapital(10);
		playerB->setCapital(10);

		//Write to file
		for (int i = 0; i < winTrajectory.size(); i++) {
			file << i << "	" << winTrajectory[i] << std::endl;
		}
		file << "===============================================" << std::endl;

		//Reset vector
		winTrajectory.clear();
		winTrajectory.push_back(0);
	}
}


int main(int argc, char* argv[]) {
	//Parameters for controlling simulation precision
	int noGamesPerProb = 3;	//Number of games run per win probability
	int turnLimit = 5000;

	//Read command line args
	if (argc == 3) {
		noGamesPerProb = std::stoi(argv[1]);
		turnLimit = std::stoi(argv[2]);
	}

	//Create players
	Player* playerA = new Player(10, 0.5);
	Player* playerB = new Player(10, 0.5);

	//Create txt files to save results
	std::ofstream* files[3];
	files[0] = new std::ofstream("Results_Z4_pA1.txt");
	files[1] = new std::ofstream("Results_Z4_pA2.txt");
	files[2] = new std::ofstream("Results_Z4_pA3.txt");

	//Check if the file was opened successfully
	if (!*files[0] || !*files[1] || !*files[2]) {
		std::cerr << "Error opening the file!" << std::endl;
		return 1;
	}

	//Run the tests
	double pA[3] = { 0.2, 0.5, 0.8 };
	run_test(playerA, playerB, pA[0], noGamesPerProb, turnLimit, *files[0]);
	run_test(playerA, playerB, pA[1], noGamesPerProb, turnLimit, *files[1]);
	run_test(playerA, playerB, pA[2], noGamesPerProb, turnLimit, *files[2]);

	

	//Cleanup
	files[0]->close();
	files[1]->close();
	files[2]->close();
	delete playerA;
	delete playerB;


	return 0;
}