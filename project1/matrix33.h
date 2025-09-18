#pragma once
#include <iostream>

class matrix33
{

private:
    double** matrix_;


public:
    //Default Constructor
    matrix33();

    //Parameterized Constructor
    matrix33(double input[3][3]);

    //Copy Constructor
    matrix33(const matrix33& other);

    //Move Constructor
    matrix33(matrix33 && matrix) noexcept;

    //Copy Assignment Operator
    matrix33 &operator = (const matrix33& rhs);


    //Move Assignment Operator
    matrix33 &operator = (matrix33 && rhs) noexcept;

    //Destructor
    ~matrix33();

    //Overload * operator for matrix multiplication
    matrix33 operator* (const matrix33& other) const;

    //Overload * operator for scalar multiplication
    matrix33 operator* (double scalar) const;

    //Overload + operator for matrix addition
    matrix33 operator+(const matrix33& other) const;

    matrix33 operator+(double scalar) const;

    //Overload << operator to print matrix
    friend std::ostream& operator<< (std::ostream &out, const matrix33 &obj);

    //Overload >> operator and prompt user to enter 9 consecutive values
    friend std::istream& operator>>(std::istream& input, matrix33 & obj);

    //function to compute the determinant of the matrix
    double determinant() const;

    double computeDeterminant(double** mat, int n) const;

    //for question 2
    double& operator()(int row, int col);          // for writing
	double operator()(int row, int col) const;     // for reading

};