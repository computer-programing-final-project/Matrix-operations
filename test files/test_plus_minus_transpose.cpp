
#include <cmath>
#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <vector>
using namespace std;
//i got the complex and matrix class from someone who made them in my team and put them here
// to test my functions and operators in the matrix class
class Complex {
public:
    float real;
    float imaginary;


    Complex(float r = 0, float i = 0) {
        real = r;
        imaginary= i;
    }

    Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imaginary + other.imaginary);
    }

    Complex operator-(const Complex& other) const {
        return Complex(real - other.real, imaginary - other.imaginary);
    }

    friend ostream& operator<<(ostream& out, const Complex& n) {
        if (n.imaginary == 0) {
            out << n.real;
            return out;
        }

        if (n.real != 0) {
            out << n.real;
            if (n.imaginary > 0) out << "+";
        }

        if (n.imaginary == 1)
            out << "i";
        else if (n.imaginary == -1)
            out << "-i";
        else
            out << n.imaginary << "i";

        return out;
    }

    void display() const {
        cout << real;
        if (imaginary > 0)
            cout << " + " << imaginary << "i";
        else if (imaginary < 0)
            cout << " - " << -imaginary << "i";
    }
};

class Matrix {
public:
    Matrix();
    Matrix(int r, int c);

    int getRows() const;
    int getColoms() const;
    Complex getElement(int r, int c) const;
    void setElement(int r, int c, Complex n);
    Matrix operator+(const Matrix& b) const;
    Matrix operator-(const Matrix& b) const;
    Matrix T() const;
    string sCleaner(string s) const;
    float stringtofloat(string s) const;
    Complex stringtocomplex(string s) const;
    void parseMatrix(string input);

private:
    int rows;
    int coloms;
    vector<vector<Complex>> Elements;
};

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
// operetor + will be tested
// the error handling is from another student
// he checks if size of two matices are the same
//we add by using two for loops where we use class matrix to get all elements 
//then it add all the elements with its corresponding element and store it in matrix c 
//then it returns c
Matrix Matrix::operator+(const Matrix& b) const {
    Matrix c(rows, coloms);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < coloms; j++) {
            c.Elements[i][j] = Elements[i][j] + b.Elements[i][j];
        }
    }
    return c;
}
// operetor - will be tested 
// the error handling is from another student
// he checks if size of two matices are the same
//we subtract by using two for loops where we use class matrix to get all elements 
//then it  subtract all the elements with its corresponding element and store it in matrix c 
//then it returns c
Matrix Matrix::operator-(const Matrix& b) const {
    Matrix c(rows, coloms);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < coloms; j++) {
            c.Elements[i][j] = Elements[i][j] - b.Elements[i][j];
        }
    }
    return c;
}
//function T will be tested
//we transpose by using two for loops where we use class matrix to get all elements
//then it change order  row and coloum of every element and stores it in matrix b
//then it returns b
Matrix Matrix::T() const {
    Matrix b(coloms, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < coloms; j++) {
            b.Elements[j][i] = Elements[i][j];
        }
    }
    return b;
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

void printMatrix(const Matrix& matrix) {
    cout << "[";
    for (int i = 0; i < matrix.getRows(); i++) {
        if (i > 0) cout << ";";
        for (int j = 0; j < matrix.getColoms(); j++) {
            if (j > 0) cout << " ";
            cout << matrix.getElement(i, j);
        }
    }
    cout << "]";
}  

int main() {
    //test for addition of matrices 
    // we put two matrices using parsematrix to chnage from string to matrix
    //we add the them then we parsematrix the answer 
    Matrix A, B;
    A.parseMatrix("[1+2i 3-i;0 -4i]");
    B.parseMatrix("[2-2i -3+2i;5 4i]");
    Matrix sum = A + B;
    printMatrix(A);
    cout << " + ";
    printMatrix(B);
    cout << " = ";
    printMatrix(sum);
    cout << "\n\n";
    
    //test for subtraction of matrices
    // we put two matrices using parsematrix to chnage from string to class matrix
    //we add the them then we parsematrix the answer 
    Matrix C, D;
    C.parseMatrix("[5 2+3i -i;1.5 -2-i 4]");
    D.parseMatrix("[2 2+4i i;0.5 -2+i -1]");
    Matrix diff = C - D;
    printMatrix(C);
    cout << " - ";
    printMatrix(D);
    cout << " = ";
    printMatrix(diff);
    cout << "\n\n";
    
    //test for transpose of matrix
    //we put one matrix to test transpose where we change it from string to class matrix
    //then it used fn T in the class to transpose and we put answer in parsematrix to show it
    Matrix E;
    E.parseMatrix("[1+i 2 3-2i;4 -i 6]");

    Matrix trans = E.T();
    printMatrix(E);
    cout << "^T =";
    printMatrix(trans);
    cout << "\n\n";
 
}
