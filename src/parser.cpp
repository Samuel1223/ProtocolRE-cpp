#include "protore/parser.hpp"

#include <stdexcept>

namespace protore {

namespace {
[[noreturn]] void not_implemented() { throw std::logic_error("not implemented"); }
}  // namespace

PacketHeader parse_packet(const std::vector<std::uint8_t>& /*bytes*/) { not_implemented(); }

}  // namespace protore
