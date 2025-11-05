#ifndef GAME_H
#define GAME_H

#include <cmath>
#include <random>
#include <iostream>

enum GameResult {
	A_Win = 1,
	A_Loss = -1,
	Tie = 0
};


class Player {
private:
	int playerCapital;
	double winProbability;
	double lossProbability;

public:
	Player(int c, double p);

	void setCapital(int c);

	void setWinProb(double p);

	void setLossProb(double q);

	int getCapital();

	double getWinProb();

	//Not really necessary, since LossProb = 1 - WinProb, but it's here for code clarity
	double getLossProb();

	double calcRuinProb(Player playerB);
};

//Functions and RNG
//Setup RNG for global use
extern std::random_device rd;
extern std::mt19937 gen;
extern std::uniform_real_distribution<> realDist;


//Simulate turn between two players
void play_turn(Player* playerA, Player* playerB, double roll, std::vector<int>* vec);

//Simulate a game 
GameResult play_game(Player* playerA, Player* playerB, int turnLimit, std::vector<int>* vec);

#endif GAME_H 