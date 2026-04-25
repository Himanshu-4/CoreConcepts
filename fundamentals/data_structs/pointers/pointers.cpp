#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <iostream>

// Pointer arithmetic demo
void pointer_arithmetic_demo() {
  int arr[] = {10, 20, 30, 40, 50};
  int *p = arr;
  std::cout << "Pointer arithmetic:\n";
  for (int i = 0; i < 5; i++)
    std::cout << "  *(p+" << i << ") = " << *(p + i) << "\n";
}

// std::function as a type-safe function pointer wrapper
void sort_with_fn(int *arr, int n, std::function<int(int, int)> cmp) {
  for (int i = 0; i < n - 1; i++)
    for (int j = 0; j < n - i - 1; j++)
      if (cmp(arr[j], arr[j + 1]) > 0)
        std::swap(arr[j], arr[j + 1]);
}

// void* raw bytes
void print_raw_bytes(const void *ptr, size_t len) {
  const uint8_t *b = static_cast<const uint8_t *>(ptr);
  std::cout << "Raw bytes: ";
  for (size_t i = 0; i < len; i++)
    std::cout << std::hex << (int)b[i] << " ";
  std::cout << std::dec << "\n";
}

int main() {
  pointer_arithmetic_demo();

  int arr[] = {5, 2, 8, 1, 9};
  sort_with_fn(arr, 5, [](int a, int b) { return a - b; });
  std::cout << "Ascending:  ";
  for (int v : arr)
    std::cout << v << " ";
  std::cout << "\n";

  float f = 3.14f;
  print_raw_bytes(&f, sizeof(f));

  int x = 42;
  int *px = &x;
  int **ppx = &px;
  std::cout << "**ppx = " << **ppx << "\n";
  return 0;
}
