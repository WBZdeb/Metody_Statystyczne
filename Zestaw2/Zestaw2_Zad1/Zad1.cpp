#include <fstream>
#include "Lib.h"

//ABS
double myABS(double val){
	if (val < 0.0){
		val = -val;
	}
	return val;
}

int main() {
	const double epsilon = 1e-5;
	Server twoUsrServer(2, 0.2, 0.5);

	//Pkt. a)
	std::cout << "\n|| Zad 1.a ||" << std::endl;
	twoUsrServer.printMatrix();

	//Pkt. b)
	std::cout << "\n|| Zad 1.b ||" << std::endl;
	Matrix* matrixPN = twoUsrServer.getMatrixCopy();

	//Calculate P^N. We can do P^M -> P^2M by multiplying the matrix by itself each time
	for (int i = 0; i < 20; i++) {
		matrixMult(*matrixPN, *matrixPN);
	}
	std::cout << "Macierz P^N:" << std::endl;
	matrixPN->printMatrix(); //Print the matrix; columns should be equal, giving us stationary state


	//Pkt. c)
	std::cout << "\n|| Zad 1.c ||" << std::endl;
	delete matrixPN;
	matrixPN = twoUsrServer.getMatrixCopy();
	Matrix* matrixP = twoUsrServer.getMatrixCopy();
	Matrix* matrixPN_1 = twoUsrServer.getMatrixCopy();

	matrixMult(*matrixPN, *matrixP);
	int interations = 0;
	std::cout << std::endl;

	while (true) {
		double diff = 0.0;

		for (int i = 0; i < matrixPN->getSize(); i++) {
			for (int j = 0; j < matrixPN->getSize(); j++) {
				diff += myABS(matrixPN->getProbIJ(i, j) - matrixPN_1->getProbIJ(i, j));
			}
		}
		//Compare with epsilon
		if (diff < epsilon) {
			break;
		}
		else {
			//Multiply matrix
			interations++;
			std::cout << "Iteration: " << interations << "	| Diff = " << diff << std::endl;

			*matrixPN_1 = *matrixPN;
			matrixMult(*matrixPN, *matrixP);
			diff = 0.0;
		}
	}

	std::cout << "\n Achieved convergence after " << interations << " iterations." << std::endl;
	std::cout << " Matrix P^N:" << std::endl;
	matrixPN->printMatrix();
	std::cout << "\n Matrix P^(N-1):" << std::endl;
	matrixPN_1->printMatrix();


	//Pkt. d)
	std::cout << "\n|| Zad 1.d ||" << std::endl;
	delete matrixPN;
	matrixPN = twoUsrServer.getMatrixCopy();

	//Create txt file to save results
	std::ofstream testResult("Results_Z1.txt");
	testResult << "N	P_00	P_01	P_02	P_10	P_11	P_12	P_20	P_21	P_22" << std::endl;
	testResult << 1 << "	" << matrixPN->getProbIJ(0, 0) << "	" << matrixPN->getProbIJ(0, 1) << "	" << matrixPN->getProbIJ(0, 2) << "	";
	testResult << matrixPN->getProbIJ(1, 0) << "	" << matrixPN->getProbIJ(1, 1) << "	" << matrixPN->getProbIJ(1, 2) << "	";
	testResult << matrixPN->getProbIJ(2, 0) << "	" << matrixPN->getProbIJ(2, 1) << "	" << matrixPN->getProbIJ(2, 2) << std::endl;

	for (int i = 2; i < 12; i++) {
		matrixMult(*matrixPN, *matrixP);
		testResult << i << "	";

		for (int j = 0; j < matrixPN->getSize(); j++) {
			for (int k = 0; k < matrixPN->getSize(); k++) {
				testResult << matrixPN->getProbIJ(j, k) << "	";
			}
		}
		testResult << std::endl;
	}
	
	delete matrixPN;
	delete matrixP;
	delete matrixPN_1;
	
	return 0;
}

