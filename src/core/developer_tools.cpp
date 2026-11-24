#include "zeus/developer_tools.h"

#include <algorithm>
#include <charconv>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string_view>

namespace zeus {
namespace {

ParseIssue issue(const char* code, const char* message, std::size_t offset = 0) {
    ParseIssue value;
    value.code = code;
    value.message = message;
    value.offset = offset;
    value.line = 1;
    value.column = offset + 1;
    return value;
}

void append_utf8(std::string& output, std::uint32_t codepoint) {
    if (codepoint <= 0x7FU) {
        output.push_back(static_cast<char>(codepoint));
    } else if (codepoint <= 0x7FFU) {
        output.push_back(static_cast<char>(0xC0U | (codepoint >> 6U)));
        output.push_back(static_cast<char>(0x80U | (codepoint & 0x3FU)));
    } else if (codepoint <= 0xFFFFU) {
        output.push_back(static_cast<char>(0xE0U | (codepoint >> 12U)));
        output.push_back(static_cast<char>(0x80U | ((codepoint >> 6U) & 0x3FU)));
        output.push_back(static_cast<char>(0x80U | (codepoint & 0x3FU)));
    } else {
        output.push_back(static_cast<char>(0xF0U | (codepoint >> 18U)));
        output.push_back(static_cast<char>(0x80U | ((codepoint >> 12U) & 0x3FU)));
        output.push_back(static_cast<char>(0x80U | ((codepoint >> 6U) & 0x3FU)));
        output.push_back(static_cast<char>(0x80U | (codepoint & 0x3FU)));
    }
}

int hex_digit(unsigned char ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    return -1;
}

std::string trim_ascii(const std::string& input) {
    const auto first = std::find_if_not(input.begin(), input.end(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    });
    const auto last = std::find_if_not(input.rbegin(), input.rend(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    }).base();
    return first < last ? std::string(first, last) : std::string{};
}

struct ParsedTimestamp {
    std::int64_t raw = 0;
    std::int64_t scale = 1;
    int precision = 3;
    const char* unit = "s";
    bool explicit_unit = false;
};

bool parse_timestamp(std::string_view input, ParsedTimestamp& parsed) {
    while (!input.empty() && std::isspace(static_cast<unsigned char>(input.front())))
        input.remove_prefix(1);
    while (!input.empty() && std::isspace(static_cast<unsigned char>(input.back())))
        input.remove_suffix(1);
    if (input.empty() || input.size() > 32) return false;
    for (const auto unit : {"ns", "us", "ms", "s"}) {
        const std::string_view suffix(unit);
        if (input.size() >= suffix.size() && input.substr(input.size() - suffix.size()) == suffix) {
            parsed.explicit_unit = true;
            parsed.unit = unit;
            parsed.scale = suffix == "ns" ? 1000000000 : suffix == "us" ? 1000000 :
                           suffix == "ms" ? 1000 : 1;
            parsed.precision = suffix == "ns" ? 9 : suffix == "us" ? 6 : 3;
            input.remove_suffix(suffix.size());
            while (!input.empty() && std::isspace(static_cast<unsigned char>(input.back())))
                input.remove_suffix(1);
            break;
        }
    }
    if (input.empty()) return false;
    if (input.front() == '+') {
        input.remove_prefix(1);
        if (input.empty() || input.front() == '-') return false;
    }
    const auto digits = !input.empty() && input.front() == '-' ? input.substr(1) : input;
    if (digits.empty() || !std::all_of(digits.begin(), digits.end(),
        [](char ch) { return ch >= '0' && ch <= '9'; })) return false;
    const auto converted = std::from_chars(input.data(), input.data() + input.size(), parsed.raw);
    if (converted.ec != std::errc{} || converted.ptr != input.data() + input.size()) return false;
    if (!parsed.explicit_unit) {
        if (digits.size() <= 10) { parsed.scale = 1; parsed.unit = "s"; }
        else if (digits.size() == 13) { parsed.scale = 1000; parsed.unit = "ms"; }
        else if (digits.size() == 16) { parsed.scale = 1000000; parsed.unit = "us"; parsed.precision = 6; }
        else if (digits.size() == 19) { parsed.scale = 1000000000; parsed.unit = "ns"; parsed.precision = 9; }
        else return false;
    }
    const auto seconds = parsed.raw / parsed.scale - (parsed.raw % parsed.scale < 0 ? 1 : 0);
    return seconds >= -62135596800LL && seconds <= 253402300799LL;
}

bool safe_gmtime(std::time_t value, std::tm& output) {
#if defined(_WIN32)
    return gmtime_s(&output, &value) == 0;
#else
    return gmtime_r(&value, &output) != nullptr;
#endif
}

bool safe_localtime(std::time_t value, std::tm& output) {
#if defined(_WIN32)
    return localtime_s(&output, &value) == 0;
#else
    return localtime_r(&value, &output) != nullptr;
#endif
}

} // namespace

std::string encode_html_entities(const std::string& input) {
    std::string output;
    output.reserve(input.size());
    for (const char ch : input) {
        switch (ch) {
        case '&': output += "&amp;"; break;
        case '<': output += "&lt;"; break;
        case '>': output += "&gt;"; break;
        case '"': output += "&quot;"; break;
        case '\'': output += "&#39;"; break;
        default: output.push_back(ch); break;
        }
    }
    return output;
}

FormatResult decode_html_entities(const std::string& input) {
    std::string output;
    output.reserve(input.size());
    bool decoded_any = false;
    for (std::size_t index = 0; index < input.size();) {
        if (input[index] != '&') {
            output.push_back(input[index++]);
            continue;
        }
        const std::size_t end = input.find(';', index + 1);
        if (end == std::string::npos || end - index > 12) {
            return {false, {}, issue("INVALID_HTML_ENTITY", "Invalid or unfinished HTML entity", index)};
        }
        const std::string entity = input.substr(index + 1, end - index - 1);
        if (entity == "amp") output.push_back('&');
        else if (entity == "lt") output.push_back('<');
        else if (entity == "gt") output.push_back('>');
        else if (entity == "quot") output.push_back('"');
        else if (entity == "apos" || entity == "#39") output.push_back('\'');
        else if (!entity.empty() && entity.front() == '#') {
            const bool hexadecimal = entity.size() > 2 &&
                (entity[1] == 'x' || entity[1] == 'X');
            const std::size_t digits_start = hexadecimal ? 2 : 1;
            if (digits_start >= entity.size()) {
                return {false, {}, issue("INVALID_HTML_ENTITY", "HTML numeric entity has no digits", index)};
            }
            std::uint32_t codepoint = 0;
            for (std::size_t digit_index = digits_start; digit_index < entity.size(); ++digit_index) {
                const int digit = hexadecimal
                    ? hex_digit(static_cast<unsigned char>(entity[digit_index]))
                    : (std::isdigit(static_cast<unsigned char>(entity[digit_index]))
                        ? entity[digit_index] - '0' : -1);
                if (digit < 0) {
                    return {false, {}, issue("INVALID_HTML_ENTITY", "HTML numeric entity contains invalid digits", index)};
                }
                const std::uint32_t base = hexadecimal ? 16U : 10U;
                if (codepoint > (0x10FFFFU - static_cast<std::uint32_t>(digit)) / base) {
                    return {false, {}, issue("INVALID_HTML_ENTITY", "HTML entity code point is out of range", index)};
                }
                codepoint = codepoint * base + static_cast<std::uint32_t>(digit);
            }
            if (codepoint == 0 || codepoint > 0x10FFFFU ||
                (codepoint >= 0xD800U && codepoint <= 0xDFFFU)) {
                return {false, {}, issue("INVALID_HTML_ENTITY", "HTML entity code point is not valid Unicode", index)};
            }
            append_utf8(output, codepoint);
        } else {
            return {false, {}, issue("UNSUPPORTED_HTML_ENTITY", "Unsupported named HTML entity", index)};
        }
        decoded_any = true;
        index = end + 1;
    }
    if (!decoded_any) {
        return {false, {}, issue("NO_HTML_ENTITY", "Input does not contain a supported HTML entity")};
    }
    return {true, std::move(output), {}};
}

std::string encode_hex(const std::string& input) {
    constexpr char digits[] = "0123456789abcdef";
    std::string output;
    output.reserve(input.size() * 2);
    for (const unsigned char ch : input) {
        output.push_back(digits[ch >> 4U]);
        output.push_back(digits[ch & 0x0FU]);
    }
    return output;
}

FormatResult decode_hex(const std::string& input) {
    std::string digits;
    digits.reserve(input.size());
    std::size_t index = 0;
    while (index < input.size() && std::isspace(static_cast<unsigned char>(input[index]))) ++index;
    if (index + 1 < input.size() && input[index] == '0' &&
        (input[index + 1] == 'x' || input[index + 1] == 'X')) index += 2;
    for (; index < input.size(); ++index) {
        const unsigned char ch = static_cast<unsigned char>(input[index]);
        if (std::isspace(ch) || ch == ':' || ch == '-') continue;
        if (hex_digit(ch) < 0) {
            return {false, {}, issue("INVALID_HEX", "Hex input contains a non-hexadecimal character", index)};
        }
        digits.push_back(static_cast<char>(ch));
    }
    if (digits.empty() || digits.size() % 2 != 0) {
        return {false, {}, issue("INVALID_HEX_LENGTH", "Hex input must contain a whole number of bytes")};
    }
    std::string output;
    output.reserve(digits.size() / 2);
    for (std::size_t offset = 0; offset < digits.size(); offset += 2) {
        output.push_back(static_cast<char>(
            (hex_digit(static_cast<unsigned char>(digits[offset])) << 4) |
            hex_digit(static_cast<unsigned char>(digits[offset + 1]))));
    }
    return {true, std::move(output), {}};
}

bool looks_like_hex_encoding(const std::string& input) {
    const std::string trimmed = trim_ascii(input);
    if (trimmed.size() < 4) return false;
    const bool explicit_prefix = trimmed.size() > 2 && trimmed[0] == '0' &&
        (trimmed[1] == 'x' || trimmed[1] == 'X');
    const bool explicit_separator = trimmed.find_first_of(" :-") != std::string::npos;
    if (!explicit_prefix && !explicit_separator) return false;
    return decode_hex(trimmed).ok;
}

bool looks_like_unix_timestamp(std::string_view input) {
    ParsedTimestamp parsed;
    return parse_timestamp(input, parsed);
}

FormatResult format_unix_timestamp(const std::string& input) {
    ParsedTimestamp parsed;
    if (!parse_timestamp(input, parsed)) {
        return {false, {}, issue("INVALID_TIMESTAMP", "Invalid or ambiguous timestamp; specify s, ms, us or ns")};
    }
    std::int64_t seconds = parsed.raw / parsed.scale;
    std::int64_t fraction = parsed.raw % parsed.scale;
    if (fraction < 0) { --seconds; fraction += parsed.scale; }
    if (parsed.scale == 1) fraction = 0;
    const auto time = static_cast<std::time_t>(seconds);
    std::tm utc{};
    std::tm local{};
    // Gregorian calendars repeat every 400 years. Normalize for Windows CRT,
    // which does not accept negative Unix times, then restore the calendar year.
    constexpr std::int64_t cycle = 146097LL * 86400;
    std::int64_t normalized = seconds;
    int year_adjustment = 0;
    while (normalized < 0) { normalized += cycle; year_adjustment -= 400; }
    while (normalized >= cycle) { normalized -= cycle; year_adjustment += 400; }
    if (!safe_gmtime(static_cast<std::time_t>(normalized), utc)) {
        return {false, {}, issue("TIMESTAMP_RANGE", "Timestamp is outside the supported calendar range")};
    }
    utc.tm_year += year_adjustment;
    const bool has_local = safe_localtime(time, local);
    std::ostringstream output;
    output << "Input unit: " << parsed.unit
           << (parsed.explicit_unit ? " (explicit)" : " (inferred)") << '\n'
           << "Unix seconds: " << seconds << '\n';
    if (parsed.scale <= 1000) {
        output << "Unix milliseconds: " << seconds * 1000 +
            (parsed.scale == 1000 ? fraction : 0) << '\n';
    }
    output << "UTC: " << std::put_time(&utc, "%Y-%m-%dT%H:%M:%S") << '.'
           << std::setw(parsed.precision) << std::setfill('0') << fraction << "Z\n";
    if (has_local) {
        output << "Local: " << std::put_time(&local, "%Y-%m-%d %H:%M:%S") << '.'
               << std::setw(parsed.precision) << std::setfill('0') << fraction
               << ' ' << std::put_time(&local, "%z (%Z)");
    } else {
        output << "Local: unavailable for this date on this platform";
    }
    return {true, output.str(), {}};
}

} // namespace zeus
