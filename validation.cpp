#include "validation.h"
#include <iostream>
#include <cstdlib>

using namespace std;

void printErrorAndExit() {
    cout << "ERROR\n";
    exit(1);
}

int rowsEqualColoms(int Coloms_a, int Rows_b) {
    if (Coloms_a != Rows_b) printErrorAndExit();
    return 1;
}

int dimEqualdim(int rows_a, int coloms_a, int rows_b, int coloms_b) {
    if (rows_a != rows_b || coloms_a != coloms_b) printErrorAndExit();
    return 1;
}

bool validateSize(const Matrix& a, const Matrix& b) {
    return a.getRows() == b.getRows() && a.getColoms() == b.getColoms();
}

bool validatePower(float p) {
    if (p <= 0 || p != (int)p) {
        printErrorAndExit();
        return false;
    }
    return true;
}
