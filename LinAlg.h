#pragma once
#include "Complex.h"
#include "Matrix.h"

void eliminateNoise(Complex& val);
void eliminateNoise(Matrix& mat);
Complex determinant(const Matrix& a);
Matrix inverse(const Matrix& a);
Matrix divide(const Matrix& a, const Matrix& b);
