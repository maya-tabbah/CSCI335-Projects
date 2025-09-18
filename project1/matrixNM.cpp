#include "matrixNM.h"

// Default constructor
matrixNM::matrixNM() : rows(0), cols(0) {}

// Constructor with dimensions
matrixNM::matrixNM(int rows_, int cols_) : rows(rows_), cols(cols_) {
    data.resize(rows, std::vector<double>(cols, 0));
}

// Constructor with input data
matrixNM::matrixNM(const std::vector<std::vector<double>>& input)
    : data(input), rows(input.size()), cols(input[0].size()) {}

// Copy constructor
matrixNM::matrixNM(const matrixNM& other)
    : data(other.data), rows(other.rows), cols(other.cols) {}

// Move constructor
matrixNM::matrixNM(matrixNM&& other) noexcept
    : data(std::move(other.data)), rows(other.rows), cols(other.cols) {
    other.rows = 0;
    other.cols = 0;
}

// Copy assignment
matrixNM& matrixNM::operator=(const matrixNM& other) {
    if (this != &other) {
        data = other.data;
        rows = other.rows;
        cols = other.cols;
    }
    return *this;
}

// Move assignment
matrixNM& matrixNM::operator=(matrixNM&& other) noexcept {
    if (this != &other) {
        data = std::move(other.data);
        rows = other.rows;
        cols = other.cols;
        other.rows = 0;
        other.cols = 0;
    }
    return *this;
}

// Matrix multiplication
matrixNM matrixNM::operator*(const matrixNM& other) const {
    if (cols != other.rows) {
        throw std::invalid_argument("Inner dimensions must match.");
    }

    matrixNM result(rows, other.cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < other.cols; ++j)
            for (int k = 0; k < cols; ++k)
                result.data[i][j] += data[i][k] * other.data[k][j];
    return result;
}

// Scalar multiplication
matrixNM matrixNM::operator*(double scalar) const {
    matrixNM result = *this;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.data[i][j] *= scalar;
    return result;
}

// Addition
matrixNM matrixNM::operator+(const matrixNM& other) const {
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Dimensions must match.");
    }

    matrixNM result(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.data[i][j] = data[i][j] + other.data[i][j];
    return result;
}

// Stream output
std::ostream& operator<<(std::ostream& os, const matrixNM& matrix) {
    for (int i = 0; i < matrix.rows; ++i) {
        for (int j = 0; j < matrix.cols; ++j) {
            os << matrix.data[i][j] << " ";
        }
        os << '\n';
    }
    return os;
}

// Stream input
std::istream& operator>>(std::istream& is, matrixNM& matrix) {
    for (int i = 0; i < matrix.rows; ++i)
        for (int j = 0; j < matrix.cols; ++j)
            is >> matrix.data[i][j];
    return is;
}

// () accessor
double& MatrixNM::operator()(int row, int col) {
    return data[row][col];
}

// Determinant (Laplace)
double matrixNM::determinant() const {
    if (rows != cols) {
        throw std::invalid_argument("Determinant only defined for square matrices.");
    }
    return computeDeterminant(data, rows);
}

double matrixNM::computeDeterminant(const std::vector<std::vector<double>>& mat, int n) const {
    if (n == 1)
        return mat[0][0];
    if (n == 2)
        return mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];

    double det = 0;
    for (int x = 0; x < n; ++x) {
        std::vector<std::vector<double>> submat(n - 1, std::vector<double>(n - 1));
        for (int i = 1; i < n; ++i) {
            int subj = 0;
            for (int j = 0; j < n; ++j) {
                if (j == x) continue;
                submat[i - 1][subj] = mat[i][j];
                ++subj;
            }
        }
        det += (x % 2 == 0 ? 1 : -1) * mat[0][x] * computeDeterminant(submat, n - 1);
    }
    return det;
}
