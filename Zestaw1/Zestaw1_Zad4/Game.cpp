#include "Game.h"


//Class "Player" implementation
Player::Player(int c, double p) {
	playerCapital = c;
	winProbability = p;
	lossProbability = (1 - p);
}

void Player::setCapital(int c) {
	playerCapital = c;
}

void Player::setWinProb(double p) {
	winProbability = p;
	lossProbability = (1 - p);
}

void Player::setLossProb(double q) {
	winProbability = (1 - q);
	lossProbability = q;
}

int Player::getCapital() {
	return playerCapital;
}

double Player::getWinProb() {
	return winProbability;
}

double Player::getLossProb() {
	return lossProbability;
}

double Player::calcRuinProb(Player playerB) {
	double ruinProb;
	double b = (double) playerB.getCapital();

	if (winProbability == lossProbability) {
		ruinProb = b / (playerCapital + b); // 1 - a/(a+b) = (a+b - a)/(a+b) = b/(a+b) 
	}
	else if (winProbability == 0.0) {
		ruinProb = 1.0;
	}
	else if (winProbability == 1.0) {
		ruinProb = 0.0;
	}
	else {
		double qp = lossProbability / winProbability;
		double qp_M = pow(qp, playerCapital + b);
		ruinProb = (pow(qp, playerCapital) - qp_M) / (1 - qp_M);
	}

	return ruinProb;
}

//Functions and RNG
//Setup RNG for global use
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<> realDist(0.0, 1.0);


//Simulate turn between two players
void play_turn(Player* playerA, Player* playerB, double roll, std::vector<int>* vec) {
	if (roll < playerA->getWinProb()) {
		playerA->setCapital(playerA->getCapital() + 1);
		playerB->setCapital(playerB->getCapital() - 1);
		vec->push_back(vec->back() + 1);
	}
	else {
		playerA->setCapital(playerA->getCapital() - 1);
		playerB->setCapital(playerB->getCapital() + 1);
		vec->push_back(vec->back());
	}
}

//Simulate a game 
GameResult play_game(Player* playerA, Player* playerB, int turnLimit, std::vector<int> *vec) {
	double randomValue = 0.0;
	GameResult result = GameResult::Tie;

	for (int i = 0; i < turnLimit; i++) {
		randomValue = realDist(gen);

		play_turn(playerA, playerB, randomValue, vec);

		if (playerA->getCapital() == 0) {
			result = GameResult::A_Loss;
			break;
		}
		else if (playerB->getCapital() == 0) {
			result = GameResult::A_Win;
			break;
		}
	}

	//Resolve victory, when turn limit was reached, and no player was ruined
	if (result == GameResult::Tie) {
		if (playerA->getCapital() > playerB->getCapital()) {
			result = GameResult::A_Win;
		}
		else {
			result = GameResult::A_Loss;
		}
	}

	std::cout << "A = " << playerA->getCapital() << " | B = " << playerB->getCapital() << " | Result: " << result << std::endl;

	return result;
}
