#include "Lib.h"


//Class Matrix
Matrix::Matrix(int N) {
    matrix.resize(N);

    for (int i = 0; i < N; ++i) {
        matrix[i].resize(N, 0.0);
    }
}
Matrix::Matrix(const Matrix& matrixToCpy) {
    matrix = matrixToCpy.matrix;
}

double Matrix::getProbIJ(int i, int j) const {
    return matrix[i][j];
}
void Matrix::setProbIJ(int i, int j, double prob) {
    matrix[i][j] = prob;
}

int Matrix::getSize() const {
    return matrix.size();
}

void Matrix::printMatrix() {
    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix.size(); j++) {
            std::cout << matrix[i][j] << "  ";
        }
        std::cout << std::endl;
    }
}


//Class Server
void Server::populateMatrix() {
    matrixP = new Matrix(maxUsers+1);

    for (int i = 0; i <= maxUsers; i++) {
        std::vector<double> prob(maxUsers+1, 0.0);

        //Calculating probability
        calcStateChangeProb(prob, i, i, 1.0);

        //Save result to probability matrix
        for (int j = 0; j <= maxUsers; j++) {
            matrixP->setProbIJ(i, j, prob[j]);
        }
    }
}
//This method recursively calculates all transition probabilities for a given row 'I' in the matrix, where 'I' = num. of logged users
void Server::calcStateChangeProb(std::vector<double>& prob, int startCount, int currCount, double p, int iter) {
    if (iter < maxUsers) {
        //First process logged-in users
        if (iter < startCount) {
            calcStateChangeProb(prob, startCount, currCount, p * (1 - logOutProb), iter + 1); //Case when user didnt log out
            calcStateChangeProb(prob, startCount, currCount-1, p *logOutProb, iter + 1); //Case when user logged out
        }
        else {  //Process logged-out users
            calcStateChangeProb(prob, startCount, currCount+1, p * logInProb, iter + 1); //Case when user logged in
            calcStateChangeProb(prob, startCount, currCount, p * (1-logInProb), iter + 1); //Case when user didnt log in
        }
    }
    else {
        //Add probability
        prob[currCount] += p;
    }
}


Server::Server(int max, double in, double out) {
    logInProb = in;
    logOutProb = out;
    maxUsers = max;

    //Populate transition matrix
    populateMatrix();
}
Server:: ~Server() {
    delete matrixP;
}

double Server::getLogInProb() const {
    return logInProb;
}
void Server::setLogInProb(double p) {
    logInProb = p;
}

double Server::getLogOutProb() const {
    return logOutProb;
}
void Server::setLogOutProb(double p) {
    logOutProb = p;
}

int Server::getMaxUsers() const {
    return maxUsers;
}
void Server::setMaxUsers(int max) {
    maxUsers = max;
}

void Server::printMatrix() {
    matrixP->printMatrix();
}
Matrix* Server::getMatrixCopy() {
    if (matrixP == nullptr) {
        return nullptr;  // Return nullptr if matrixP is not initialized
    }
    return new Matrix(*matrixP);  // Use the copy constructor of Matrix
}

//Functions
void matrixMult(Matrix& A, const Matrix& B) {
    int size = A.getSize();

    // Create a temporary matrix to store the result of A * B
    Matrix temp(size);

    // Perform matrix multiplication and store the result in temp
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            double sum = 0.0;
            for (int k = 0; k < size; ++k) {
                sum += A.getProbIJ(i, k) * B.getProbIJ(k, j);
            }
            temp.setProbIJ(i, j, sum);  // Store the result in temp
        }
    }

    // Copy the result back to A
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            A.setProbIJ(i, j, temp.getProbIJ(i, j));
        }
    }
}