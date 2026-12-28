#pragma once
#include "Matrix.h"
#include "Complex.h"

void printErrorAndExit();
int rowsEqualColoms(int Coloms_a, int Rows_b);
int dimEqualdim(int rows_a, int coloms_a, int rows_b, int coloms_b);
bool validateSize(const Matrix& a, const Matrix& b);
bool validatePower(float p);
