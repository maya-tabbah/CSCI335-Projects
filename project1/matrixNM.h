#pragma once

#include <vector>
#include <iostream>

class matrixNM {
private:
    std::vector<std::vector<double>> data;
    int rows;
    int cols;

public:
    // Default constructor
    matrixNM();

    // Constructor with dimensions
    matrixNM(int rows, int cols);

    // Constructor with input data
    matrixNM(const std::vector<std::vector<double>>& input);

    // Copy constructor
    matrixNM(const matrixNM& other);

    // Move constructor
    matrixNM(matrixNM&& other) noexcept;

    // Destructor
    ~matrixNM() = default; // Vector handles memory

    // Copy assignment
    matrixNM& operator=(const matrixNM& other);

    // Move assignment
    matrixNM& operator=(matrixNM&& other) noexcept;

    // Matrix multiplication (only valid if inner dims match)
    matrixNM operator*(const matrixNM& other) const;

    // Scalar multiplication
    matrixNM operator*(double scalar) const;

    // Addition
    matrixNM operator+(const matrixNM& other) const;

    // Stream output
    friend std::ostream& operator<<(std::ostream& os, const matrixNM& matrix);

    // Stream input
    friend std::istream& operator>>(std::istream& is, matrixNM& matrix);

    // Determinant
    double determinant() const;

    // () accessor
    double& operator()(int row, int col);

private:
    double computeDeterminant(const std::vector<std::vector<double>>& mat, int n) const;
};
