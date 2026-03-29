#include <fstream>
#include <iostream>
#include <string>

using namespace std;

const int SIZE = 4; // Global variable for matrix size



class Matrix {
private:
  int data[SIZE][SIZE];  // 2D array for matrix data (using int for simplicity)

public:
  // 1. Read values from file into a matrix
  void readFromFile(ifstream& file);

  // 2. Display a matrix
  void display() const;

  // 3. Add two matrices (operator overloading for +)
  Matrix operator+(const Matrix& other) const;

  // 4. Multiply two matrices (operator overloading for *)
  Matrix operator*(const Matrix& other) const;

  // 5. Compute the sum of matrix diagonal elements
  int sumOfDiagonals() const;

  // 6. Swap matrix rows
  void swapRows(int row1, int row2);
};

// ---------- Function Definitions ----------

// 1. Read values from file into a matrix
void Matrix::readFromFile(ifstream& file) {
  // Loop through the rows/columns and read/store each value into matrix
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      file >> data[i][j];
    }
  }
}

// 2. Display a matrix
void Matrix::display() const {
  // Loop through the rows/columns and display each element
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      cout << data[i][j] << "\t";
    }
    cout << endl;
  }
}

// 3. Add two matrices
Matrix Matrix::operator+(const Matrix& other) const {
  // Create a new matrix to store the addition of each element
  Matrix result;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      result.data[i][j] = data[i][j] + other.data[i][j];
    }
  }
  return result;
}

// 4. Multiply two matrices
Matrix Matrix::operator*(const Matrix& other) const {
  Matrix result;

  // Initialize elements to 0
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      result.data[i][j] = 0;
    }
  }

  // Matrix multiplication to store in new matrix
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      for (int k = 0; k < SIZE; k++) { 
        result.data[i][j] += data[i][k] * other.data[k][j];
      }
    }
  }

  return result;
}

// 5. Compute the sum of matrix diagonal elements
int Matrix::sumOfDiagonals() const {
  int sum = 0;

  for (int i = 0; i < SIZE; i++) {
    sum += data[i][i]; // Main diagonal

    if (i != SIZE - 1 - i) {
      sum += data[i][SIZE - 1 - i]; // Secondary diagonal
    }
  }
  return sum;
}

// 6. Swap matrix rows
void Matrix::swapRows(int row1, int row2) {
  // Confirm both rows are valid and perform the swap
  if (row1 >= 0 && row1 < SIZE && row2 >= 0 && row2 < SIZE) {
    for (int j = 0; j < SIZE; j++) {
      int temp = data[row1][j];
      data[row1][j] = data[row2][j];
      data[row2][j] = temp;
    }
  }
}

// ---------- Main Function ----------
int main() {
  // Example usage:
  string filePath = "matrix-data.txt";

  ifstream file(filePath);

  if (!file.is_open()) {
    cerr << "Failed to open file: " << filePath << endl;
    return 1;
  }

  Matrix mat1, mat2;

  mat1.readFromFile(file);
  mat2.readFromFile(file);

  file.close();

  cout << "Matrix 1:" << endl;
  mat1.display();
  cout << endl;

  cout << "Matrix 2:" << endl;
  mat2.display();
  cout << endl;

  Matrix sum = mat1 + mat2;
  cout << "Sum of matrices:" << endl;
  sum.display();
  cout << endl;

  Matrix product = mat1 * mat2;
  cout << "Product of matrices:" << endl;
  product.display();
  cout << endl;

  cout << "Sum of diagonals of Matrix 1: " << mat1.sumOfDiagonals() << endl;
  cout << endl;

  mat1.swapRows(0, 2);
  cout << "Matrix 1 after swapping rows:" << endl;
  mat1.display();

  return 0;
}
