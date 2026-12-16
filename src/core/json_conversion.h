#pragma once

#include <yaml-cpp/yaml.h>
#include <string>

namespace zeus {
// Only call after JSON validation. yaml-cpp accepts \Uxxxxxxxx but rejects
// UTF-16 surrogate pairs. Skip escaped backslashes, including in object keys.
inline YAML::Node load_validated_json(const std::string& json) {
    if (json.find("\\u") == std::string::npos) return YAML::Load(json);
    std::string normalized;
    normalized.reserve(json.size());
    for (std::size_t i = 0; i < json.size();) {
        if (json[i] != '\\') {
            normalized += json[i++];
            continue;
        }
        if (i + 12 <= json.size() && json[i + 1] == 'u' && json.compare(i + 6, 2, "\\u") == 0) {
            const auto hi = std::stoul(json.substr(i + 2, 4), nullptr, 16);
            const auto lo = std::stoul(json.substr(i + 8, 4), nullptr, 16);
            if (hi >= 0xd800 && hi <= 0xdbff && lo >= 0xdc00 && lo <= 0xdfff) {
                const auto code = 0x10000 + ((hi - 0xd800) << 10) + (lo - 0xdc00);
                normalized += "\\U";
                for (int shift = 28; shift >= 0; shift -= 4)
                    normalized += "0123456789abcdef"[(code >> shift) & 15];
                i += 12;
                continue;
            }
        }
        normalized.append(json, i, 2);
        i += 2;
    }
    return YAML::Load(normalized);
}
}
