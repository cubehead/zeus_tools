#pragma once
#include <cstddef>
#include <functional>

namespace zeus {
inline constexpr std::size_t max_search_matches = 10000;
inline constexpr std::size_t max_formatted_bytes = 64U * 1024U * 1024U;
inline constexpr std::size_t max_csv_cells = 4000000;
struct SearchOptions {
    std::function<bool()> canceled;
    bool* truncated = nullptr;
    bool stop(std::size_t count) const {
        if (count >= max_search_matches) {
            if (truncated) *truncated = true;
            return true;
        }
        return canceled && canceled();
    }
};
}
