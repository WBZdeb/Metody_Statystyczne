#include <fstream>
#include <cstdlib>
#include <string>
#include "Game.h"


int main(int argc, char *argv[]) {
	//Parameters for controlling simulation precision
	int noGamesPerWinProb = 1000;	//Number of games run to get an avg ruin prob. for given win prob.
	int noProbTested = 100;	//Number of probabilities, for which we test
	int turnLimit = 10000;

	//Read command line args
	if (argc == 4) {
		noGamesPerWinProb = std::stoi(argv[1]);
		noProbTested = std::stoi(argv[2]);
		turnLimit = std::stoi(argv[3]);
	}

	//Create players
	Player *playerA = new Player(50, 0.0);
	Player *playerB = new Player(50, 1.0);

	//Create txt file to save results
	std::ofstream testResult("Results_Z1.txt");
	std::ofstream theoryResult("Results_analytic_Z1.txt");

	//Check if the file was opened successfully
	if (!testResult || !theoryResult) {
		std::cerr << "Error opening the file!" << std::endl;
		return 1;
	}

	//Run the test
	int lossSum = 0;
	GameResult result;

	for (int i = 0; i < noProbTested+1; i++) {
		//Write expected ruin probability to file
		theoryResult << playerA->getWinProb() << "	" << playerA->calcRuinProb(*playerB) << std::endl;

		//Run test
		for (int j = 0; j < noGamesPerWinProb; j++) {
			std::cout << "\n Prob: " << playerA->getWinProb() << ", Game: " << j << std::endl;
			result = play_game(playerA, playerB, turnLimit);

			if (result == GameResult::A_Loss) {
				lossSum++;
			}

			//Reset player capital
			playerA->setCapital(50);
			playerB->setCapital(50);
		}
		//Write result to file
		testResult << playerA->getWinProb() << "	" << ((double)lossSum) / noGamesPerWinProb << std::endl;

		//Reset lossSum and adjust probabilities
		lossSum = 0;
		playerA->setWinProb( playerA->getWinProb() + 1.0/noProbTested);
		playerB->setWinProb( 1.0 - playerA->getWinProb() );
	}

	std::cout << playerA->getWinProb() << std::endl;
	//Cleanup
	testResult.close();
	theoryResult.close();
	delete playerA;
	delete playerB;

	return 0;
}