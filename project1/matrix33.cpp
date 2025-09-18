#include "Matrix33.h"

//Default Constructor
matrix33::matrix33() : matrix_(nullptr)
{
  cout<<"copy constructor called" <<endl;
}

//Parameterized Constructor
matrix33::matrix33(double input[3][3])
{
  cout<<"paramaterized constructor called"<<endl;
  matrix_ = new double*[3];
  for (int i = 0; i < 3; i++){
    matrix_[i] = new double[3];
    for (int j = 0; j < 3; j++){
      matrix_[i][j] = input[i][j];
    }
  }
}

//Copy Constructor
matrix33::matrix33(const matrix33& other)
{
  cout<<"copy constructor called"<<endl;
  matrix_ = new double*[3];
  for (int i = 0; i < 3; i++){
    matrix_[i] = new double[3];
    for (int j = 0; j < 3; j++){
      matrix_[i][j] = other.matrix_[i][j];
    }
  }

}

//Move Constructor
matrix33::matrix33(matrix33 && matrix) noexcept
{
  cout<<"move constructor called"<<endl;
  matrix_ = matrix.matrix_;
  matrix.matrix_ = nullptr;

}

//Copy Assignment Operator
matrix33 & matrix33::operator = (const matrix33& rhs)
{
  cout<<"copy assignment called "<<endl;

  if (this == &rhs) return *this;

  if (matrix){
    for (int i = 0; i < 3; i++){
      delete[] matrix_[i];
    }
    delete[] matrix_;
  }

  matrix = new double*[3];
  for (int i = 0; i < 3; i++){
    matrix_[i] = new double[3];
    for (int j = 0; j < 3; j++){
      matrix_[i][j] = rhs.matrix_[i][j];
    }
  }
  return *this;

}


//Move Assignment Operator
matrix33 & matrix33::operator = (matrix33 && rhs)
{
  cout<<"move assignment called"<<endl;
  if (this == &rhs) return *this;

  if (matrix){
    for (int i = 0; i < 3; i++) delete[] matrix_[i];
    delete[] matrix_;
  }
  matrix = rhs.matrix_;
  rhs.matrix_ = nullptr;
  return *this;
}

//Destructor
matrix::~matrix33()
{
  cout<<"destructor called"<<endl;
  if (matrix){
    for (int i = 0; i < 3; i++) delete[] matrix_[i];
  }
  delete[] matrix_;
}

//Overload * operator for matrix multiplication
matrix33 matrix33::operator* (const matrix33& other) const
{
  double result[3][3] = {0};
  for (int i = 0; i < 3; i++){
    for (int j = 0; j < 3; j++){
      for (int k = 0; k < 3; k++){
        result[i][j] += matrix_[i][k] * other.matrix_[k][j];
      }
    }
  }
  return matrix33(result);
}

//Overload * operator for scalar multiplication
matrix33 matrix33::operator* (int scalar) const{
  double result[3][3];
  for (int i = 0; i < 3; i++){
    for (int j = 0; j < 3; j++){
      result[i][j] = matrix_[i][j] * scalar;
    }
  }
  return matrix33(result);
}

//Overload + operator for matrix addition
matrix33 matrix33::operator+(const matrix33& other) const{
  double result[3][3];
  for (int i = 0; i < 3; i++){
    for (int j = 0; j < 3; j++){
      result[i][j] = matrix_[i][j] + other.matrix_[i][j];
    }
  }
  return matrix33(result);
}

//Overload << operator to print matrix
std::ostream& matrix33::operator << (std::ostream &os, const matrix33 &matrix){
  for (int i = 0; i < 3; i++){
    for (int j = 0; j < 3; j++){
      os << matrix.matrix_[i][j] << " ";
    }
    os << std::endl;
  }
  return os;
}

//Overload >> operator, and prompt user to enter 9 consecutive values
std::istream& matrix33::operator >>(std::istream& input, matrix33 & obj)
{
  if(!matrix.matrix_){
    obj.matrix_ = new double*[3];
    for (int i = 0; i < 3; i++){
      obj.matrix_[i] = new double[3];
    }
    cout << "Enter 9 values:";
    for (int i = 0; i < 3; i++){
      for (int j = 0; j < 3; j++){
        is >> obj.matrix_[i][j];
      }
  }
  return is;
}

//function to compute the determinant of the matrix
double matrix33::determinant() const{
    return computeDeterminant(data, 3);
}

  double Matrix33::computeDeterminant(double** mat, int n) const {
  if (n == 1) {
    return mat[0][0];
  }
  if (n == 2) {
    return mat[0][0]*mat[1][1] - mat[0][1]*mat[1][0];
  }

  double det = 0;
  double** submat = new double*[n-1];

  for (int i = 0; i < n-1; ++i) {
    submat[i] = new double[n-1];
  }

  for (int x = 0; x < n; ++x) {
    int subi = 0;
    for (int i = 1; i < n; ++i) {
      int subj = 0;
      for (int j = 0; j < n; ++j) {
        if (j == x) {
          continue;
        }
        submat[subi][subj] = mat[i][j];
        ++subj;
      }
      ++subi;
    }
    det += (x % 2 == 0 ? 1 : -1) * mat[0][x] * computeDeterminant(submat, n - 1);
  }

  for (int i = 0; i < n-1; ++i) {
    delete[] submat[i];
  }
  delete[] submat;

  return det;
}

//for question 2
double& Matrix33::operator()(int row, int col) {
    return data[row][col];
}

double Matrix33::operator()(int row, int col) const {
    return data[row][col];
}
