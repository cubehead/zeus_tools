#include "zeus/developer_tools.h"

#include <algorithm>
#include <cstdint>
#include <limits>

namespace zeus {
namespace {
struct Integer {
    std::uint64_t magnitude = 0;
    bool negative = false;
};

bool parse_integer(std::string_view text, Integer& value) {
    const auto whitespace = [](char c) {
        return c == ' ' || c == '\t' || c == '\r' || c == '\n';
    };
    while (!text.empty() && whitespace(text.front())) text.remove_prefix(1);
    while (!text.empty() && whitespace(text.back())) text.remove_suffix(1);
    if (text.empty() || text.size() > 67) return false;
    if (text.front() == '-' || text.front() == '+') {
        value.negative = text.front() == '-';
        text.remove_prefix(1);
    }
    unsigned base = 10;
    if (text.size() >= 2 && text[0] == '0') {
        if (text[1] == 'x' || text[1] == 'X') base = 16;
        if (text[1] == 'b' || text[1] == 'B') base = 2;
        if (base != 10) text.remove_prefix(2);
    }
    if (text.empty()) return false;
    for (char c : text) {
        unsigned digit = c >= '0' && c <= '9' ? static_cast<unsigned>(c - '0')
            : c >= 'a' && c <= 'f' ? static_cast<unsigned>(c - 'a' + 10)
            : c >= 'A' && c <= 'F' ? static_cast<unsigned>(c - 'A' + 10) : 99U;
        if (digit >= base ||
            value.magnitude > (std::numeric_limits<std::uint64_t>::max() - digit) / base)
            return false;
        value.magnitude = value.magnitude * base + digit;
    }
    if (value.negative && value.magnitude > (std::uint64_t{1} << 63)) return false;
    if (value.magnitude == 0) value.negative = false;
    return true;
}

std::string digits(std::uint64_t value, unsigned base, unsigned padding = 0) {
    std::string result;
    do {
        result.push_back("0123456789ABCDEF"[value % base]);
        value /= base;
    } while (value != 0);
    while (result.size() < padding) result.push_back('0');
    std::reverse(result.begin(), result.end());
    return result;
}
}

bool looks_like_integer(std::string_view input) {
    Integer value;
    return parse_integer(input, value);
}

FormatResult convert_integer(std::string_view input, unsigned base, unsigned swap_bits) {
    Integer value;
    if (!parse_integer(input, value))
        return {false, {}, {"INVALID_INTEGER", "Expected a 64-bit integer (decimal, 0x hex or 0b binary)"}};
    if (base != 2 && base != 10 && base != 16)
        return {false, {}, {"INVALID_BASE", "Supported bases: 2, 10, 16"}};
    if (swap_bits != 0) {
        if (swap_bits != 16 && swap_bits != 32 && swap_bits != 64)
            return {false, {}, {"INVALID_WIDTH", "Byte swap requires 16, 32 or 64 bits"}};
        const std::uint64_t mask = std::numeric_limits<std::uint64_t>::max() >> (64 - swap_bits);
        if ((!value.negative && value.magnitude > mask) ||
            (value.negative && value.magnitude > (std::uint64_t{1} << (swap_bits - 1))))
            return {false, {}, {"INTEGER_OVERFLOW", "Integer does not fit the selected byte width"}};
        std::uint64_t source = value.negative ? (0 - value.magnitude) & mask : value.magnitude;
        std::uint64_t swapped = 0;
        for (unsigned i = 0; i < swap_bits / 8; ++i) {
            swapped = (swapped << 8) | (source & 255);
            source >>= 8;
        }
        return {true, "0x" + digits(swapped, 16, swap_bits / 4), {}};
    }
    const std::string prefix = base == 16 ? "0x" : base == 2 ? "0b" : "";
    return {true, (value.negative ? "-" : "") + prefix + digits(value.magnitude, base), {}};
}
} // namespace zeus
