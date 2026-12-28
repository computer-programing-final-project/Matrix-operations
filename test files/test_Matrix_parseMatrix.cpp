#include <bits/stdc++.h>
#include <iostream>
#include <cstdio>
#include <iomanip>
using namespace std;
#define nl '\n'
# define ll long long
# define all(v) v.begin(), v.end()
class Complex {
private:
   float real;
   float imag;

public:
    
    Complex(float r = 0,float i = 0) {
           real = (r == 0) ? 0 : r;
           imag = (i == 0) ? 0 : i;
    }

    
   float getReal()  {
        return real;
    }

   float getImag()  {
        return imag;
    }

    
    Complex operator+(const Complex& other) const {
        return Complex(real + other.real,
                       imag + other.imag);
    }

   
    Complex operator-(const Complex& other) const {
        return Complex(real - other.real,
                       imag - other.imag);
    }

  
    Complex operator*(const Complex& other) const {
        return Complex(
            real * other.real - imag * other.imag,
            real * other.imag + imag * other.real
        );
    }

  
    Complex operator/(const Complex& other) const {
       float denominator =
            other.real * other.real +
            other.imag * other.imag;

        if (denominator == 0) {
            throw runtime_error("Math Error");
        }

        return Complex(
            (real * other.real + imag * other.imag) / denominator,
            (imag * other.real - real * other.imag) / denominator
        );
    }


    void display() const {
         if (real == 0) {
        if (imag == 0)
            cout << 0;
        else
            cout << imag << "i";

        return;
    }

    cout << real;

    if (imag > 0)
        cout << " + " << imag << "i";
    else if (imag < 0)
        cout << " - " << -imag << "i";
    }
};

class Matrix
{
    private:

    Complex Elements[100][100];
    int rows;
    int coloms;
public:

Matrix(){
     rows =0;
    coloms=0;

}
Matrix(int r,int c){
     if (r < 1 || r > 100 || c < 1 || c > 100)
        throw invalid_argument("Invalid Matrix dimensions");
    rows =r;
    coloms=c;
}

int getRows(){
    return rows;
}
int getColoms(){
    return coloms;
}
void getSize(){
    cout<<rows<<'x'<<coloms<<nl;
}
Complex getElement(int r, int c){
    if (r < 0 || r >= rows || c < 0 || c >= coloms)
        throw out_of_range("Invalid Matrix index");
    return Elements[r][c];

}
void setElement (int r,int c, Complex n){
    if (r < 0 || r >= rows || c < 0 || c >= coloms)
        throw out_of_range("Invalid Matrix index");
    Elements[r][c]=n;
}
void display() {
    cout << '[';

    for (int i = 0; i < rows; i++) {

        if (i > 0)
            cout << "; ";

        for (int j = 0; j < coloms; j++) {

            if (j > 0)
                cout << " ";

            Elements[i][j].display();
        }
    }

    cout << ']' << nl;
}

string sCleaner(string s) const {
    size_t first = s.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\n\r");
    return s.substr(first, last - first + 1);
}

float stringtofloat(string s) const {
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

Complex stringtocomplex(string s) const {
    s = sCleaner(s);
    if (s.empty())
        throw invalid_argument("Empty element");
                                                                 // Pure real number
    if (s.back() != 'i') {
        return Complex(stringtofloat(s), 0);
    }

                                                                 // Remove the final i
    s.pop_back();

                                                                     // Find the sign separating real and imaginary parts
    int mSign = -1;
    for (int i = 1; i < (int)s.size(); i++) {
        if (s[i] == '+' || s[i] == '-') {
            mSign = i;
        }
    }   
                                                                     // Pure imaginary number: i, -i, 5i
    if (mSign == -1) {
        float im;
        if (s.empty() || s == "+") im = 1;
        else if (s == "-") im = -1;
        else im = stringtofloat(s);
        return Complex(0, im);
    }
                                                         // Both real and imaginary parts
    string realPart = s.substr(0, mSign);
    string imagPart = s.substr(mSign);
    float re = stringtofloat(realPart);

    float im;
    if (imagPart == "+") im = 1;
    else if (imagPart == "-") im = -1;
    else im = stringtofloat(imagPart);

    return Complex(re, im);
}



void parseMatrix(string input) {
                
    input = sCleaner(input);

                                                                // Check brackets
    if (input.size() < 3 || input.front() != '[' || input.back() != ']') {
        throw invalid_argument("Invalid Matrix format");
    }

                                                                          // Remove outer brackets
    input = input.substr(1, input.size() - 2);
    if (sCleaner(input).empty())
        throw invalid_argument("Empty Matrix");

    vector<vector<Complex>> data;
    stringstream rowStream(input);
    string row;

                                                                            // Separate rows using ;
    while (getline(rowStream, row, ';')) {
        row = sCleaner(row);
        if (row.empty()) throw invalid_argument("Empty row");

        vector<Complex> currentRow;
        stringstream elementStream(row);
        string element;
                                                             // Separate elements using spaces
        while (elementStream >> element) {
            currentRow.push_back(stringtocomplex(element));
        }
        if (currentRow.empty()) throw invalid_argument("Empty row");

                                                                         // Check column c
        if (!data.empty() && currentRow.size() != data[0].size())
            throw invalid_argument("Inconsistent row sizes");
        if (currentRow.size() > 100)
            throw invalid_argument("Too many columns");

        data.push_back(currentRow);
        if (data.size() > 100)
            throw invalid_argument("Too many rows");
    }
      // Create Matrix
     *this = Matrix (data.size(), data[0].size());
        // Fill Matrix
    for (int i = 0; i < (int)data.size(); i++) {
        for (int j = 0; j < (int)data[i].size(); j++) {
           setElement(i, j, data[i][j]);
        }
    }

}
};





int main(){
     // Test 1: 2x2 matrix
    cout << "Test 1:" << nl;
    Matrix m1;
    m1.parseMatrix("[1 2; 3 4]");

    m1.getSize();
    m1.display();

    // Test 2: 3x3 matrix
    cout << nl << "Test 2:" << nl;
    
    Matrix m2;
    m2.parseMatrix("[4 1.7 13.2; 16 4.25 6; 74 10 22.12]");
    m2.getSize();
    m2.display();

    // Test 3: Complex numbers
    cout << nl << "Test 3:" << nl;
     Matrix m3;
    m3.parseMatrix("[2+i 3-4i; 5 6i; -2 7+3i]");
    m3.getSize();
    m3.display();

    // Test 4: Negative numbers
    cout << nl << "Test 4:" << nl;
      Matrix m4;
    m4.parseMatrix("[-5 -2.5; -10 -7.25]");
    m4.getSize();
    m4.display();

    // Test 5: Rectangular matrix
    cout << nl << "Test 5:" << nl;
    Matrix m5;
    m5.parseMatrix("[1 2 3 4; 5 6 7 8]");
    m5.getSize();
    m5.display();
 // Test 6: pure imag matrix
    Matrix m6;
m6.parseMatrix("[i 2i; -3i 5i; -i -7i]");

m6.getSize();
m6.display(); 

    // test each invalid test separately
//     cout << "Invalid Test 1:" << nl;
//     Matrix m6;
//     m6.parseMatrix("[1 2; 3]");

//     cout << "Invalid Test 2:" << nl;
//     Matrix m7;
//     m7.parseMatrix("[1 2; ; 3 4]");

//     cout << "Invalid Test 3:" << nl;
//     Matrix m8;
//     m8.parseMatrix("[1 2 3");

//     cout << "Invalid Test 4:" << nl;
//     Matrix m9;
//     m9.parseMatrix("[]");

//     cout << "Invalid Test 5:" << nl;
//     Matrix m10;
//     m10.parseMatrix("[1 abc; 3 4]");

//     cout << "Invalid Test 6:" << nl;
//     Matrix m11;
//     m11.parseMatrix("[1 2; 3 4 5]");

//     cout << "Invalid Test 7:" << nl;
//     Matrix m12;
//     m12.parseMatrix("[1 2; 3 4;]");

//     cout << "Invalid Test 8:" << nl;
//     Matrix m13;
//     m13.parseMatrix("[1 2; 3 4] extra");
// ;










    return 0;
 }