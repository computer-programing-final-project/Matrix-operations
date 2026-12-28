#include "Complex.h"
#include <cmath>
#include <stdexcept>

using namespace std;

Complex::Complex(float r, float i) {
    real = r;
    imag = i;
}

float Complex::magnitude() const {
    return sqrt(real * real + imag * imag);
}

float Complex::getReal() const {
    return real;
}

float Complex::getImag() const {
    return imag;
}

void Complex::setReal(float a) {
    real = a;
}

void Complex::setImag(float b) {
    imag = b;
}

Complex Complex::operator+(const Complex& other) const {
    return Complex(real + other.real, imag + other.imag);
}

Complex Complex::operator-(const Complex& other) const {
    return Complex(real - other.real, imag - other.imag);
}

Complex Complex::operator*(const Complex& other) const {
    return Complex(
        real * other.real - imag * other.imag,
        real * other.imag + imag * other.real
    );
}

Complex Complex::operator/(const Complex& other) const {
    float denominator = other.real * other.real + other.imag * other.imag;
    if (denominator == 0) {
        throw runtime_error("Math Error");
    }
    return Complex(
        (real * other.real + imag * other.imag) / denominator,
        (imag * other.real - real * other.imag) / denominator
    );
}

string Complex::numToText(float x) const {
    if (x > -0.0001f && x < 0.0001f) {
        x = 0.0f;
    }
    ostringstream out;
    out << x;
    return out.str();
}

string Complex::formatComplex() const {
    float re = real;
    float im = imag;

    if (re > -0.0001f && re < 0.0001f) re = 0.0f;
    if (im > -0.0001f && im < 0.0001f) im = 0.0f;

    if (im == 0.0f) {
        return numToText(re);
    }
    if (re == 0.0f) {
        if (im == 1.0f)  return "i";
        if (im == -1.0f) return "-i";
        return numToText(im) + "i";
    }
    string text = numToText(re);
    if (im > 0.0f) {
        text = text + "+";
    }
    if (im == 1.0f)  return text + "i";
    if (im == -1.0f) return text + "-i";
    return text + numToText(im) + "i";
}

ostream& operator<<(ostream& out, const Complex& n) {
    out << n.real;
    if (n.imag > 0)
        out << "+" << n.imag << "i";
    else if (n.imag < 0)
        out << n.imag << "i";
    return out;
}

void Complex::display() const {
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
