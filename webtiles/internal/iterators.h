#pragma once

#include "webtiles/common.h"
#include "webtiles/index/index_map.h"

#include <ranges>
#include <utility>

namespace webtiles::internal {

// should not be used directly

inline auto tileLocationsRange(index::IndexMap index, uint64_t dataOffset)
{
    return std::views::transform(std::move(index), [dataOffset](const auto& kv) {
        Location location = index::unpack(kv.second);
        location.offset += dataOffset;
        return std::pair{kv.first, location};
    });
}

using TileLocationsRange = decltype(tileLocationsRange(std::declval<index::IndexMap>(), {}));

inline auto tilesRange(TileLocationsRange range, FileAccess fileAccess)
{
    return std::views::transform(std::move(range), [fileAccess](const auto& kv) {
        return std::pair{kv.first, fileAccess(kv.second)};
    });
}

using TilesRange = decltype(tilesRange(std::declval<TileLocationsRange>(), {}));

} // namespace webtiles::internal
