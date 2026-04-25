// Source: https://www.geeksforgeeks.org/dsa/how-do-dynamic-arrays-work/
#include <iostream>
#include <stdexcept>

template <typename T> class DynamicArray {
  T *data_;
  size_t size_;
  size_t cap_;

  void grow() {
    size_t new_cap = cap_ ? cap_ * 2 : 1;
    T *tmp = new T[new_cap];
    for (size_t i = 0; i < size_; i++)
      tmp[i] = data_[i];
    delete[] data_;
    data_ = tmp;
    cap_ = new_cap;
  }

public:
  DynamicArray() : data_(nullptr), size_(0), cap_(0) {}
  ~DynamicArray() { delete[] data_; }

  void push_back(const T &v) {
    if (size_ == cap_)
      grow();
    data_[size_++] = v;
  }
  void pop_back() {
    if (size_)
      size_--;
  }
  T &operator[](size_t i) { return data_[i]; }
  size_t size() const { return size_; }
  size_t capacity() const { return cap_; }
  bool empty() const { return size_ == 0; }

  void insert(size_t idx, const T &v) {
    if (idx > size_)
      throw std::out_of_range("insert");
    if (size_ == cap_)
      grow();
    for (size_t i = size_; i > idx; i--)
      data_[i] = data_[i - 1];
    data_[idx] = v;
    size_++;
  }
  void erase(size_t idx) {
    if (idx >= size_)
      throw std::out_of_range("erase");
    for (size_t i = idx; i < size_ - 1; i++)
      data_[i] = data_[i + 1];
    size_--;
  }
  int find(const T &v) const {
    for (size_t i = 0; i < size_; i++)
      if (data_[i] == v)
        return (int)i;
    return -1;
  }
  void print() const {
    std::cout << "[ ";
    for (size_t i = 0; i < size_; i++)
      std::cout << data_[i] << " ";
    std::cout << "] size=" << size_ << " cap=" << cap_ << "\n";
  }
};

int main() {
  DynamicArray<int> da;
  for (int i = 1; i <= 10; i++)
    da.push_back(i);
  da.print();
  da.insert(3, 99);
  std::cout << "After insert 99 at 3: ";
  da.print();
  da.pop_back();
  std::cout << "After pop_back: ";
  da.print();
  da.erase(3);
  std::cout << "After erase idx 3: ";
  da.print();
  std::cout << "Find 5 → " << da.find(5) << "\n";
  return 0;
}
