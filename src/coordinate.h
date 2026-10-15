#include <cstddef>

struct Coordinate {
    int x{};
    int y{};

    bool operator==(const Coordinate& other) const;
    std::size_t operator()(const Coordinate& coordinateToHash) const noexcept;
};
