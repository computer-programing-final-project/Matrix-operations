#include <iostream>
#include <string>
#include "Complex.h"
using namespace std;

int main() {
   
    string got1 = Complex(3.0f, 0.0f).formatComplex();
    cout << "Test 1 (3 + 0i): " << (got1 == "3" ? "PASS" : "FAIL") << " -> " << got1 << endl;

    string got2 = Complex(0.0f, 1.0f).formatComplex();
    cout << "Test 2 (0 + 1i): " << (got2 == "i" ? "PASS" : "FAIL") << " -> " << got2 << endl;

    string got3 = Complex(2.0f, 5.0f).formatComplex();
    cout << "Test 3 (2 + 5i): " << (got3 == "2+5i" ? "PASS" : "FAIL") << " -> " << got3 << endl;

    string got4 = Complex(2.0f, -5.0f).formatComplex();
    cout << "Test 4 (2 - 5i): " << (got4 == "2-5i" ? "PASS" : "FAIL") << " -> " << got4 << endl;

    string got5 = Complex(1.0f, -1.0f).formatComplex();
    cout << "Test 5 (1 - i): " << (got5 == "1-i" ? "PASS" : "FAIL") << " -> " << got5 << endl;

    string got6 = Complex(1e-7f, -1e-7f).formatComplex();
    cout << "Test 6 (noise -> 0): " << (got6 == "0" ? "PASS" : "FAIL") << " -> " << got6 << endl;

    string got7 = Complex().numToText(0.00001f);
    cout << "Test 7 (numToText noise): " << (got7 == "0" ? "PASS" : "FAIL") << " -> " << got7 << endl;

    return 0;
}
