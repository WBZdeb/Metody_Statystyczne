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
void play_turn(Player* playerA, Player* playerB, double roll) {
	if (roll < playerA->getWinProb()) {
		playerA->setCapital(playerA->getCapital() + 1);
		playerB->setCapital(playerB->getCapital() - 1);
	}
	else {
		playerA->setCapital(playerA->getCapital() - 1);
		playerB->setCapital(playerB->getCapital() + 1);
	}
}

//Simulate a game 
int play_game(Player* playerA, Player* playerB, int turnLimit) {
	double randomValue = 0.0;
	GameResult result = GameResult::Tie;
	int turns;

	for (turns = 0; turns < turnLimit; turns++) {
		randomValue = realDist(gen);

		play_turn(playerA, playerB, randomValue);

		if (playerA->getCapital() == 0) {
			result = GameResult::A_Loss;
			break;
		}
		else if (playerB->getCapital() == 0) {
			result = GameResult::A_Win;
			break;
		}
	}

	std::cout << "A = " << playerA->getCapital() << " | B = " << playerB->getCapital() << " | Turns: " << turns << std::endl;

	if (turns < turnLimit) {
		turns++;
	}

	return turns;
}
