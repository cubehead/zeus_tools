#pragma once
#include <filesystem>
#include <string_view>

namespace zeus {
bool save_atomic(const std::filesystem::path& destination, std::string_view bytes);
}
