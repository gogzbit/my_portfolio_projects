#include "./s21_matrix_oop.h"

namespace s21_matrix {

//###################################
// Public class members:
//###################################

S21Matrix::S21Matrix() noexcept : rows_{0}, cols_{0}, matrix_{nullptr} {}

S21Matrix::S21Matrix(const int rows, const int cols)
    : rows_{rows}, cols_{cols}, matrix_{nullptr} {
  if (rows <= 0 || cols <= 0) {
    rows_ = 0;
    cols_ = 0;
    throw std::domain_error("Matrix sizes should be greater than 0");
  }
  create_matrix(rows_, cols_);
}

S21Matrix::S21Matrix(const S21Matrix& other)
    : S21Matrix(other.rows_, other.cols_) {
  if (matrix_ != nullptr && other.matrix_ != nullptr) {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        matrix_[i][j] = other.matrix_[i][j];
      }
    }
  }
}

S21Matrix::S21Matrix(S21Matrix&& other) : S21Matrix(other.rows_, other.cols_) {
  delete_matrix(rows_);
  rows_ = other.rows_;
  cols_ = other.cols_;
  matrix_ = other.matrix_;
  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;
}

S21Matrix::~S21Matrix() noexcept { delete_matrix(rows_); }

bool S21Matrix::EqMatrix(const S21Matrix& other) const noexcept {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    return false;
  }

  bool result = false;
  if (matrix_ == nullptr || other.matrix_ == nullptr) {
    if (rows_ == 0 && cols_ == 0 && matrix_ == nullptr &&
        other.matrix_ == nullptr) {
      result = true;
    }
    return result;
  }

  result = true;

  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      if (matrix_[i][j] != other.matrix_[i][j]) {
        result = false;
        i = rows_;
        j = cols_;
      }
    }
  }

  return result;
}

void S21Matrix::SumMatrix(const S21Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::logic_error("Matrixes sizes are inccorect for sum");
  }

  if (matrix_ != nullptr && other.matrix_ != nullptr) {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        matrix_[i][j] += other.matrix_[i][j];
      }
    }
  }
}

void S21Matrix::SubMatrix(const S21Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::logic_error("Matrixes sizes are inccorect for sub");
  }

  if (matrix_ != nullptr && other.matrix_ != nullptr) {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        matrix_[i][j] -= other.matrix_[i][j];
      }
    }
  }
}

void S21Matrix::MulNumber(const double num) noexcept {
  if (matrix_ != nullptr) {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        matrix_[i][j] *= num;
      }
    }
  }
}

void S21Matrix::MulMatrix(const S21Matrix& other) {
  if (cols_ != other.rows_) {
    throw std::logic_error("Matrixes sizes are inccorect for mult");
  }

  if (matrix_ == nullptr || other.matrix_ == nullptr) {
    return;
  }

  S21Matrix result{rows_, other.cols_};

  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < other.cols_; j++) {
      for (int k = 0; k < cols_; k++) {
        result.matrix_[i][j] += matrix_[i][k] * other.matrix_[k][j];
      }
    }
  }

  *this = std::move(result);
}

S21Matrix S21Matrix::Transpose() const {
  S21Matrix result(cols_, rows_);

  if (matrix_ != nullptr && result.matrix_ != nullptr) {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        result.matrix_[j][i] = matrix_[i][j];
      }
    }
  }

  return result;
}

S21Matrix S21Matrix::CalcComplements() const {
  if (rows_ != cols_) {
    throw std::logic_error("Matrixes is not square");
  }

  S21Matrix result(rows_, cols_);

  if (rows_ == 1) {
    result.matrix_[0][0] = 1.0;
  } else if (rows_ > 1) {
    S21Matrix minor_matrix(rows_ - 1, cols_ - 1);
    int sign;
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        fill_minor_matrix(minor_matrix, i, j);
        sign = ((i + j) % 2 == 0) ? (+1) : (-1);
        result.matrix_[i][j] = sign * minor_matrix.determinant_calculation();
      }
    }
  }
  return result;
}

double S21Matrix::Determinant() const {
  if (rows_ != cols_) {
    throw std::logic_error("Matrixes is not square");
  }

  double result = determinant_calculation();

  return result;
}

S21Matrix S21Matrix::InverseMatrix() const {
  double determinant = Determinant();

  if (determinant == 0) {
    throw std::logic_error("Matrix determinant equal 0");
  }

  S21Matrix result(this->CalcComplements().Transpose() * (1 / determinant));

  return result;
}

S21Matrix S21Matrix::operator+(const S21Matrix& other) const {
  S21Matrix result(*this);
  result.SumMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator-(const S21Matrix& other) const {
  S21Matrix result(*this);
  result.SubMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator*(const double num) const noexcept {
  S21Matrix result(*this);
  result.MulNumber(num);
  return result;
}

S21Matrix operator*(const double num, const S21Matrix& matrix) noexcept {
  return matrix * num;
}

S21Matrix S21Matrix::operator*(const S21Matrix& other) const {
  S21Matrix result(*this);
  result.MulMatrix(other);
  return result;
}

bool S21Matrix::operator==(const S21Matrix& other) const noexcept {
  return EqMatrix(other);
}

S21Matrix& S21Matrix::operator=(const S21Matrix& other) {
  if (this == &other) {
    return *this;
  }

  S21Matrix result(other);

  delete_matrix(rows_);
  this->rows_ = result.rows_;
  this->cols_ = result.cols_;
  this->matrix_ = result.matrix_;
  result.matrix_ = nullptr;
  return *this;
}

S21Matrix& S21Matrix::operator=(S21Matrix&& other) noexcept {
  if (this == &other) {
    return *this;
  }

  delete_matrix(rows_);
  this->rows_ = other.rows_;
  this->cols_ = other.cols_;
  this->matrix_ = other.matrix_;
  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;

  return *this;
}

S21Matrix& S21Matrix::operator+=(const S21Matrix& other) {
  this->SumMatrix(other);
  return *this;
}

S21Matrix& S21Matrix::operator-=(const S21Matrix& other) {
  this->SubMatrix(other);
  return *this;
}

S21Matrix& S21Matrix::operator*=(const double num) noexcept {
  this->MulNumber(num);
  return *this;
}

S21Matrix& S21Matrix::operator*=(const S21Matrix& other) {
  this->MulMatrix(other);
  return *this;
}

double& S21Matrix::operator()(const int i, const int j) {
  if (i < 0 || i > (rows_ - 1) || j < 0 || j > (cols_ - 1)) {
    throw std::out_of_range("Matrix indexes out of range");
  }
  return matrix_[i][j];
}

//###################################
// Accessors & Mutators:
//###################################

int S21Matrix::get_rows() const noexcept { return rows_; }

int S21Matrix::get_cols() const noexcept { return cols_; }

double** S21Matrix::get_matrix() const noexcept { return matrix_; }

void S21Matrix::set_rows(const int new_rows) {
  if (new_rows <= 0) {
    throw std::domain_error("Matrix sizes should be greater than 0");
  }

  S21Matrix result(new_rows, cols_);

  int min_rows = std::min(rows_, new_rows);
  if (matrix_ != nullptr && result.matrix_ != nullptr) {
    for (int i = 0; i < min_rows; i++) {
      for (int j = 0; j < cols_; j++) {
        result.matrix_[i][j] = matrix_[i][j];
      }
    }
  }
  *this = std::move(result);
}

void S21Matrix::set_cols(const int new_cols) {
  if (new_cols <= 0) {
    throw std::domain_error("Matrix sizes should be greater than 0");
  }
  S21Matrix result(rows_, new_cols);

  int min_cols = std::min(cols_, new_cols);
  if (matrix_ != nullptr && result.matrix_ != nullptr) {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < min_cols; j++) {
        result.matrix_[i][j] = matrix_[i][j];
      }
    }
  }
  *this = std::move(result);
}

void S21Matrix::set_matrix(const double* inp_matrix,
                           const int inp_mat_length) noexcept {
  if (matrix_ == nullptr || inp_matrix == nullptr) {
    return;
  }

  if (rows_ * cols_ == inp_mat_length) {
    for (int i = 0; i < rows_; i++) {
      for (int j = 0; j < cols_; j++) {
        matrix_[i][j] = inp_matrix[i * cols_ + j];
      }
    }
  }
}

//###################################
// Test functions:
//###################################

void print_matrix(const S21Matrix& matrix) noexcept {
  std::cout << matrix.rows_ << "x" << matrix.cols_ << std::endl;
  if (matrix.matrix_ != nullptr) {
    for (int i = 0; i < matrix.rows_; i++) {
      for (int j = 0; j < matrix.cols_; j++) {
        std::cout << matrix.matrix_[i][j] << " ";
      }
      std::cout << std::endl;
    }
  }
}

//###################################
// Private class members:
//###################################

void S21Matrix::create_matrix(const int rows, const int cols) {
  matrix_ = new double* [rows] { nullptr };
  for (int i = 0; i < rows; i++) {
    matrix_[i] = new double[cols]{};
  }
}

void S21Matrix::delete_matrix(const int rows) noexcept {
  if (matrix_ != nullptr) {
    for (int i = 0; i < rows; i++) {
      if (matrix_[i] != nullptr) {
        delete[] matrix_[i];
        matrix_[i] = nullptr;
      }
    }
    delete[] matrix_;
    matrix_ = nullptr;
    rows_ = 0;
    cols_ = 0;
  }
}

double S21Matrix::determinant_calculation() const {
  double result = 0.0;

  if (rows_ == 1) {
    result = matrix_[0][0];
  } else {
    for (int i = 0, sign = 1; i < cols_; i++, sign *= -1) {
      S21Matrix minor_matrix(rows_ - 1, cols_ - 1);
      fill_minor_matrix(minor_matrix, 0, i);
      result += sign * matrix_[0][i] * minor_matrix.determinant_calculation();
    }
  }

  return result;
}

void S21Matrix::fill_minor_matrix(S21Matrix& minor_matrix, const int minor_row,
                                  const int minor_col) const noexcept {
  for (int i = 0, minor_i = 0; minor_i < minor_matrix.rows_; i++, minor_i++) {
    if (i == minor_row) {
      i++;
    }
    for (int j = 0, minor_j = 0; minor_j < minor_matrix.cols_; j++, minor_j++) {
      if (j == minor_col) {
        j++;
      }
      minor_matrix.matrix_[minor_i][minor_j] = matrix_[i][j];
    }
  }
}

}  // namespace s21_matrix