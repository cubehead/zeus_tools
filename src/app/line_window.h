#pragma once
#include <algorithm>
#include <string_view>

namespace zeus::app_components {
struct LineWindow {
    std::size_t start;
    std::size_t length;
    std::size_t local(std::size_t column) const {
        return std::clamp(column, start, start + length) - start;
    }
};

inline LineWindow line_window(std::string_view line, std::size_t offset,
                              std::size_t budget = 16384) {
    const auto boundary = [line](std::size_t i) {
        while (i && i < line.size() && (static_cast<unsigned char>(line[i]) & 0xc0) == 0x80) --i;
        return i;
    };
    const auto start = boundary(std::min(offset, line.size()));
    const auto end = boundary(start + std::min(budget, line.size() - start));
    return {start, end - start};
}
}
