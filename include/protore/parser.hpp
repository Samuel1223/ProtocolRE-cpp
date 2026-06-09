#ifndef PROTORE_PARSER_HPP
#define PROTORE_PARSER_HPP

#include <cstdint>
#include <vector>

#include "protore/byteio.hpp"

namespace protore {

// Header fields decoded from a single captured packet. The packet is assumed to
// be an IPv4 datagram (no link-layer/Ethernet framing) whose payload is a TCP
// segment. The eight fields below are the ones a typical capture pipeline pulls
// out of the IPv4 and TCP headers for downstream analysis.
struct PacketHeader {
  std::uint16_t total_length;    // IPv4 Total Length (header + data), in bytes.
  std::uint16_t identification;  // IPv4 Identification.
  std::uint16_t frag_offset;     // IPv4 fragment offset (the 13-bit field), in 8-byte units.
  std::uint8_t ttl;              // IPv4 Time To Live.
  std::uint8_t protocol;         // IPv4 Protocol number (e.g. 6 for TCP).
  std::uint32_t src_addr;        // IPv4 source address, as a 32-bit big-endian integer.
  std::uint32_t dst_addr;        // IPv4 destination address, as a 32-bit big-endian integer.
  std::uint16_t window;          // TCP Window Size from the segment that follows the IPv4 header.
};

// Decode `bytes` (an IPv4 datagram carrying a TCP segment) into a PacketHeader.
//
// IPv4 header layout (all multi-byte fields big-endian):
//   byte  0        : version (high nibble) and IHL (low nibble; header length in 32-bit words)
//   byte  1        : DSCP/ECN                          (not decoded)
//   bytes 2  ..  3 : total length
//   bytes 4  ..  5 : identification
//   bytes 6  ..  7 : flags (high 3 bits) and fragment offset (low 13 bits)
//   byte  8        : time to live
//   byte  9        : protocol
//   bytes 10 .. 11 : header checksum                   (not decoded)
//   bytes 12 .. 15 : source address
//   bytes 16 .. 19 : destination address
//   bytes 20 .. (IHL*4 - 1) : IPv4 options             (present only when IHL > 5)
//
// The TCP segment begins immediately after the IPv4 header, i.e. at byte
// offset IHL*4. Within the TCP header the Window Size occupies bytes 14..15
// (so it is at IHL*4 + 14 relative to the start of `bytes`).
//
// `frag_offset` is the 13-bit fragment-offset field only; the three flag bits
// that share bytes 6..7 are not part of it.
//
// Throws std::invalid_argument if the version nibble is not 4, or if IHL is
// less than 5 (the minimum legal IPv4 header length).
// Throws std::out_of_range if `bytes` is too short to contain the full IPv4
// header or the TCP window field.
PacketHeader parse_packet(const std::vector<std::uint8_t>& bytes);

}  // namespace protore

#endif  // PROTORE_PARSER_HPP
