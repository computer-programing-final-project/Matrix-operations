#pragma once
#include <string>
#include <vector>
#include "Complex.h"

class Matrix {
private:
    int rows;
    int coloms;
    std::vector<std::vector<Complex>> Elements;
public:
    Matrix();
    Matrix(int r, int c);
    int getRows() const;
    int getColoms() const;
    void getSize() const;
    Complex getElement(int r, int c) const;
    void setElement(int r, int c, Complex n);
    void display() const;
    bool isSquare() const;
    static Matrix identity(int n);
    std::string sCleaner(std::string s) const;
    float stringtofloat(std::string s) const;
    Complex stringtocomplex(std::string s) const;
    void parseMatrix(std::string input);
    Matrix operator+(const Matrix& b) const;
    Matrix operator-(const Matrix& b) const;
    Matrix T() const;
    bool multiply(const Matrix& b, Matrix& out) const;
    bool power(Matrix& out, int exponent) const;
};
