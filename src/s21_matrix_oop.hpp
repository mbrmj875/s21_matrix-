#ifndef S21_MATRIX_OOP_H
#define S21_MATRIX_OOP_H

class S21Matrix {
 private:
  int rows_;
  int cols_;
  double* matrix_;

  // Helper computation functions
  void remove_row_col(const double* mat, int mat_size, double* tmp,
                      int row_to_skip, int col_to_skip) const;
  double det(const double* mat, int n) const;

 public:
  // Constructors
  S21Matrix();
  S21Matrix(int rows, int cols);
  S21Matrix(const double matrix[], int rows, int cols);

  // Copy constructor
  S21Matrix(const S21Matrix& other);
  // Move constructor
  S21Matrix(S21Matrix&& other) noexcept;
  // Copy assignment operator
  S21Matrix& operator=(const S21Matrix& other);
  // Move assignment operator
  S21Matrix& operator=(S21Matrix&& other) noexcept;
  // Destructor
  ~S21Matrix() noexcept;

  // Arithmetic operators
  S21Matrix& operator+=(const S21Matrix& rhs);
  S21Matrix& operator-=(const S21Matrix& rhs);
  S21Matrix& operator*=(const S21Matrix& rhs);
  S21Matrix& operator*=(double rhs);
  S21Matrix operator+(const S21Matrix& rhs) const;
  S21Matrix operator-(const S21Matrix& rhs) const;
  S21Matrix operator*(const S21Matrix& rhs) const;
  S21Matrix operator*(double rhs) const;

  // Comparison operators
  bool operator==(const S21Matrix& rhs) const;
  bool operator!=(const S21Matrix& rhs) const;

  // Index operator
  double& operator()(int row, int col);
  const double& operator()(int row, int col) const;

  // Matrix operations
  bool EqMatrix(const S21Matrix& other) const;
  void SumMatrix(const S21Matrix& other);
  void SubMatrix(const S21Matrix& other);
  void MulNumber(double num) noexcept;
  void MulMatrix(const S21Matrix& other);
  S21Matrix Transpose() const;
  double Determinant() const;
  S21Matrix CalcComplements() const;
  S21Matrix InverseMatrix() const;
  double Minor(int row, int col) const;  // Added missing method

  // Accessors
  int GetRows() const;
  int GetCols() const;
  const double* GetRaw() const;  // Added missing method

  // Mutators
  void SetRows(int rows);
  void SetCols(int cols);

  // Additional access method
  double& at(int row, int col);              // Added missing method
  const double& at(int row, int col) const;  // Added missing method
};

#endif