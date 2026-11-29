#include "./s21_matrix_oop_tests.h"

TEST(Constructors, base_constructor) {
  S21Matrix M1;

  EXPECT_EQ(M1.get_rows(), 0);
  EXPECT_EQ(M1.get_cols(), 0);
  EXPECT_EQ(M1.get_matrix(), nullptr);
}

TEST(Constructors, additional_constructor) {
  S21Matrix M1(2, 3);

  EXPECT_EQ(M1.get_rows(), 2);
  EXPECT_EQ(M1.get_cols(), 3);
  for (int i = 0; i < M1.get_rows(); i++) {
    for (int j = 0; j < M1.get_cols(); j++) {
      EXPECT_DOUBLE_EQ(M1.get_matrix()[i][j], 0);
    }
  }

  EXPECT_THROW(S21Matrix M2(0, 0), std::domain_error);
}

TEST(Constructors, copy_constructor) {
  S21Matrix M1(2, 3);
  double array[6]{1, 2, 3, 4, 5, 6};
  M1.set_matrix(array, 6);

  S21Matrix M2(M1);

  EXPECT_EQ(M2.get_rows(), M1.get_rows());
  EXPECT_EQ(M2.get_cols(), M1.get_cols());
  EXPECT_NE(M2.get_matrix(), M1.get_matrix());
  for (int i = 0; i < M2.get_rows(); i++) {
    for (int j = 0; j < M2.get_cols(); j++) {
      EXPECT_DOUBLE_EQ(M2.get_matrix()[i][j], M1.get_matrix()[i][j]);
    }
  }
}

TEST(Constructors, move_constructor) {
  S21Matrix M1(2, 3);
  double array[6]{1, 2, 3, 4, 5, 6};
  M1.set_matrix(array, 6);

  S21Matrix M2(M1);
  S21Matrix M3(std::move(M2));

  EXPECT_EQ(M2.get_rows(), 0);
  EXPECT_EQ(M2.get_cols(), 0);
  EXPECT_EQ(M2.get_matrix(), nullptr);

  EXPECT_EQ(M3.get_rows(), M1.get_rows());
  EXPECT_EQ(M3.get_cols(), M1.get_cols());
  EXPECT_NE(M3.get_matrix(), M1.get_matrix());
  for (int i = 0; i < M3.get_rows(); i++) {
    for (int j = 0; j < M3.get_cols(); j++) {
      EXPECT_DOUBLE_EQ(M3.get_matrix()[i][j], M3.get_matrix()[i][j]);
    }
  }
}

TEST(Destructos, base_destructor) {
  S21Matrix M1(2, 3);

  M1.~S21Matrix();

  EXPECT_EQ(M1.get_rows(), 0);
  EXPECT_EQ(M1.get_cols(), 0);
  EXPECT_EQ(M1.get_matrix(), nullptr);
}

TEST(Functions, EqMatrix) {
  S21Matrix M1(2, 3);
  double array1[6]{1, 2, 3, 4, 5, 6};
  M1.set_matrix(array1, 6);

  S21Matrix M2(M1);

  EXPECT_TRUE(M1.EqMatrix(M2));

  M2.get_matrix()[1][1] = 777;
  EXPECT_FALSE(M1.EqMatrix(M2));

  S21Matrix M3(3, 3);
  EXPECT_FALSE(M1.EqMatrix(M3));

  S21Matrix M4;
  S21Matrix M5;
  M4.EqMatrix(M5);
  S21Matrix M6(2, 2);
}

TEST(Functions, SumMatrix) {
  S21Matrix M1(2, 3);
  double array1[6]{1, 2, 3, 4, 5, 6};
  M1.set_matrix(array1, 6);

  S21Matrix M2(2, 5);

  EXPECT_THROW(M1.SumMatrix(M2), std::logic_error);

  S21Matrix M3(2, 3);
  double array2[6]{7, 8, 9, 0, 1, 23};
  M3.set_matrix(array2, 6);

  S21Matrix M4(M3);

  M4.SumMatrix(M1);
  for (int i = 0; i < M3.get_rows(); i++) {
    for (int j = 0; j < M3.get_cols(); j++) {
      EXPECT_DOUBLE_EQ(M4.get_matrix()[i][j],
                       M3.get_matrix()[i][j] + M1.get_matrix()[i][j]);
    }
  }
}

TEST(Functions, SubMatrix) {
  S21Matrix M1(2, 3);
  double array1[6]{1, 2, 3, 4, 5, 6};
  M1.set_matrix(array1, 6);

  S21Matrix M2(2, 5);

  EXPECT_THROW(M1.SubMatrix(M2), std::logic_error);

  S21Matrix M3(2, 3);
  double array2[6]{7, 8, 9, 0, 1, 23};
  M3.set_matrix(array2, 6);

  S21Matrix M4(M3);

  M4.SubMatrix(M1);
  for (int i = 0; i < M3.get_rows(); i++) {
    for (int j = 0; j < M3.get_cols(); j++) {
      EXPECT_DOUBLE_EQ(M4.get_matrix()[i][j],
                       M3.get_matrix()[i][j] - M1.get_matrix()[i][j]);
    }
  }
}

TEST(Functions, MulNumber) {
  S21Matrix M1(2, 3);
  double array1[6]{1, 2, 3, 4, 5, 6};
  M1.set_matrix(array1, 6);

  S21Matrix M2(M1);

  double num{7};
  M1.MulNumber(num);
  for (int i = 0; i < M1.get_rows(); i++) {
    for (int j = 0; j < M1.get_cols(); j++) {
      EXPECT_DOUBLE_EQ(M1.get_matrix()[i][j], M2.get_matrix()[i][j] * num);
    }
  }
}

TEST(Functions, MulMatrix) {
  S21Matrix M1(2, 3);
  double array1[6]{1, 2, 3, 4, 5, 6};
  M1.set_matrix(array1, 6);

  S21Matrix M2(M1);

  EXPECT_THROW(M1.MulMatrix(M2), std::logic_error);

  S21Matrix M3(3, 2);
  double array2[6]{1, 2, 3, 4, 5, 6};
  M3.set_matrix(array2, 6);

  S21Matrix M4(2, 2);
  double array3[4]{22, 28, 49, 64};
  M4.set_matrix(array3, 4);

  S21Matrix M5 = M1 * M3;

  EXPECT_EQ(M5.get_rows(), 2);
  EXPECT_EQ(M5.get_cols(), 2);
  for (int i = 0; i < M5.get_rows(); i++) {
    for (int j = 0; j < M5.get_cols(); j++) {
      EXPECT_DOUBLE_EQ(M5.get_matrix()[i][j], M4.get_matrix()[i][j]);
    }
  }

  S21Matrix M6;
  S21Matrix M7;
  M6.MulMatrix(M7);
}

TEST(Functions, Transpose) {
  S21Matrix M1(2, 3);
  double array1[6]{1, 2, 3, 4, 5, 6};
  M1.set_matrix(array1, 6);

  S21Matrix M2 = M1.Transpose();

  EXPECT_EQ(M2.get_rows(), 3);
  EXPECT_EQ(M2.get_cols(), 2);
  for (int i = 0; i < M2.get_rows(); i++) {
    for (int j = 0; j < M2.get_cols(); j++) {
      EXPECT_DOUBLE_EQ(M2.get_matrix()[i][j], M1.get_matrix()[j][i]);
    }
  }
}

TEST(Functions, CalcComplements) {
  S21Matrix M1(3, 3);
  double array1[9]{1, 2, 3, 4, 5, 6, 7, 8, 9};
  M1.set_matrix(array1, 9);

  S21Matrix M2(3, 3);
  double array2[9]{-3, 6, -3, 6, -12, 6, -3, 6, -3};
  M2.set_matrix(array2, 9);

  S21Matrix M3 = M1.CalcComplements();

  EXPECT_EQ(M3.get_rows(), 3);
  EXPECT_EQ(M3.get_cols(), 3);
  for (int i = 0; i < M3.get_rows(); i++) {
    for (int j = 0; j < M3.get_cols(); j++) {
      EXPECT_DOUBLE_EQ(M3.get_matrix()[i][j], M2.get_matrix()[j][i]);
    }
  }

  S21Matrix M4(1, 1);
  S21Matrix M5 = M4.CalcComplements();

  EXPECT_EQ(M5.get_rows(), 1);
  EXPECT_EQ(M5.get_cols(), 1);
  EXPECT_EQ(M5.get_matrix()[0][0], 1);

  S21Matrix M6(2, 3);
  EXPECT_THROW(M6.CalcComplements(), std::logic_error);
}

TEST(Functions, Determinant) {
  S21Matrix M1(3, 3);
  double array1[9]{1, 2, 3, 4, 5, 6, 7, 8, 999};
  M1.set_matrix(array1, 9);

  double val1 = M1.Determinant();

  EXPECT_DOUBLE_EQ(val1, -2970);

  S21Matrix M2(2, 3);
  EXPECT_THROW(M2.Determinant(), std::logic_error);
}

TEST(Functions, InverseMatrix) {
  S21Matrix M1(3, 3);
  double array1[9]{1, 2, 3, 4, 5, 6, 7, 8, 9};
  M1.set_matrix(array1, 9);

  EXPECT_THROW(M1.InverseMatrix(), std::logic_error);

  S21Matrix M2(3, 3);
  double array2[9]{1, 2, 3, 4, 5, 6, 7, 8, 999};
  M2.set_matrix(array2, 9);

  S21Matrix M3(3, 3);
  double array3[9]{-1.66566,   0.664646,  0.0010101,  1.33131,  -0.329293,
                   -0.0020202, 0.0010101, -0.0020202, 0.0010101};
  M3.set_matrix(array3, 9);

  S21Matrix M4 = M2.InverseMatrix();

  EXPECT_EQ(M4.get_rows(), 3);
  EXPECT_EQ(M4.get_cols(), 3);
  for (int i = 0; i < M4.get_rows(); i++) {
    for (int j = 0; j < M4.get_cols(); j++) {
      EXPECT_NEAR(M4.get_matrix()[i][j], M3.get_matrix()[i][j], 1e-5);
    }
  }
}

TEST(Operators, Operator_overloading) {
  S21Matrix M1(3, 3);
  S21Matrix M2(3, 3);
  S21Matrix M3(3, 3);
  M3 = M1 + M2;
  M3.get_rows();
  M3 = M1 - M2;
  M3.get_rows();
  M3 = M1 * 777;
  M3.get_rows();
  M3 = 777 * M1;
  M3.get_rows();
  M3 = M1 * M2;
  M3.get_rows();
  M1 == M2;
  M3 = M3;
  M3 = M1;
  M3 = std::move(M3);
  M3 = std::move(M1);
  M1 = M2;
  M3 = M2;
  M3 += M1;
  M3 -= M1;
  M3 *= 777;
  M3 *= M1;
  M3(1, 1) = 777;
  EXPECT_THROW(M2(4, 4), std::out_of_range);
}

TEST(Accessors_Mutators, geter_seter) {
  S21Matrix M1(3, 3);

  M1.get_rows();
  M1.get_cols();
  M1.get_matrix();

  M1.set_rows(4);
  M1.set_cols(4);

  EXPECT_THROW(M1.set_rows(0), std::domain_error);
  EXPECT_THROW(M1.set_cols(0), std::domain_error);

  double array1[9]{1, 2, 3, 4, 5, 6, 7, 8, 9};
  M1.set_matrix(array1, 9);

  S21Matrix M2;
  M2.set_matrix(array1, 9);
}

TEST(Test_Functions, functions) {
  S21Matrix M1(3, 3);
  print_matrix(M1);
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}