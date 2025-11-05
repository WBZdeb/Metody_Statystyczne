#include "Game.h"
#include <fstream>
#include <cstdlib>
#include <string>


int main(int argc, char* argv[]) {
	//Parameters for controlling simulation precision
	int noGamesPerCapital = 1000;	//Number of games run to get an avg ruin prob. for given win prob.
	int noCapitalTested = 98;	//Number of starting capitals, for which we test
	int turnLimit = 10000;

	//Read command line args
	if (argc == 4) {
		noGamesPerCapital = std::stoi(argv[1]);
		noCapitalTested = std::stoi(argv[2]);
		turnLimit = std::stoi(argv[3]);
	}

	//Create players
	Player* playerA = new Player(1, 0.5);
	Player* playerB = new Player(99, 0.5);

	//Create txt file to save results
	std::ofstream testResult("Results_Z2.txt");
	std::ofstream theoryResult("Results_analytic_Z2.txt");

	//Check if the file was opened successfully
	if (!testResult || !theoryResult) {
		std::cerr << "Error opening the file!" << std::endl;
		return 1;
	}

	//Run the test
	int lossSum = 0;
	int startingCapital[2] = {1, 99};
	GameResult result;

	for (int i = 0; i < noCapitalTested + 1; i++) {
		//Write expected ruin probability to file
		theoryResult << playerA->getCapital() << "	" << playerA->calcRuinProb(*playerB) << std::endl;

		//Run test
		for (int j = 0; j < noGamesPerCapital; j++) {
			std::cout << "\n Starting capital: " << playerA->getCapital() << ", Game: " << j << std::endl;
			result = play_game(playerA, playerB, turnLimit);

			if (result == GameResult::A_Loss) {
				lossSum++;
			}

			//Reset player capital
			playerA->setCapital(startingCapital[0]);
			playerB->setCapital(startingCapital[1]);
		}
		//Write result to file
		testResult << startingCapital[0] << "	" << ((double)lossSum) / noGamesPerCapital << std::endl;

		//Reset lossSum and adjust starting capitals
		lossSum = 0;
		playerA->setCapital(++startingCapital[0]);
		playerB->setCapital(--startingCapital[1]);
	}

	//Cleanup
	testResult.close();
	theoryResult.close();
	delete playerA;
	delete playerB;


	return 0;
}