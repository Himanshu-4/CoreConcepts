#include <cstdint>
#include <cstring>
#include <iostream>
#include <variant>

// C++ struct alignment demo
struct Padded {
  uint8_t a;
  uint32_t b;
  uint8_t c;
};
struct [[gnu::packed]] Packed {
  uint8_t a;
  uint32_t b;
  uint8_t c;
};

// std::variant as a type-safe tagged union (C++17)
using TaggedVal = std::variant<int32_t, float, std::array<uint8_t, 4>>;

void print_tagged(const TaggedVal &v) {
  std::visit(
      [](auto &&arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, int32_t>)
          std::cout << "int   = " << arg << "\n";
        else if constexpr (std::is_same_v<T, float>)
          std::cout << "float = " << arg << "\n";
        else
          std::cout << "bytes = " << std::hex << (int)arg[0] << " "
                    << (int)arg[1] << " " << (int)arg[2] << " " << (int)arg[3]
                    << std::dec << "\n";
      },
      v);
}

int main() {
  std::cout << "sizeof(Padded) = " << sizeof(Padded) << "\n";
  std::cout << "sizeof(Packed) = " << sizeof(Packed) << "\n";

  print_tagged(TaggedVal{int32_t{-42}});
  print_tagged(TaggedVal{3.14f});
  print_tagged(TaggedVal{std::array<uint8_t, 4>{0xDE, 0xAD, 0xBE, 0xEF}});

  union {
    uint32_t u;
    uint8_t b[4];
  } e{0x01020304};
  std::cout << (e.b[0] == 0x01 ? "big" : "little") << "-endian\n";
  return 0;
}
