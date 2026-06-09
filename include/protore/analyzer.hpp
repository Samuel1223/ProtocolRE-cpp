#ifndef PROTORE_ANALYZER_HPP
#define PROTORE_ANALYZER_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

#include "protore/byteio.hpp"

namespace protore {

// How a single byte position behaves across a collection of captured packets of
// the same length. Positions that never change are the protocol's fixed
// structure (magic bytes, version fields, ...); positions that change carry
// per-packet data.
enum class OffsetKind {
  Constant,  // the byte holds the same value in every sample
  Variable,  // the byte takes more than one value across the samples
};

// Summary of one byte position across all samples.
struct OffsetStat {
  std::size_t offset;         // the byte position this summarizes
  OffsetKind kind;            // Constant if only one distinct value was seen, else Variable
  std::size_t distinct;       // how many distinct byte values were seen at this position
  std::uint8_t modal_value;   // the most frequently occurring byte value at this position
};

// One fixed byte of an inferred protocol signature.
struct SignatureEntry {
  std::size_t offset;       // position of the fixed byte
  std::uint8_t value;       // the value it always holds
};

// Summarize every byte position across `samples`, returned in increasing offset
// order (offset 0 first). All samples must have the same length; that common
// length determines how many OffsetStat entries are returned.
//
// Throws std::invalid_argument if `samples` is empty, or if the samples are not
// all the same length.
std::vector<OffsetStat> analyze_offsets(const std::vector<std::vector<std::uint8_t>>& samples);

// Infer the protocol signature: the byte positions that are Constant across all
// samples, each paired with the value held there, in increasing offset order.
//
// Throws std::invalid_argument under the same conditions as analyze_offsets.
std::vector<SignatureEntry> infer_signature(const std::vector<std::vector<std::uint8_t>>& samples);

}  // namespace protore

#endif  // PROTORE_ANALYZER_HPP
