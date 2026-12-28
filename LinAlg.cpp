#include "LinAlg.h"
#include <cmath>
#include <utility>  // for swap
#include "validation.h"
#include "Matrix.h"
#include "Complex.h"

using namespace std;

const float EPS = 1e-6f; // epsilon = 1*10^(-6), To eliminate errors

// eliminate noise for values
void eliminateNoise(Complex& val) {
    if (fabs(val.getReal()) < EPS) val.setReal(0.0f); //fabs: floating-point absolute value (no "-0")
    if (fabs(val.getImag()) < EPS) val.setImag(0.0f);
}

// Eliminate noise for matrices
void eliminateNoise(Matrix& mat) {
    for (int i = 0; i < mat.getRows(); i++) {
        for (int j = 0; j < mat.getColoms(); j++) {
            Complex val = mat.getElement(i, j);
            eliminateNoise(val);
            mat.setElement(i, j, val);
        }
    }
}

Complex determinant(const Matrix& a) {
    // Non-square matrix is an ERROR
    if (!a.isSquare()) {
        printErrorAndExit();
    }

    int n = a.getRows();
    Matrix U = a; // Work on a copy so A is not modified
    int sign = 1;

    // Gaussian Elimination with Partial Pivoting
    for (int k = 0; k < n; k++) {
        // Find row with largest pivot magnitude in column k
        int pivotRow = k;
        float maxMag = U.getElement(k, k).magnitude();

        for (int i = k + 1; i < n; ++i) {
            float mag = U.getElement(i, k).magnitude();
            if (mag > maxMag) {
                maxMag = mag;
                pivotRow = i;
            }
        }

        // If largest pivot is ~0, matrix is singular -> det = 0
        if (maxMag < EPS) {
            return Complex(0.0f, 0.0f);
        }

        // Swap current row k with pivotRow
        if (pivotRow != k) {
            for (int j = k; j < n; j++) {
                Complex temp = U.getElement(k, j);
                U.setElement(k, j, U.getElement(pivotRow, j));
                U.setElement(pivotRow, j, temp);
            }
            sign = -sign;
        }

        // Eliminate entries below the pivot in column k
        Complex pivot = U.getElement(k, k);
        for (int i = k + 1; i < n; i++) {
            Complex factor = U.getElement(i, k) / pivot;

            for (int j = k + 1; j < n; j++) {
                Complex updated = U.getElement(i, j) - (factor * U.getElement(k, j));
                U.setElement(i, j, updated);
            }
        }
    }

    // Multiply diagonal elements and apply swap sign
    Complex det(static_cast<float>(sign), 0.0f);
    for (int k = 0; k < n; k++) {
        det = det * U.getElement(k, k);
    }
    eliminateNoise(det);

    return det;
}


Matrix inverse(const Matrix& a) {
    // Non-square matrix is an ERROR
    if (!a.isSquare()) {
        printErrorAndExit();
    }

    int n = a.getRows();
    Matrix matrx = a;  // Copy of A to reduce into I
    Matrix inv = a;   // Reuses A's n x n dimensions, overwritten below as I

    // Build the n x n Identity matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                inv.setElement(i, j, Complex(1.0f, 0.0f));
            }
            else {
                inv.setElement(i, j, Complex(0.0f, 0.0f));
            }
        }
    }

    // Gauss-Jordan Elimination with Partial Pivoting
    for (int k = 0; k < n; k++) {
        // Find row with largest pivot magnitude in column k
        int pivotRow = k;
        float maxMag = matrx.getElement(k, k).magnitude();

        for (int i = k + 1; i < n; i++) {
            float mag = matrx.getElement(i, k).magnitude();
            if (mag > maxMag) {
                maxMag = mag;
                pivotRow = i;
            }
        }

        // Singular matrix (determinant = 0) cannot be inverted
        if (maxMag < EPS) {
            printErrorAndExit();
        }

        // Swap row k and pivotRow in BOTH matrx and inv
        if (pivotRow != k) {
            for (int j = 0; j < n; j++) {
                Complex tempMat = matrx.getElement(k, j);
                matrx.setElement(k, j, matrx.getElement(pivotRow, j));
                matrx.setElement(pivotRow, j, tempMat);

                Complex tempI = inv.getElement(k, j);
                inv.setElement(k, j, inv.getElement(pivotRow, j));
                inv.setElement(pivotRow, j, tempI);
            }
        }
        
        // Save pivot BEFORE normalizing row k (otherwise matrx(k,k) becomes 1 mid-loop)
        Complex pivot = matrx.getElement(k, k);
        for (int j = 0; j < n; j++) {
            matrx.setElement(k, j, matrx.getElement(k, j) / pivot);
            inv.setElement(k, j, inv.getElement(k, j) / pivot);
        }

        // Eliminate column k in ALL other rows (both above and below k)
        for (int i = 0; i < n; i++) {
            if (i == k) continue;

            // Save factor before modifying row i
            Complex factor = matrx.getElement(i, k);
            if (factor.magnitude() < EPS) continue;

            for (int j = 0; j < n; j++) {
                matrx.setElement(i, j, matrx.getElement(i, j) - (factor * matrx.getElement(k, j)));
                inv.setElement(i, j, inv.getElement(i, j) - (factor * inv.getElement(k, j)));
            }
        }
    }
    eliminateNoise(inv);
    
    return inv;
}

Matrix divide(const Matrix& a, const Matrix& b) { // a/b = a * inverse b
    // b must be square (its inverse exists) and columns of a = rows of b
    if (!b.isSquare() || a.getColoms() != b.getRows()) {
        printErrorAndExit();
    }

    Matrix b_inv = inverse(b);
    Matrix result;
    if (!a.multiply(b_inv, result)) {
        printErrorAndExit();
    }

    eliminateNoise(result);

    return result;
}
