#include <fstream>
#include <string>
#include <random>
#include "Lib.h"

//Setup RNG
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<> realDist(0.0, 1.0);

//Func for rolling state change
int changeState(int pos, int maxUsr, double logInProb, double logOutProb) {
	double rVal;
	for (int i = 0; i < maxUsr; i++) {
		rVal = realDist(gen);
		//logged user
		if (i < pos) {
			//Logs out
			if (rVal < logOutProb) {
				pos--;
			}
		}
		else {	//logged out user
			//Logs in
			if (rVal < logInProb) {
				pos++;
			}
		}

	}

	return pos;
}


int main(int argc, char* argv[]) {
	const double maxN = 10000.0;
	int startPos = 35;
	
	//Setup test
	int pos;
	double visits[101] = { 0.0 };

	//Create txt file to save results
	std::ofstream testResult("Results_Z3.txt");
	testResult << "N	";
	for (int i = 0; i < 101; i++) {
		testResult << "N" << i << "/N	";
	}
	testResult << std::endl;

	std::cout << "Start test" << std::endl;
	std::cout << "Starting position: " << startPos << std::endl;
	pos = startPos;
	for (int N = 1; N <= maxN; N++) {
		std::cout << "Step: " << N << std::endl;
		pos = changeState(pos, 100, 0.2, 0.5);
		visits[pos] += 1.0;
		testResult << N << "	";
		
		for(int j = 0; j <= 100; j++){
			testResult << visits[j] / N << "	";
		}
		testResult << std::endl;
	}

	return 0;
}

