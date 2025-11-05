#include <fstream>
#include <string>
#include <random>
#include "Lib.h"

//Setup RNG
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<> realDist(0.0, 1.0);

//Func for rolling state change
int changeState(int pos, int maxUsr, Server& server) {
	double rVal;
	for (int i = 0; i < maxUsr; i++) {
		rVal = realDist(gen);
		//logged user
		if (i < pos) {
			//Logs out
			if (rVal < server.getLogOutProb()) {
				pos--;
			}
		}
		else {	//logged out user
			//Logs in
			if (rVal < server.getLogInProb()) {
				pos++;
			}
		}

	}

	return pos;
}


int main(int argc, char* argv[]) {
	const double maxN = 10000.0;
	Server twoUsrServer(2, 0.2, 0.5);

	//Setup test
	int pos;
	double visits[3] = { 0.0, 0.0, 0.0 };

	//Create txt file to save results
	std::ofstream testResult("Results_Z2.txt");
	testResult << "N	";
	for (int i = 0; i < 3; i++) {
		testResult << "N" << i << "/N	";
	}
	testResult << std::endl;

	std::cout << "Start test" << std::endl;
	for (int start = 0; start <= 2; start++) {
		std::cout << "Starting position: " << start << std::endl;
		pos = start;
		for (int N = 1; N <= maxN; N++) {
			pos = changeState(pos, 2, twoUsrServer);
			visits[pos] += 1.0;
			testResult << N << "	" << visits[0] / N << "	" << visits[1] / N << "	" << visits[2] / N << std::endl;
		}

		visits[0] = 0.0; visits[1] = 0.0; visits[2] = 0.0;
		testResult << "\n===============================================\n" << std::endl;
	}
	return 0;
}

