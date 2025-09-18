#include <iostream>
#include "Matrix33.h"
#include "vector3.h"



// Function to compute b = A * x
Vector3 multiply(const Matrix33& A, const Vector3& x) {
    double b1 = 0, b2 = 0, b3 = 0;

    for (int i = 0; i < 3; ++i) {
        b1 += A(0, i) * x(i);
        b2 += A(1, i) * x(i);
        b3 += A(2, i) * x(i);
    }

    return Vector3(b1, b2, b3);
}

void call()
{
    Matrix33 A;
    Vector3 x;

    std::cout << "Enter a 3x3 matrix:\n";
    std::cin >> A;

    std::cout << "Enter a 3D vector:\n";
    std::cin >> x;

    Vector3 b = multiply(A, x);

    std::cout << "Result b = A * x is:\n";
    std::cout << b;

}

int main() {
    //Problem 1


    Matrix33 A;

    double input[3][3] = {
        {1, 2, 3},
        {0, 1, 4},
        {5, 6, 0}
    };

    Matrix33 B(input);

    std::cout << "Matrix B:\n" << B << std::endl;

    // Test 3: Copy constructor
    Matrix33 C(B);
    std::cout << "Copied Matrix C:\n" << C << std::endl;

    // Test 4: Move constructor
    Matrix33 D(std::move(C));
    std::cout << "Moved Matrix D:\n" << D << std::endl;

    // Test 5: Copy assignment
    Matrix33 E;
    E = B;
    std::cout << "Assigned Matrix E:\n" << E << std::endl;

    // Test 6: Move assignment
    Matrix33 F;
    F = std::move(E);
    std::cout << "Moved Matrix F:\n" << F << std::endl;

    // Test 7: Matrix multiplication (B * F)
    Matrix33 G = B * F;
    std::cout << "B * F:\n" << G << std::endl;

    // Test 8: Scalar multiplication
    Matrix33 H = B * 2.0;
    std::cout << "B * 2:\n" << H << std::endl;

    // Test 9: Matrix addition
    Matrix33 I = B + F;
    std::cout << "B + F:\n" << I << std::endl;

    // Test 10: Determinant
    std::cout << "Determinant of B: " << B.determinant() << std::endl;

    return 0;



    //Problem 3
    /*
    // 2x2 identity
    std::vector<std::vector<double>> id = {
        {1, 0},
        {0, 1}
    };
    MatrixNM A(id);

    // 2x2 custom
    std::vector<std::vector<double>> custom = {
        {2, 3},
        {4, 5}
    };
    MatrixNM B(custom);

    // Addition: A + B
    MatrixNM C = A + B;
    std::cout << "A + B:\n" << C << std::endl;

    // Scalar: B * 2
    MatrixNM D = B * 2.0;
    std::cout << "B * 2:\n" << D << std::endl;

    // Multiply: A * B (should be B)
    MatrixNM E = A * B;
    std::cout << "A * B:\n" << E << std::endl;

    // Determinant of B: |2 3|
    //                   |4 5| = (2*5 - 3*4) = -2
    std::cout << "Determinant of B: " << B.determinant() << std::endl;
    */
}
