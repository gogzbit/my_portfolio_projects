#ifndef S21_MATRIX_OOP_H_
#define S21_MATRIX_OOP_H_

#include <iostream>
#include <new>
#include <stdexcept>

namespace s21_matrix {

class S21Matrix {
 public:
  S21Matrix() noexcept;
  S21Matrix(const int rows, const int cols);
  S21Matrix(const S21Matrix& other);
  S21Matrix(S21Matrix&& other);
  ~S21Matrix() noexcept;

  bool EqMatrix(const S21Matrix& other) const noexcept;
  void SumMatrix(const S21Matrix& other);
  void SubMatrix(const S21Matrix& other);
  void MulNumber(const double num) noexcept;
  void MulMatrix(const S21Matrix& other);
  S21Matrix Transpose() const;
  S21Matrix CalcComplements() const;
  double Determinant() const;
  S21Matrix InverseMatrix() const;

  S21Matrix operator+(const S21Matrix& other) const;
  S21Matrix operator-(const S21Matrix& other) const;
  S21Matrix operator*(const double num) const noexcept;
  friend S21Matrix operator*(const double num,
                             const S21Matrix& matrix) noexcept;
  S21Matrix operator*(const S21Matrix& other) const;
  bool operator==(const S21Matrix& other) const noexcept;
  S21Matrix& operator=(const S21Matrix& other);
  S21Matrix& operator=(S21Matrix&& other) noexcept;
  S21Matrix& operator+=(const S21Matrix& other);
  S21Matrix& operator-=(const S21Matrix& other);
  S21Matrix& operator*=(const double num) noexcept;
  S21Matrix& operator*=(const S21Matrix& other);
  double& operator()(const int i, const int j);

  int get_rows() const noexcept;
  int get_cols() const noexcept;
  double** get_matrix() const noexcept;
  void set_rows(const int new_rows);
  void set_cols(const int new_cols);
  void set_matrix(const double* inp_matrix, const int inp_mat_length) noexcept;

  friend void print_matrix(const S21Matrix& matrix) noexcept;

 private:
  int rows_;
  int cols_;
  double** matrix_;

  void create_matrix(const int rows, const int cols);
  void delete_matrix(const int rows) noexcept;
  double determinant_calculation() const;
  void fill_minor_matrix(S21Matrix& minor_matrix, const int minor_row,
                         const int minor_col) const noexcept;
};

}  // namespace s21_matrix

#endif