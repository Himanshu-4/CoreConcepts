#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>

class FixedString {
  static constexpr size_t MAX = 128;
  char buf_[MAX];
  size_t len_;

public:
  FixedString() : len_(0) { buf_[0] = '\0'; }
  explicit FixedString(const char *s) : len_(0) {
    while (len_ < MAX - 1 && s[len_]) {
      buf_[len_] = s[len_];
      len_++;
    }
    buf_[len_] = '\0';
  }
  size_t length() const { return len_; }
  const char *c_str() const { return buf_; }

  FixedString reversed() const {
    FixedString r = *this;
    std::reverse(r.buf_, r.buf_ + r.len_);
    return r;
  }
  bool is_palindrome() const {
    for (size_t lo = 0, hi = len_ - 1; lo < hi; lo++, hi--)
      if (buf_[lo] != buf_[hi])
        return false;
    return true;
  }
  int find(const char *needle) const {
    size_t nlen = 0;
    while (needle[nlen])
      nlen++;
    if (nlen > len_)
      return -1;
    for (size_t i = 0; i <= len_ - nlen; i++) {
      size_t j = 0;
      while (j < nlen && buf_[i + j] == needle[j])
        j++;
      if (j == nlen)
        return (int)i;
    }
    return -1;
  }
};

int main() {
  FixedString s("embedded systems");
  std::cout << "str:       " << s.c_str() << "\n";
  std::cout << "len:       " << s.length() << "\n";
  std::cout << "reversed:  " << s.reversed().c_str() << "\n";

  FixedString pal("racecar");
  std::cout << "palindrome '" << pal.c_str()
            << "': " << (pal.is_palindrome() ? "yes" : "no") << "\n";
  std::cout << "find 'embedded': " << s.find("embedded") << "\n";
  return 0;
}
