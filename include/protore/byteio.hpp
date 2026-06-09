#ifndef PROTORE_BYTEIO_HPP
#define PROTORE_BYTEIO_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

namespace protore {

// Low-level helpers for reading fixed-width integers out of a raw byte buffer.
// Network protocols put multi-byte integers in big-endian ("network byte
// order"), so the 16- and 32-bit readers below assume big-endian.
//
// These primitives are already implemented; the packet parser and the offset
// analyzer are expected to build on top of them.

// Read the unsigned 8-bit value at `offset`.
// Throws std::out_of_range if `offset` is past the end of `buf`.
std::uint8_t read_u8(const std::vector<std::uint8_t>& buf, std::size_t offset);

// Read a big-endian unsigned 16-bit value occupying bytes [offset, offset+2).
// Throws std::out_of_range if those two bytes are not fully inside `buf`.
std::uint16_t read_u16_be(const std::vector<std::uint8_t>& buf, std::size_t offset);

// Read a big-endian unsigned 32-bit value occupying bytes [offset, offset+4).
// Throws std::out_of_range if those four bytes are not fully inside `buf`.
std::uint32_t read_u32_be(const std::vector<std::uint8_t>& buf, std::size_t offset);

}  // namespace protore

#endif  // PROTORE_BYTEIO_HPP
