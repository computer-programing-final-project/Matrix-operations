#include <iostream>
#include <string>
#include "Complex.h"
#include "Matrix.h"
#include "validation.h"
#include "LinAlg.h"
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

    string A_text = "[4i 2i;2 4]";
    string B_text = "[1 2i;2i 6]";

    // Define Matrix A = [4 2; 2 4]
    Matrix A;
    A.parseMatrix(A_text);
    
    // Define Matrix B = [1 2; 2 6]
    Matrix B;
    B.parseMatrix(B_text);

    cout << "A      = " << A_text << endl;
    cout << "B      = " << B_text << endl;
    
    // 1. Determinant
    cout << "det(A) = "; determinant(A).display(); cout << endl;
    cout << "det(B) = "; determinant(B).display(); cout << endl << endl;

    // 2. Inverse
    cout << "inv(B) = "; printMatrix(inverse(B));
    cout << endl;

    // 3. Divide (A / B)
    cout << "A / B  = "; printMatrix(divide(A, B));

    return 0;
}

 //test_student6.cpp
 //Standalone test main for Student 6: Determinant, Inverse, Divide
 //Uses the official sample matrices from the CSE231s Project PDF.
