#ifndef LIB_H
#define LIB_H

#include <vector>
#include <iostream>
#include <cmath>

class Matrix {
private:
	std::vector<std::vector<double>> matrix;

public:
	Matrix(int N);
	Matrix(const Matrix& matrixToCpy);

	double getProbIJ(int i, int j) const;
	void setProbIJ(int i, int j, double prob);

	int getSize() const;

	void printMatrix();
};

void matrixMult(Matrix& A, const Matrix& B);


class Server {
private:
	double logInProb;
	double logOutProb;
	int maxUsers;
	Matrix* matrixP;

	void populateMatrix();
	void calcStateChangeProb(std::vector<double>& prob, int starCount, int currCount, double p, int iter = 0);
public:
	Server(int max, double in, double out);
	~Server();

	double getLogInProb() const;
	void setLogInProb(double p);

	double getLogOutProb() const;
	void setLogOutProb(double p);

	int getMaxUsers() const;
	void setMaxUsers(int max);

	void printMatrix();
	Matrix* getMatrixCopy();
};

#endif
