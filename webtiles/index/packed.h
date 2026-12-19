#pragma once

#include "webtiles/common.h"

#include <bit>
#include <cstring>

namespace webtiles::index {

struct PackedLocation {
    // Same packing as fbs::Location:
    // |40-bit offset|24-bit size|
    // |0          39|40       63|
    // Max values:
    // offset: 2^40 = 1024 GiB
    // size:   2^24 = 16 MiB
    uint64_t v;

    uint64_t offset() const { return v & ((1ULL << 40) - 1); }
    uint64_t size() const { return v >> 40; }

    bool operator==(const PackedLocation&) const = default;
};

inline PackedLocation pack(Location l)
{
    return {.v = (l.size << 40) | l.offset};
}

inline Location unpack(PackedLocation l)
{
    return {.offset = l.offset(), .size = l.size()};
}

inline PackedLocation readPacked(const void* buffer)
{
    PackedLocation result;
    memcpy(&result.v, buffer, sizeof(result.v));
    return result;
}

inline void writePacked(void* buffer, PackedLocation location)
{
    memcpy(buffer, &location.v, sizeof(location.v));
}

constexpr size_t PACKED_SIZE = 8;
static_assert(sizeof(PackedLocation) == PACKED_SIZE);
static_assert(sizeof(PackedLocation) == sizeof(uint64_t));

template <typename To> constexpr To castPacked(auto location)
{
    static_assert(sizeof(To) == PACKED_SIZE);
    static_assert(sizeof(location) == PACKED_SIZE);
    return std::bit_cast<To>(location);
}

} // namespace webtiles::index
