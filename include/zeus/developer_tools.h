#pragma once

#include "zeus/json_formatter.h"

#include <string>
#include <string_view>

namespace zeus {

bool looks_like_integer(std::string_view input);
// Signed magnitude for base conversion; fixed-width two's complement for byte swap.
FormatResult convert_integer(std::string_view input, unsigned base, unsigned swap_bits = 0);

std::string encode_html_entities(const std::string& input);
FormatResult decode_html_entities(const std::string& input);
std::string encode_hex(const std::string& input);
FormatResult decode_hex(const std::string& input);
bool looks_like_hex_encoding(const std::string& input);
bool looks_like_unix_timestamp(std::string_view input);
FormatResult format_unix_timestamp(const std::string& input);

} // namespace zeus
