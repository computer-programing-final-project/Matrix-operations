#include <iostream>
#include <iomanip>
#include <cmath>
#include <cassert>
#include <string>
#include <sstream>
#include <vector>
#include <cctype>

class Complex {
public:
    float real, imag;
    Complex(float r = 0.0f, float i = 0.0f) : real(r), imag(i) {}
    Complex operator+(const Complex& o) const { return {real + o.real, imag + o.imag}; }
    Complex operator*(const Complex& o) const {
        return {real * o.real - imag * o.imag, real * o.imag + imag * o.real};
    }
    bool operator==(const Complex& o) const {
        return std::fabs(real - o.real) < 1e-5f && std::fabs(imag - o.imag) < 1e-5f;
    }

    static bool parse(const std::string& raw, Complex& out) {
        std::string s;
        for (char c : raw) if (!std::isspace(static_cast<unsigned char>(c))) s += c;
        if (s.empty()) return false;
        size_t iPos = s.find('i');
        try {
            size_t idx = 0;
            if (iPos == std::string::npos) {
                float r = std::stof(s, &idx);
                if (idx != s.size()) return false;
                out = {r, 0.0f}; return true;
            }
            if (iPos != s.size() - 1) return false;
            std::string body = s.substr(0, iPos);
            size_t split = std::string::npos;
            for (size_t k = 1; k < body.size(); ++k)
                if ((body[k] == '+' || body[k] == '-') && body[k - 1] != 'e' && body[k - 1] != 'E')
                    split = k;
            if (split == std::string::npos) {
                float im = body.empty() || body == "+" ? 1.0f : body == "-" ? -1.0f : std::stof(body, &idx);
                if (!body.empty() && body != "+" && body != "-" && idx != body.size()) return false;
                out = {0.0f, im}; return true;
            }
            std::string rStr = body.substr(0, split), imStr = body.substr(split);
            float r = std::stof(rStr, &idx);
            if (idx != rStr.size()) return false;
            float im = imStr == "+" ? 1.0f : imStr == "-" ? -1.0f : std::stof(imStr, &idx);
            if (imStr != "+" && imStr != "-" && idx != imStr.size()) return false;
            out = {r, im}; return true;
        } catch (...) { return false; }
    }
};

class Matrix {
public:
    int rows = 0, coloms = 0;
    Complex** Elements = nullptr;

    Matrix() = default;
    Matrix(int r, int c) { alloc(r, c); }
    Matrix(const std::string& text) { parseFromString(text, *this); }
    Matrix(const Matrix& o) { copy(o); }
    ~Matrix() { freeMem(); }

    Matrix& operator=(const Matrix& o) {
        if (this != &o) { freeMem(); copy(o); }
        return *this;
    }

    static bool parseFromString(const std::string& input, Matrix& out) {
        size_t l = input.find('['), r = input.rfind(']');
        if (l == std::string::npos || r == std::string::npos || r <= l) return false;
        std::stringstream rowStream(input.substr(l + 1, r - l - 1));
        std::string rowStr;
        std::vector<std::vector<Complex>> grid;
        while (std::getline(rowStream, rowStr, ';')) {
            std::stringstream colStream(rowStr);
            std::string tok;
            std::vector<Complex> rowVals;
            while (colStream >> tok) {
                Complex val;
                if (!Complex::parse(tok, val)) return false;
                rowVals.push_back(val);
            }
            if (rowVals.empty() || (!grid.empty() && rowVals.size() != grid[0].size())) return false;
            grid.push_back(rowVals);
        }
        if (grid.empty()) return false;
        Matrix m(static_cast<int>(grid.size()), static_cast<int>(grid[0].size()));
        for (int i = 0; i < m.rows; ++i)
            for (int j = 0; j < m.coloms; ++j) m.Elements[i][j] = grid[i][j];
        out = m; return true;
    }

    bool multiply(const Matrix& b, Matrix& out) const {
           // Check whether multiplication is possible
        if (coloms != b.rows) return false;
          // Create the output matrix
        out = Matrix(rows, b.coloms);
         
         // Matrix multiplication
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < b.coloms; ++j) {
                Complex sum(0.0f, 0.0f);
                for (int k = 0; k < coloms; ++k) sum = sum + Elements[i][k] * b.Elements[k][j];
                out.Elements[i][j] = sum;
            }
        return true;
    }

// Check if matrix is square
    bool isSquare() const { return rows == coloms && rows > 0; }

// Create identity matrix
    static Matrix identity(int n) {
        Matrix m(n, n);
        for (int i = 0; i < n; i++) m.Elements[i][i] = Complex(1.0f, 0.0f);
        return m;
    }
    // Check if the matrix is square
    // Exponent must be positive
    bool power(Matrix& out, int exponent) const {
        if (!isSquare() || exponent < 1) return false;
        // Start with identity matrix
        Matrix result = Matrix::identity(rows);
        
    // Repeat multiplication exponent times
        for (int t = 0; t < exponent; ++t) {
            Matrix tmp;
            if (!result.multiply(*this, tmp)) return false;
            result = tmp;
        }
          // Store final result
        out = result; return true;
    }

private:
    void alloc(int r, int c) {
        if (r <= 0 || c <= 0) return;
        rows = r; coloms = c;
        Elements = new Complex*[rows];
        for (int i = 0; i < rows; ++i) {
            Elements[i] = new Complex[coloms];
            for (int j = 0; j < coloms; ++j) Elements[i][j] = Complex(0.0f, 0.0f);
        }
    }
    void copy(const Matrix& o) {
        alloc(o.rows, o.coloms);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < colsOrRows(o, i); ++j) Elements[i][j] = o.Elements[i][j];
    }
    static int colsOrRows(const Matrix& o, int) { return o.coloms; }
    void freeMem() {
        if (!Elements) return;
        for (int i = 0; i < rows; ++i) delete[] Elements[i];
        delete[] Elements;
        Elements = nullptr; rows = coloms = 0;
    }
};

bool approxEqual(const Complex& a, const Complex& b, float eps = 1e-4f) {
    return std::fabs(a.real - b.real) < eps && std::fabs(a.imag - b.imag) < eps;
}

bool approxEqual(const Matrix& a, const Matrix& b, float eps = 1e-4f) {
    if (a.rows != b.rows || a.coloms != b.coloms) return false;
    for (int i = 0; i < a.rows; ++i)
        for (int j = 0; j < a.coloms; ++j)
            if (!approxEqual(a.Elements[i][j], b.Elements[i][j], eps)) return false;
    return true;
}

static void printComplex(std::ostream& os, const Complex& c, float eps = 1e-4f) {
    float r = (std::fabs(c.real) < eps) ? 0.0f : c.real;
    float im = (std::fabs(c.imag) < eps) ? 0.0f : c.imag;
    os << r;
    if (im > 0.0f) os << "+" << im << "i";
    else if (im < 0.0f) os << "-" << -im << "i";
}

void printMatrix(const Matrix& m, const char* name) {
    std::cout << name << " = [";
    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.coloms; ++j) {
            printComplex(std::cout, m.Elements[i][j]);
            if (j + 1 < m.coloms) std::cout << " ";
        }
        if (i + 1 < m.rows) std::cout << ";";
    }
    std::cout << "]\n";
}

void testMultiply() {
    std::cout << "=== Test Multiply ===\n";
    Matrix a("[1 2 3;4 5 6]"), b("[7 8;9 10;11 12]"), out;
    assert(a.multiply(b, out) && approxEqual(out, Matrix("[58 64;139 154]")));
    printMatrix(a, "A"); printMatrix(b, "B"); printMatrix(out, "A*B");
    std::cout << "Multiply test passed!\n\n";
}

void testIsSquare() {
    std::cout << "=== Test isSquare ===\n";
    Matrix sq("[1 2 3;4 5 6;7 8 9]"), rect("[1 2 3;4 5 6]"), empty;
    assert(sq.isSquare() && !rect.isSquare() && !empty.isSquare());
    std::cout << "isSquare test passed!\n\n";
}

void testIdentity() {
    std::cout << "=== Test Identity ===\n";
    Matrix id = Matrix::identity(3);
    assert(approxEqual(id, Matrix("[1 0 0;0 1 0;0 0 1]")));
    printMatrix(id, "I3");
    std::cout << "Identity test passed!\n\n";
}

void testPower() {
    std::cout << "=== Test Power ===\n";
    Matrix a("[1 1;1 0]"), out;
    assert(a.power(out, 1) && approxEqual(out, a));
    assert(a.power(out, 2) && approxEqual(out, Matrix("[2 1;1 1]")));
    assert(a.power(out, 3) && approxEqual(out, Matrix("[3 2;2 1]")));
    assert(a.power(out, 5) && approxEqual(out, Matrix("[8 5;5 3]")));
    printMatrix(a, "A"); printMatrix(out, "A^5");
    assert(!a.power(out, 0) && !Matrix("[1 2 3;4 5 6]").power(out, 2));
    std::cout << "Power test passed!\n\n";
}

void testComplexMultiply() {
    std::cout << "=== Test Complex Multiply ===\n";
    Matrix a("[1+1i 2i;2-1i 3]"), b("[1 1+1i;-i 2]"), out;
    assert(a.multiply(b, out) && approxEqual(out, Matrix("[3+1i 6i;2-4i 9+1i]")));
    printMatrix(a, "A"); printMatrix(b, "B"); printMatrix(out, "A*B");
    std::cout << "Complex multiply test passed!\n\n";
}

void testComplexMultiplyMixed() {
    std::cout << "=== Test Complex Multiply (Mixed Signs) ===\n";
    Matrix a("[1+2i 3-1i;i 2]"), b("[2-1i 1+1i;1+2i -1+3i]"), out;
    assert(a.multiply(b, out) && approxEqual(out, Matrix("[9+8i -1+13i;3+6i -3+7i]")));
    printMatrix(a, "A"); printMatrix(b, "B"); printMatrix(out, "A*B");
    std::cout << "Complex mixed multiply test passed!\n\n";
}

void testComplexRectangularMultiply() {
    std::cout << "=== Test Complex Rectangular Multiply (2x3 * 3x2) ===\n";
    Matrix a("[1+1i 2 -1i;3 -1+1i 2+2i]"), b("[2+1i 1-2i;i 3;1 1+1i]"), out;
    assert(a.multiply(b, out) && approxEqual(out, Matrix("[1+4i 10-2i;7+4i i]")));
    printMatrix(a, "A"); printMatrix(b, "B"); printMatrix(out, "A*B");
    std::cout << "Complex rectangular multiply test passed!\n\n";
}

void testComplexPower() {
    std::cout << "=== Test Complex Power ===\n";
    Matrix p("[1+1i 2;0 1-1i]"), id = Matrix::identity(2), idCheck, p1, p2, p3;
    assert(p.multiply(id, idCheck) && approxEqual(idCheck, p));
    assert(p.power(p1, 1) && approxEqual(p1, p));
    assert(p.power(p2, 2) && approxEqual(p2, Matrix("[2i 4;0 -2i]")));
    assert(p.power(p3, 3) && approxEqual(p3, Matrix("[-2+2i 4;0 -2-2i]")));
    printMatrix(p, "P"); printMatrix(p2, "P^2"); printMatrix(p3, "P^3");
    std::cout << "Complex power test passed!\n\n";
}

void testExample8MultiplyError() {
    std::cout << "=== Example 8: Multiply Error (Invalid Dimensions) ===\n";
    Matrix a("[1 -2.5 3;4 5.25 6;7 8 9.12]"), b("[3 4.2 10.2;12 -1 0]"), out;
    assert(!a.multiply(b, out));
    printMatrix(a, "A"); printMatrix(b, "B");
    std::cout << "Result: ERROR (as expected)\n\n";
}

void testExample2Power() {
    std::cout << "=== Example 2: Power Operator ===\n";
    Matrix a("[1 -2.5;4 5.2]"), out;
    assert(a.power(out, 2) && approxEqual(out, Matrix("[-9 -15.5;24.8 17.04]"), 1e-3f));
    printMatrix(a, "A"); printMatrix(out, "A^2");
    std::cout << "Example 2 Power test passed!\n\n";
}

int main() {
    testMultiply(); testIsSquare(); testIdentity(); testPower();
    testComplexMultiply(); testComplexMultiplyMixed();
    testComplexRectangularMultiply(); testComplexPower();
    testExample8MultiplyError(); testExample2Power();
    std::cout << "ALL TESTS PASSED!\n";
    return 0;
}