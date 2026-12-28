#pragma once
#include <string>
#include <sstream>
#include <iostream>

class Complex {
private:
    float real;
    float imag;
public:
    Complex(float r = 0, float i = 0);
    float magnitude() const;
    float getReal() const;
    float getImag() const;
    void setReal(float a);
    void setImag(float b);
    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;
    std::string numToText(float x) const;
    std::string formatComplex() const;
    void display() const;
    friend std::ostream& operator<<(std::ostream& out, const Complex& n);
};
