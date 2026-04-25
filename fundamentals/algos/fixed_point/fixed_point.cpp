// Source: https://en.wikipedia.org/wiki/Fixed-point_arithmetic
#include <cstdint>
#include <iomanip>
#include <iostream>

template <int FRAC> class FixedPoint {
  int32_t raw_;
  static constexpr int32_t SCALE = 1 << FRAC;

public:
  explicit FixedPoint(float f = 0.f) : raw_((int32_t)(f * SCALE)) {}
  static FixedPoint from_raw(int32_t r) {
    FixedPoint fp;
    fp.raw_ = r;
    return fp;
  }
  float to_float() const { return (float)raw_ / SCALE; }
  int32_t raw() const { return raw_; }

  FixedPoint operator+(const FixedPoint &o) const {
    return from_raw(raw_ + o.raw_);
  }
  FixedPoint operator-(const FixedPoint &o) const {
    return from_raw(raw_ - o.raw_);
  }
  FixedPoint operator*(const FixedPoint &o) const {
    return from_raw((int32_t)(((int64_t)raw_ * o.raw_) >> FRAC));
  }
  FixedPoint operator/(const FixedPoint &o) const {
    return from_raw((int32_t)(((int64_t)raw_ << FRAC) / o.raw_));
  }
};

int main() {
  using Q16 = FixedPoint<16>;
  Q16 a(3.14f), b(2.0f);
  std::cout << std::fixed << std::setprecision(5);
  std::cout << "a     = " << a.to_float() << "\n";
  std::cout << "b     = " << b.to_float() << "\n";
  std::cout << "a + b = " << (a + b).to_float() << "\n";
  std::cout << "a - b = " << (a - b).to_float() << "\n";
  std::cout << "a * b = " << (a * b).to_float() << "\n";
  std::cout << "a / b = " << (a / b).to_float() << "\n";
  return 0;
}
