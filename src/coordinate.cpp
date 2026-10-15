#include "coordinate.h"
#include <cstddef>

bool Coordinate::operator==(const Coordinate& other) const {
    if (x == other.x && y == other.y) return true;
    return false;
}

std::size_t Coordinate::operator()(const Coordinate& coordinateToHash) const noexcept {
    std::size_t hashKey{ (std::size_t) coordinateToHash.x + 10000 * (std::size_t) coordinateToHash.y };
    return hashKey;
}
