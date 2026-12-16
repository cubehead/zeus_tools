#include "zeus/xml_formatter.h"
#include "zeus/processing_limits.h"
#include <unordered_set>
#include <string_view>
#include <stdexcept>

#include <pugixml.hpp>

#include <algorithm>
#include <charconv>
#include <string>

namespace zeus {
namespace {

bool valid_reference(std::string_view name) {
    if (name == "amp" || name == "lt" || name == "gt" || name == "quot" || name == "apos") return true;
    if (name.size() < 2 || name.front() != '#') return false;
    const bool hex = name[1] == 'x';
    name.remove_prefix(hex ? 2 : 1);
    unsigned cp = 0;
    const auto end = name.data() + name.size();
    const auto parsed = std::from_chars(name.data(), end, cp, hex ? 16 : 10);
    return parsed.ec == std::errc{} && parsed.ptr == end &&
        (cp == 9 || cp == 10 || cp == 13 || (cp >= 32 && cp <= 0xd7ff) ||
         (cp >= 0xe000 && cp <= 0xfffd) || (cp >= 0x10000 && cp <= 0x10ffff));
}

void append_escaped(std::string& output, const char* value, bool attribute) {
    for (const unsigned char ch : std::string(value)) {
        switch (ch) {
        case '\r': output += "&#13;"; break;
        case '\n': output += attribute ? "&#10;" : "\n"; break;
        case '\t': output += attribute ? "&#9;" : "\t"; break;
        case '&': output += "&amp;"; break;
        case '<': output += "&lt;"; break;
        case '>': output += "&gt;"; break;
        case '"': output += attribute ? "&quot;" : "\""; break;
        default: output.push_back(static_cast<char>(ch)); break;
        }
    }
}

void indent(std::string& output, int depth, int width) {
    output.append(static_cast<std::size_t>(std::max(0, depth * width)), ' ');
}

bool has_mixed_text(const pugi::xml_node& node) {
    for (const auto& child : node.children()) {
        if (child.type() == pugi::node_pcdata || child.type() == pugi::node_cdata) return true;
    }
    return false;
}

void serialize_node(const pugi::xml_node& node, std::string& output,
                    int depth, int width, bool pretty) {
    if (output.size() > max_formatted_bytes) throw std::length_error("XML output limit");
    switch (node.type()) {
    case pugi::node_declaration:
        output += "<?";
        output += node.name()[0] == '\0' ? "xml" : node.name();
        for (const auto& attribute : node.attributes()) {
            output.push_back(' ');
            output += attribute.name();
            output += "=\"";
            append_escaped(output, attribute.value(), true);
            output.push_back('"');
        }
        output += "?>";
        break;
    case pugi::node_element: {
        output.push_back('<');
        output += node.name();
        for (const auto& attribute : node.attributes()) {
            output.push_back(' ');
            output += attribute.name();
            output += "=\"";
            append_escaped(output, attribute.value(), true);
            output.push_back('"');
        }
        if (!node.first_child()) {
            output += " />";
            break;
        }
        output.push_back('>');
        const bool mixed = has_mixed_text(node) ||
            std::string_view(node.attribute("xml:space").value()) == "preserve";
        if (pretty && !mixed) output.push_back('\n');
        for (auto child = node.first_child(); child; child = child.next_sibling()) {
            if (pretty && !mixed) indent(output, depth + 1, width);
            serialize_node(child, output, depth + 1, width, pretty && !mixed);
            if (pretty && !mixed) output.push_back('\n');
        }
        if (pretty && !mixed) indent(output, depth, width);
        output += "</";
        output += node.name();
        output.push_back('>');
        break;
    }
    case pugi::node_pcdata:
        append_escaped(output, node.value(), false);
        break;
    case pugi::node_cdata:
        output += "<![CDATA[";
        output += node.value();
        output += "]]>";
        break;
    case pugi::node_comment:
        output += "<!--";
        output += node.value();
        output += "-->";
        break;
    case pugi::node_pi:
        output += "<?";
        output += node.name();
        if (node.value()[0] != '\0') {
            output.push_back(' ');
            output += node.value();
        }
        output += "?>";
        break;
    default:
        break;
    }
}

ParseIssue issue_at(const std::string& input, const char* code, const std::string& message,
                    std::size_t offset) {
    ParseIssue issue;
    issue.code = code;
    issue.message = message;
    issue.offset = std::min(offset, input.size());
    for (std::size_t i = 0; i < issue.offset; ++i) {
        if (input[i] == '\n') {
            ++issue.line;
            issue.column = 1;
        } else {
            ++issue.column;
        }
    }
    return issue;
}

} // namespace

FormatResult format_xml(const std::string& input, int indent_width) {
    // pugixml deliberately tolerates unknown entities. Check references before
    // expansion, skipping regions where XML treats ampersands as literal data.
    const std::string_view source(input);
    if (const auto nul = source.find('\0'); nul != source.npos)
        return {false, {}, issue_at(input, "INVALID_XML", "NUL in XML", nul)};
    for (std::size_t i = 0; i < source.size();) {
        if (source[i] == '<') {
            std::string_view end;
            std::size_t prefix = 0;
            if (source.substr(i, 4) == "<!--") { prefix = 4; end = "-->"; }
            else if (source.substr(i, 9) == "<![CDATA[") { prefix = 9; end = "]]>"; }
            else if (source.substr(i, 2) == "<?") { prefix = 2; end = "?>"; }
            else if (source.substr(i, 2) == "<!")
                return {false, {}, issue_at(input, "XML_UNSAFE_DECLARATION",
                    "DOCTYPE and ENTITY declarations are disabled", i)};
            if (prefix) {
                const auto close = source.find(end, i + prefix);
                if (close == source.npos) return {false, {}, issue_at(input, "INVALID_XML", "Unclosed markup", i)};
                i = close + end.size();
                continue;
            }
        } else if (source[i] == '&') {
            const auto close = source.find(';', i + 1);
            if (close == source.npos || !valid_reference(source.substr(i + 1, close - i - 1)))
                return {false, {}, issue_at(input, "XML_REFERENCE", "Invalid XML reference", i)};
            i = close;
        }
        ++i;
    }

    pugi::xml_document document;
    const unsigned int flags = pugi::parse_default | pugi::parse_comments |
                               pugi::parse_pi | pugi::parse_declaration |
                               pugi::parse_fragment | pugi::parse_ws_pcdata;
    const pugi::xml_parse_result parsed = document.load_buffer(
        input.data(), input.size(), flags, pugi::encoding_utf8);
    if (!parsed) {
        const std::size_t offset = parsed.offset < 0 ? 0 : static_cast<std::size_t>(parsed.offset);
        return {false, {}, issue_at(input, "INVALID_XML", parsed.description(), offset)};
    }

    std::size_t root_count = 0;
    for (const auto& child : document.children()) {
        if (child.type() == pugi::node_element) ++root_count;
        if (child.type() == pugi::node_cdata ||
            (child.type() == pugi::node_pcdata &&
             std::string_view(child.value()).find_first_not_of(" \t\r\n") != std::string_view::npos))
            return {false, {}, issue_at(input, "INVALID_XML_ROOT", "Text outside XML root",
                static_cast<std::size_t>(child.offset_debug()))};
    }
    if (root_count != 1) {
        return {false, {}, issue_at(input, "INVALID_XML_ROOT",
            "XML must contain exactly one root element", 0)};
    }

    std::size_t count = 0, depth = 1;
    for (auto node = document.first_child(); node;) {
        if (depth > 128 || ++count > 500000)
            return {false, {}, issue_at(input, "XML_LIMIT", "XML exceeds depth or node limit", 0)};
        std::unordered_set<std::string_view> attributes;
        for (auto attr : node.attributes()) {
            if (!attributes.insert(attr.name()).second)
                return {false, {}, issue_at(input, "XML_DUPLICATE_ATTRIBUTE",
                    "Duplicate XML attribute", static_cast<std::size_t>(node.offset_debug()))};
        }
        if (node.first_child()) {
            node = node.first_child();
            ++depth;
        } else {
            while (node && !node.next_sibling()) {
                node = node.parent();
                if (depth) --depth;
            }
            if (node) node = node.next_sibling();
        }
    }
    FormatResult result;
    result.ok = true;
    bool first = true;
    for (const auto& child : document.children()) {
        if (child.type() != pugi::node_declaration && child.type() != pugi::node_element &&
            child.type() != pugi::node_comment && child.type() != pugi::node_pi) continue;
        if (!first) result.value.push_back('\n');
        try {
            serialize_node(child, result.value, 0, std::clamp(indent_width, 0, 8), true);
        } catch (const std::length_error&) {
            return {false, {}, issue_at(input, "XML_OUTPUT_LIMIT", "Formatted XML exceeds 64 MiB", 0)};
        }
        if (result.value.size() > max_formatted_bytes)
            return {false, {}, issue_at(input, "XML_OUTPUT_LIMIT", "Formatted XML exceeds 64 MiB", 0)};
        first = false;
    }
    return result;
}

} // namespace zeus
