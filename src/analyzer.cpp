#include "protore/analyzer.hpp"

#include <stdexcept>

namespace protore {

namespace {
[[noreturn]] void not_implemented() { throw std::logic_error("not implemented"); }
}  // namespace

std::vector<OffsetStat> analyze_offsets(
    const std::vector<std::vector<std::uint8_t>>& /*samples*/) {
  not_implemented();
}

std::vector<SignatureEntry> infer_signature(
    const std::vector<std::vector<std::uint8_t>>& /*samples*/) {
  not_implemented();
}

}  // namespace protore
