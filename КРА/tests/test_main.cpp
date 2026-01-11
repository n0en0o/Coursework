#include "linear_form.hpp"
#include "matrix.hpp"
#include "polynomial.hpp"

#include <iostream>

bool approx_equal(double a, double b, double eps = 1e-9) {
    return std::abs(a - b) < eps;
}

bool test_matrix_operations() {
    Matrix a(2, 2);
    a.at(0, 0) = 1.0;
    a.at(0, 1) = 2.0;
    a.at(1, 0) = 3.0;
    a.at(1, 1) = 4.0;

    Matrix b = Matrix::identity(2);
    Matrix c = multiply(a, b);

    return approx_equal(c.at(0, 0), 1.0) &&
           approx_equal(c.at(0, 1), 2.0) &&
           approx_equal(c.at(1, 0), 3.0) &&
           approx_equal(c.at(1, 1), 4.0);
}

bool test_polynomial() {
    Matrix a(2, 2);
    a.at(0, 0) = 1.0;
    a.at(0, 1) = 0.0;
    a.at(1, 0) = 0.0;
    a.at(1, 1) = 2.0;

    // P(A) = A^2 => a0=0, a1=0, a2=1
    MatrixPolynomial poly({0.0, 0.0, 1.0});
    Matrix p = poly.evaluate(a);

    return approx_equal(p.at(0, 0), 1.0) &&
           approx_equal(p.at(1, 1), 4.0);
}

bool test_linear_form() {
    Matrix x1(2, 2, 1.0);
    Matrix x2(2, 2, 2.0);
    std::vector<Matrix> mats = {x1, x2};
    std::vector<double> coeffs = {1.0, -0.5};

    Matrix r = linear_form(mats, coeffs);
    // r = 1*x1 - 0.5*x2 = 1*1 - 0.5*2 = 0
    for (double v : r.data()) {
        if (!approx_equal(v, 0.0)) {
            return false;
        }
    }
    return true;
}

int main() {
    int passed = 0;
    int total = 3;

    if (test_matrix_operations()) {
        ++passed;
    } else {
        std::cout << "test_matrix_operations FAILED\n";
    }

    if (test_polynomial()) {
        ++passed;
    } else {
        std::cout << "test_polynomial FAILED\n";
    }

    if (test_linear_form()) {
        ++passed;
    } else {
        std::cout << "test_linear_form FAILED\n";
    }

    std::cout << "Tests passed: " << passed << "/" << total << "\n";
    return passed == total ? 0 : 1;
}

