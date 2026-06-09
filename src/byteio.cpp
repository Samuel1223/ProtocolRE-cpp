#include "protore/byteio.hpp"

#include <stdexcept>

namespace protore {

std::uint8_t read_u8(const std::vector<std::uint8_t>& buf, std::size_t offset) {
  if (offset >= buf.size()) {
    throw std::out_of_range("read_u8: offset out of range");
  }
  return buf[offset];
}

std::uint16_t read_u16_be(const std::vector<std::uint8_t>& buf, std::size_t offset) {
  if (offset + 2 > buf.size()) {
    throw std::out_of_range("read_u16_be: offset out of range");
  }
  return static_cast<std::uint16_t>((static_cast<std::uint16_t>(buf[offset]) << 8) |
                                    static_cast<std::uint16_t>(buf[offset + 1]));
}

std::uint32_t read_u32_be(const std::vector<std::uint8_t>& buf, std::size_t offset) {
  if (offset + 4 > buf.size()) {
    throw std::out_of_range("read_u32_be: offset out of range");
  }
  return (static_cast<std::uint32_t>(buf[offset]) << 24) |
         (static_cast<std::uint32_t>(buf[offset + 1]) << 16) |
         (static_cast<std::uint32_t>(buf[offset + 2]) << 8) |
         (static_cast<std::uint32_t>(buf[offset + 3]));
}

}  // namespace protore
