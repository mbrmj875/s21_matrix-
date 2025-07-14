#include "s21_matrix_oop.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

// Default constructor - creates 4x4 identity matrix as expected by tests
S21Matrix::S21Matrix() : rows_(4), cols_(4), matrix_(new double[16]) {
  // Initialize as identity matrix
  for (int i = 0; i < 16; ++i) {
    matrix_[i] = 0.0;
  }
  for (int i = 0; i < 4; ++i) {
    matrix_[i * 4 + i] = 1.0;  // Diagonal elements = 1
  }
}

S21Matrix::S21Matrix(int rows, int cols) {
  if (rows <= 0 || cols <= 0) {
    throw std::invalid_argument("Matrix dimensions must be positive");
  }

  rows_ = rows;
  cols_ = cols;
  matrix_ = new double[static_cast<size_t>(rows_) * cols_];

  // Initialize as identity matrix where possible
  for (int i = 0; i < rows_ * cols_; ++i) {
    matrix_[i] = 0.0;
  }
  int min_dim = std::min(rows_, cols_);
  for (int i = 0; i < min_dim; ++i) {
    matrix_[i * cols_ + i] = 1.0;
  }
}

S21Matrix::S21Matrix(const double matrix[], int rows, int cols) {
  if (matrix == nullptr) {
    throw std::invalid_argument("Matrix pointer cannot be null");
  }
  if (rows <= 0 || cols <= 0) {
    throw std::invalid_argument("Matrix dimensions must be positive");
  }

  rows_ = rows;
  cols_ = cols;
  matrix_ = new double[static_cast<size_t>(rows_) * cols_];
  std::copy(matrix, matrix + (rows_ * cols_), matrix_);
}

S21Matrix::S21Matrix(const S21Matrix& other) {
  rows_ = other.rows_;
  cols_ = other.cols_;
  matrix_ = new double[static_cast<size_t>(rows_) * cols_];
  std::copy(other.matrix_, other.matrix_ + (rows_ * cols_), matrix_);
}

S21Matrix::S21Matrix(S21Matrix&& other) noexcept
    : rows_(other.rows_), cols_(other.cols_), matrix_(other.matrix_) {
  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;
}

S21Matrix& S21Matrix::operator=(const S21Matrix& other) {
  if (this != &other) {
    delete[] matrix_;
    rows_ = other.rows_;
    cols_ = other.cols_;
    matrix_ = new double[static_cast<size_t>(rows_) * cols_];
    std::copy(other.matrix_, other.matrix_ + (rows_ * cols_), matrix_);
  }
  return *this;
}

S21Matrix& S21Matrix::operator=(S21Matrix&& other) noexcept {
  if (this != &other) {
    delete[] matrix_;
    rows_ = other.rows_;
    cols_ = other.cols_;
    matrix_ = other.matrix_;
    other.rows_ = 0;
    other.cols_ = 0;
    other.matrix_ = nullptr;
  }
  return *this;
}

S21Matrix::~S21Matrix() noexcept { delete[] matrix_; }

S21Matrix& S21Matrix::operator+=(const S21Matrix& rhs) {
  SumMatrix(rhs);
  return *this;
}

S21Matrix& S21Matrix::operator-=(const S21Matrix& rhs) {
  SubMatrix(rhs);
  return *this;
}

S21Matrix& S21Matrix::operator*=(const S21Matrix& rhs) {
  MulMatrix(rhs);
  return *this;
}

S21Matrix& S21Matrix::operator*=(double rhs) {
  MulNumber(rhs);
  return *this;
}

S21Matrix S21Matrix::operator+(const S21Matrix& rhs) const {
  S21Matrix result = *this;
  result += rhs;
  return result;
}

S21Matrix S21Matrix::operator-(const S21Matrix& rhs) const {
  S21Matrix result = *this;
  result -= rhs;
  return result;
}

S21Matrix S21Matrix::operator*(const S21Matrix& rhs) const {
  S21Matrix result = *this;
  result *= rhs;
  return result;
}

S21Matrix S21Matrix::operator*(double rhs) const {
  S21Matrix result = *this;
  result *= rhs;
  return result;
}

bool S21Matrix::operator==(const S21Matrix& rhs) const { return EqMatrix(rhs); }

bool S21Matrix::operator!=(const S21Matrix& rhs) const {
  return !EqMatrix(rhs);
}

double& S21Matrix::operator()(int row, int col) {
  if (row < 0 || col < 0 || row >= rows_ || col >= cols_) {
    throw std::out_of_range("Matrix indices out of range");
  }
  return matrix_[row * cols_ + col];
}

const double& S21Matrix::operator()(int row, int col) const {
  if (row < 0 || col < 0 || row >= rows_ || col >= cols_) {
    throw std::out_of_range("Matrix indices out of range");
  }
  return matrix_[row * cols_ + col];
}

double& S21Matrix::at(int row, int col) {
  if (row < 0 || col < 0 || row >= rows_ || col >= cols_) {
    throw std::out_of_range("Matrix indices out of range");
  }
  return matrix_[row * cols_ + col];
}

const double& S21Matrix::at(int row, int col) const {
  if (row < 0 || col < 0 || row >= rows_ || col >= cols_) {
    throw std::out_of_range("Matrix indices out of range");
  }
  return matrix_[row * cols_ + col];
}

bool S21Matrix::EqMatrix(const S21Matrix& other) const {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    return false;
  }

  const double epsilon = 1e-7;
  for (int i = 0; i < rows_ * cols_; ++i) {
    if (std::abs(matrix_[i] - other.matrix_[i]) > epsilon) {
      return false;
    }
  }
  return true;
}

void S21Matrix::SumMatrix(const S21Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::invalid_argument("Matrix dimensions must match for addition");
  }

  for (int i = 0; i < rows_ * cols_; ++i) {
    matrix_[i] += other.matrix_[i];
  }
}

void S21Matrix::SubMatrix(const S21Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::invalid_argument("Matrix dimensions must match for subtraction");
  }

  for (int i = 0; i < rows_ * cols_; ++i) {
    matrix_[i] -= other.matrix_[i];
  }
}

void S21Matrix::MulNumber(double num) noexcept {
  for (int i = 0; i < rows_ * cols_; ++i) {
    matrix_[i] *= num;
  }
}

void S21Matrix::MulMatrix(const S21Matrix& other) {
  if (cols_ != other.rows_) {
    throw std::invalid_argument(
        "Matrix dimensions incompatible for multiplication");
  }

  double* result = new double[static_cast<size_t>(rows_) * other.cols_]{};

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < other.cols_; ++j) {
      for (int k = 0; k < cols_; ++k) {
        result[i * other.cols_ + j] +=
            matrix_[i * cols_ + k] * other.matrix_[k * other.cols_ + j];
      }
    }
  }

  delete[] matrix_;
  matrix_ = result;
  cols_ = other.cols_;
}

S21Matrix S21Matrix::Transpose() const {
  S21Matrix result(cols_, rows_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      result.matrix_[j * rows_ + i] = matrix_[i * cols_ + j];
    }
  }

  return result;
}

void S21Matrix::remove_row_col(const double* mat, int mat_size, double* target,
                               int row_to_skip, int col_to_skip) const {
  int target_index = 0;

  for (int row = 0; row < mat_size; ++row) {
    if (row == row_to_skip) continue;
    for (int col = 0; col < mat_size; ++col) {
      if (col == col_to_skip) continue;
      target[target_index++] = mat[row * mat_size + col];
    }
  }
}

double S21Matrix::det(const double* mat, int n) const {
  if (n == 1) return mat[0];
  if (n == 2) return mat[0] * mat[3] - mat[1] * mat[2];

  double determinant = 0.0;
  double* tmp = new double[static_cast<size_t>(n - 1) * (n - 1)];
  int sign = 1;

  for (int i = 0; i < n; ++i) {
    remove_row_col(mat, n, tmp, 0, i);
    determinant += sign * mat[i] * det(tmp, n - 1);
    sign = -sign;
  }

  delete[] tmp;
  return determinant;
}

double S21Matrix::Determinant() const {
  if (rows_ != cols_) {
    throw std::logic_error("Matrix must be square for determinant calculation");
  }

  return det(matrix_, rows_);
}

double S21Matrix::Minor(int row, int col) const {
  if (rows_ != cols_) {
    throw std::logic_error("Matrix must be square for minor calculation");
  }
  if (row < 0 || col < 0 || row >= rows_ || col >= cols_) {
    throw std::out_of_range("Matrix indices out of range");
  }

  double* tmp = new double[static_cast<size_t>(rows_ - 1) * (rows_ - 1)];
  remove_row_col(matrix_, rows_, tmp, row, col);

  double minor = det(tmp, rows_ - 1);
  delete[] tmp;

  return minor;
}

S21Matrix S21Matrix::CalcComplements() const {
  if (rows_ != cols_) {
    throw std::logic_error("Matrix must be square for complements calculation");
  }

  S21Matrix complements(rows_, cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      double* tmp = new double[static_cast<size_t>(rows_ - 1) * (rows_ - 1)];
      remove_row_col(matrix_, rows_, tmp, i, j);

      double minor = det(tmp, rows_ - 1);
      int sign = ((i + j) % 2 == 0) ? 1 : -1;
      complements.matrix_[i * cols_ + j] = sign * minor;

      delete[] tmp;
    }
  }

  return complements;
}

S21Matrix S21Matrix::InverseMatrix() const {
  if (rows_ != cols_) {
    throw std::logic_error("Matrix must be square for inverse calculation");
  }

  double determinant = Determinant();
  if (std::abs(determinant) < 1e-7) {
    throw std::logic_error("Matrix is singular and cannot be inverted");
  }

  S21Matrix complements = CalcComplements();
  S21Matrix adjugate = complements.Transpose();
  adjugate.MulNumber(1.0 / determinant);

  return adjugate;
}

int S21Matrix::GetRows() const { return rows_; }

int S21Matrix::GetCols() const { return cols_; }

const double* S21Matrix::GetRaw() const { return matrix_; }

void S21Matrix::SetRows(int rows) {
  if (rows <= 0) {
    throw std::invalid_argument("Number of rows must be positive");
  }

  if (rows == rows_) {
    return;
  }

  double* new_matrix = new double[static_cast<size_t>(rows) * cols_]{};

  int rows_to_copy = std::min(rows, rows_);
  for (int i = 0; i < rows_to_copy; ++i) {
    for (int j = 0; j < cols_; ++j) {
      new_matrix[i * cols_ + j] = matrix_[i * cols_ + j];
    }
  }

  delete[] matrix_;
  matrix_ = new_matrix;
  rows_ = rows;
}

void S21Matrix::SetCols(int cols) {
  if (cols <= 0) {
    throw std::invalid_argument("Number of columns must be positive");
  }

  if (cols == cols_) {
    return;
  }

  double* new_matrix = new double[static_cast<size_t>(rows_) * cols]{};

  int cols_to_copy = std::min(cols, cols_);
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_to_copy; ++j) {
      new_matrix[i * cols + j] = matrix_[i * cols_ + j];
    }
  }

  delete[] matrix_;
  matrix_ = new_matrix;
  cols_ = cols;
}