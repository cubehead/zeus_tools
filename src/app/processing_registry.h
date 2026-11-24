#pragma once

#include "zeus/text_processor.h"

#include <string>
#include <string_view>
#include <vector>

namespace app::processing {

enum class ActionLabel {
    Format,
    Minify,
    Escape,
    Unescape,
    ToYaml,
    ToXml,
    ToCsv,
    ToToml,
    ToJson,
    Table,
    Decode,
    Inspect,
    UnixTime,
    NumberBinary, NumberDecimal, NumberHex, Swap16, Swap32, Swap64,
    Base64Encode,
    UrlEncode,
    HtmlEncode,
    HexEncode,
    UnicodeEncode,
    Upper,
    Lower,
};

enum class DocumentSyntax {
    Plain,
    Json,
    Xml,
    Yaml,
    Toml,
};

struct ContentDefinition {
    zeus::ContentKind kind = zeus::ContentKind::Text;
    std::string_view label;
    std::string_view compact_label;
    std::string_view export_extension = ".txt";
    DocumentSyntax syntax = DocumentSyntax::Plain;
};

struct ActionDefinition {
    zeus::ProcessingMode mode = zeus::ProcessingMode::Auto;
    zeus::ContentKind input_kind = zeus::ContentKind::Text;
    ActionLabel label = ActionLabel::Format;
    float width = 64.0f;
    bool common = false;
    bool timestamp_candidate = false;
    bool reset_csv_options = false;
    bool integer_candidate = false;
};

struct InputTypeDefinition {
    std::string_view id;
    zeus::ProcessingMode mode = zeus::ProcessingMode::Auto;
    zeus::ContentKind kind = zeus::ContentKind::Text;
};

const std::vector<ActionDefinition>& registered_actions();
const std::vector<InputTypeDefinition>& registered_input_types();
const ContentDefinition& content_definition(zeus::ContentKind kind);
std::string_view action_id(const ActionDefinition& action);

bool action_applies(
    const ActionDefinition& action,
    zeus::ContentKind kind,
    std::string_view input);
const ActionDefinition* find_action(
    std::string_view id,
    zeus::ContentKind kind,
    std::string_view input);
const InputTypeDefinition& find_input_type(std::string_view id);
const InputTypeDefinition& input_type_at(int index);
int input_type_index(std::string_view id);

} // namespace app::processing
