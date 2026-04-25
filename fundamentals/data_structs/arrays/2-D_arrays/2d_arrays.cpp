#include <iostream>
#include <stdexcept>
#include <vector>

class Matrix2D {
  std::vector<int> data_;
  size_t rows_, cols_;

public:
  Matrix2D(size_t r, size_t c, int init = 0)
      : data_(r * c, init), rows_(r), cols_(c) {}
  int &at(size_t r, size_t c) {
    if (r >= rows_ || c >= cols_)
      throw std::out_of_range("index");
    return data_[r * cols_ + c];
  }
  const int &at(size_t r, size_t c) const { return data_[r * cols_ + c]; }

  void fill_sequential() {
    int k = 1;
    for (size_t r = 0; r < rows_; r++)
      for (size_t c = 0; c < cols_; c++)
        at(r, c) = k++;
  }

  Matrix2D transpose() const {
    Matrix2D t(cols_, rows_);
    for (size_t r = 0; r < rows_; r++)
      for (size_t c = 0; c < cols_; c++)
        t.at(c, r) = at(r, c);
    return t;
  }

  void print() const {
    for (size_t r = 0; r < rows_; r++) {
      for (size_t c = 0; c < cols_; c++)
        std::cout << at(r, c) << "\t";
      std::cout << "\n";
    }
  }
};

int main() {
  Matrix2D m(4, 4);
  m.fill_sequential();
  std::cout << "Original:\n";
  m.print();
  Matrix2D t = m.transpose();
  std::cout << "Transposed:\n";
  t.print();
  return 0;
}
