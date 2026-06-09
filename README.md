# ProtocolRE-cpp

A small C++17 toolkit for **reverse-engineering binary network protocols** from
captured packets — the kind of work you do when you have a pile of packets on
the wire and no protocol spec.

It has two pieces:

- **Packet parsing** (`protore/parser.hpp`) — decode a raw IPv4 + TCP packet
  into its header fields (total length, identification, fragment offset, TTL,
  protocol, source/destination address, TCP window).
- **Offset analysis** (`protore/analyzer.hpp`) — given many same-length samples
  of an unknown protocol, find which byte positions are fixed structure and
  which carry per-packet data, and derive a protocol *signature* from the fixed
  bytes.

Both build on the big-endian byte readers in `protore/byteio.hpp`.

## Layout

```
include/protore/byteio.hpp     big-endian readers (read_u8 / read_u16_be / read_u32_be)
include/protore/parser.hpp     PacketHeader + parse_packet()
include/protore/analyzer.hpp   OffsetStat / SignatureEntry + analyze_offsets() / infer_signature()
src/byteio.cpp                 byte readers (implemented)
src/parser.cpp                 packet parser
src/analyzer.cpp               offset analyzer
```

## Build

```
cmake -S . -B build && cmake --build build
```

This builds the `protore` static library. Header doc comments are the source of
truth for the contract of each function.
