#pragma once

#include <cstddef>
#include <memory>
#include <string>

namespace zeus {

enum class ProcessingMode {
    Auto,
    Json,
    JsonMinify,
    JsonEscape,
    JsonUnescape,
    JsonToYaml,
    JsonToXml,
    JsonToCsv,
    MongoShell,
    Xml,
    XmlToJson,
    Yaml,
    YamlToJson,
    Toml,
    TomlToJson,
    JsonToToml,
    Ini,
    IniToJson,
    Base64,
    Base64Encode,
    UrlDecode,
    UrlEncode,
    DecodeOneLayer,
    Csv,
    Text,
    Upper,
    Lower,
    HtmlEntityDecode,
    HtmlEntityEncode,
    HexDecode,
    HexEncode,
    UnicodeDecode,
    UnicodeEncode,
    Timestamp,
    NumberBinary,
    NumberDecimal,
    NumberHex,
    Swap16,
    Swap32,
    Swap64,
    Count,
};

enum class ContentKind {
    Empty,
    Json,
    Xml,
    Yaml,
    Toml,
    Ini,
    MongoShell,
    Jwt,
    JsonEscaped,
    Base64,
    UrlEncoded,
    HtmlEntity,
    HexEncoded,
    UnicodeEscaped,
    Csv,
    Text,
    Number,
    Count,
};

struct ProcessResult {
    bool ok = true;
    // `detected` describes the source/input; `output_kind` describes `value`.
    ContentKind detected = ContentKind::Text;
    ContentKind output_kind = ContentKind::Text;
    std::string label = "Text";
    std::string value;
    // Present only when a decoder produced a known binary format or
    // non-displayable bytes. `value` remains a safe text summary.
    std::shared_ptr<const std::string> binary_data;
    std::string binary_extension;
    // Set only for verified PNG/JPEG bytes decoded from a Base64 Data URL.
    // Desktop views may render this in memory without writing a temporary file.
    bool can_preview_image = false;
    std::string error_code;
    std::string error_message;
    std::size_t error_line = 0;
    std::size_t error_column = 0;
    bool decoded = false;
};

ProcessResult process_text(const std::string& input, ProcessingMode mode = ProcessingMode::Auto);
const char* processing_mode_id(ProcessingMode mode);
const char* content_kind_name(ContentKind kind);

} // namespace zeus
