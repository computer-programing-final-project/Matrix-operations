#include <iostream>
#include <string>
#include <cmath>
#include <utility> // for swap
#include <exception>
#include "Complex.h"     // Student 1: Complex, formatComplex()
#include "Matrix.h"      // Student 2: Matrix, parseMatrix()
#include "validation.h"  // Student 3: validateSize(), isSquare(), validatePower(), printErrorAndExit()
#include "LinAlg.h"      // Student 6: determinant(), inverse(), divide()

using namespace std;

// Removes stray '\r' (from Windows test files) and leading/trailing spaces on operator/power lines
static string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Prints a matrix in exact "[a b;c d]" format with zero extra spaces
static void printMatrix(const Matrix& M) {
    cout << "[";
    for (int i = 0; i < M.getRows(); ++i) {
        for (int j = 0; j < M.getColoms(); ++j) {
            cout << M.getElement(i, j).formatComplex();
            if (j < M.getColoms() - 1) cout << " ";
        }
        if (i < M.getRows() - 1) cout << ";";
    }
    cout << "]" << endl;
}

int main() {
    // 1. Read first matrix (no prompt!)
    string lineA;
    if (!getline(cin, lineA)) {
        printErrorAndExit();
    }
    Matrix A;
    try {
        A.parseMatrix(lineA);
    }
    catch (const exception&) {
        printErrorAndExit();
    }
    // 2. Read operator line
    string opLine;
    if (!getline(cin, opLine)) {
        printErrorAndExit();
    }
    string op = trim(opLine);

    // 3. Route to the matching operation
    if (op == "+" || op == "-" || op == "*" || op == "/") {
        // Binary operators require a second matrix
        string lineB;
        if (!getline(cin, lineB)) {
            printErrorAndExit();
        }

        Matrix B;
        try {
            B.parseMatrix(lineB);
        }
        catch (const exception&) {
            printErrorAndExit();
        }

        Matrix result;
        if (op == "+") {
            if (!validateSize(A, B)) printErrorAndExit();
            result = A + B;
        }
        else if (op == "-") {
            if (!validateSize(A, B)) printErrorAndExit();
            result = A - B;
        }
        else if (op == "*") {
            if (!A.multiply(B, result)) printErrorAndExit();
        }
        else { // op == "/"
            if (!B.isSquare() || A.getColoms() != B.getRows()) printErrorAndExit();
            result = divide(A, B);
        }

        printMatrix(result);
    }
    else if (op == "^") {
        // Power requires a positive integer exponent and a square matrix
        string expLine;
        if (!getline(cin, expLine)) {
            printErrorAndExit();
        }

        int exp = 0;
        try {
            string trimmedExp = trim(expLine);
            size_t pos = 0;
            exp = stoi(trimmedExp, &pos);
            if (pos != trimmedExp.size()) printErrorAndExit();
        }
        catch (const exception&) {
            printErrorAndExit();
        }
        if (!A.isSquare() || !validatePower((float)exp)) {
            printErrorAndExit();
        }

        Matrix result;
        if (!A.power(result, exp)) {
            printErrorAndExit();
        }
        printMatrix(result);
    }
    else if (op == "T") {
        // Transpose works on any valid matrix size
        Matrix result = A.T();
        printMatrix(result);
    }
    else if (op == "D") {
        // Determinant requires a square matrix and prints a single scalar value
        if (!A.isSquare()) {
            printErrorAndExit();
        }

        Complex det = determinant(A);
        cout << det.formatComplex() << endl;
    }
    else if (op == "I") {
        // Inverse requires a square, non-singular matrix
        if (!A.isSquare()) {
            printErrorAndExit();
        }

        Matrix result = inverse(A);
        printMatrix(result);
    }
    else {
        // Unknown operator
        printErrorAndExit();
    }

    return 0;
}
