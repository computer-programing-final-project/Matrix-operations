#include "Matrix.h"
#include <iostream>
#include <cmath>
#include <sstream>
#include <stdexcept>

using namespace std;
#define nl '\n'

Matrix::Matrix() {
    rows = 0;
    coloms = 0;
}

Matrix::Matrix(int r, int c) {
    if (r < 0 || r > 100 || c < 0 || c > 100)
        throw invalid_argument("Invalid Matrix dimensions");
    rows = r;
    coloms = c;
    Elements.assign(rows, vector<Complex>(coloms, Complex(0.0f, 0.0f)));
}

int Matrix::getRows() const { return rows; }
int Matrix::getColoms() const { return coloms; }

void Matrix::getSize() const {
    cout << rows << 'x' << coloms << nl;
}

Complex Matrix::getElement(int r, int c) const {
    if (r < 0 || r >= rows || c < 0 || c >= coloms)
        throw out_of_range("Invalid Matrix index");
    return Elements[r][c];
}

void Matrix::setElement(int r, int c, Complex n) {
    if (r < 0 || r >= rows || c < 0 || c >= coloms)
        throw out_of_range("Invalid Matrix index");
    Elements[r][c] = n;
}

void Matrix::display() const {
    cout << '[';
    for (int i = 0; i < rows; i++) {
        if (i > 0) cout << "; ";
        for (int j = 0; j < coloms; j++) {
            if (j > 0) cout << " ";
            Elements[i][j].display();
        }
    }
    cout << ']' << nl;
}

Matrix Matrix::operator+(const Matrix& b) const {
    if (rows != b.rows || coloms != b.coloms) {
        throw invalid_argument("Matrices must have the same dimensions to add");
    }
    Matrix c(rows, coloms);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < coloms; j++) {
            c.Elements[i][j] = Elements[i][j] + b.Elements[i][j];
        }
    }
    return c;
}

Matrix Matrix::operator-(const Matrix& b) const {
    if (rows != b.rows || coloms != b.coloms) {
        throw invalid_argument("Matrices must have the same dimensions to subtract");
    }
    Matrix c(rows, coloms);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < coloms; j++) {
            c.Elements[i][j] = Elements[i][j] - b.Elements[i][j];
        }
    }
    return c;
}

Matrix Matrix::T() const {
    Matrix b(coloms, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < coloms; j++) {
            b.Elements[j][i] = Elements[i][j];
        }
    }
    return b;
}

bool Matrix::multiply(const Matrix& b, Matrix& out) const {
    if (coloms != b.rows) return false;
    out = Matrix(rows, b.coloms);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < b.coloms; ++j) {
            Complex sum(0.0f, 0.0f);
            for (int k = 0; k < coloms; ++k) {
                sum = sum + Elements[i][k] * b.Elements[k][j];
            }
            out.Elements[i][j] = sum;
        }
    }
    return true;
}

bool Matrix::isSquare() const {
    return rows == coloms && rows > 0;
}

Matrix Matrix::identity(int n) {
    Matrix m(n, n);
    for (int i = 0; i < n; i++)
        m.Elements[i][i] = Complex(1.0f, 0.0f);
    return m;
}

bool Matrix::power(Matrix& out, int exponent) const {
    if (!isSquare()) return false;
    if (exponent < 1) return false;

    Matrix result = Matrix::identity(rows);
    for (int t = 0; t < exponent; ++t) {
        Matrix tmp;
        if (!result.multiply(*this, tmp)) return false;
        result = tmp;
    }
    out = result;
    return true;
}

string Matrix::sCleaner(string s) const {
    size_t first = s.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\n\r");
    return s.substr(first, last - first + 1);
}

float Matrix::stringtofloat(string s) const {
    s = sCleaner(s);
    if (s.empty()) {
        throw invalid_argument("Missing number");
    }
    size_t numbers;
    float numout = stof(s, &numbers);
    if (numbers != s.size() || !isfinite(numout))
        throw invalid_argument("Invalid number");
    return numout;
}

Complex Matrix::stringtocomplex(string s) const {
    s = sCleaner(s);
    if (s.empty())
        throw invalid_argument("Empty element");

    if (s.back() != 'i') {
        return Complex(stringtofloat(s), 0);
    }
    s.pop_back();

    int mSign = -1;
    for (int i = 1; i < (int)s.size(); i++) {
        if (s[i] == '+' || s[i] == '-') {
            mSign = i;
        }
    }

    if (mSign == -1) {
        float im;
        if (s.empty() || s == "+") im = 1;
        else if (s == "-") im = -1;
        else im = stringtofloat(s);
        return Complex(0, im);
    }

    string realPart = s.substr(0, mSign);
    string imagPart = s.substr(mSign);
    float re = stringtofloat(realPart);

    float im;
    if (imagPart == "+") im = 1;
    else if (imagPart == "-") im = -1;
    else im = stringtofloat(imagPart);

    return Complex(re, im);
}

void Matrix::parseMatrix(string input) {
    input = sCleaner(input);
    if (input.size() < 3 || input.front() != '[' || input.back() != ']') {
        throw invalid_argument("Invalid Matrix format");
    }
    input = input.substr(1, input.size() - 2);
    if (sCleaner(input).empty())
        throw invalid_argument("Empty Matrix");

    vector<vector<Complex>> data;
    stringstream rowStream(input);
    string row;

    while (getline(rowStream, row, ';')) {
        row = sCleaner(row);
        if (row.empty()) throw invalid_argument("Empty row");

        vector<Complex> currentRow;
        stringstream elementStream(row);
        string element;
        while (elementStream >> element) {
            currentRow.push_back(stringtocomplex(element));
        }
        if (currentRow.empty()) throw invalid_argument("Empty row");
        if (!data.empty() && currentRow.size() != data[0].size())
            throw invalid_argument("Inconsistent row sizes");
        if (currentRow.size() > 100)
            throw invalid_argument("Too many columns");

        data.push_back(currentRow);
        if (data.size() > 100)
            throw invalid_argument("Too many rows");
    }

    *this = Matrix(data.size(), data[0].size());
    for (int i = 0; i < (int)data.size(); i++) {
        for (int j = 0; j < (int)data[i].size(); j++) {
            setElement(i, j, data[i][j]);
        }
    }
}
