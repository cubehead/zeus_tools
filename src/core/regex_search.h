#pragma once
#include "zeus/processing_limits.h"
#define PCRE2_CODE_UNIT_WIDTH 8
#include <pcre2.h>
#include <chrono>
#include <memory>
#include <string>

namespace zeus {
// A single search budget spans the whole document, including all CSV cells.
class RegexSearch {
    using Clock = std::chrono::steady_clock;
    SearchOptions options_;
    std::string* error_;
    Clock::time_point deadline_ = Clock::now() + std::chrono::seconds(1);
    std::unique_ptr<pcre2_code, decltype(&pcre2_code_free)> code_{nullptr, pcre2_code_free};
    std::unique_ptr<pcre2_match_data, decltype(&pcre2_match_data_free)> data_{nullptr, pcre2_match_data_free};
    std::unique_ptr<pcre2_match_context, decltype(&pcre2_match_context_free)> context_{nullptr, pcre2_match_context_free};
    unsigned calls_ = 0;

    bool expired() const {
        return Clock::now() >= deadline_ || (options_.canceled && options_.canceled());
    }
    static int check(pcre2_callout_block*, void* opaque) {
        auto& self = *static_cast<RegexSearch*>(opaque);
        return (++self.calls_ % 256 == 0 && self.expired()) ? PCRE2_ERROR_CALLOUT : 0;
    }
    bool fail(const char* message) {
        if (error_) *error_ = message;
        return false;
    }
public:
    RegexSearch(const std::string& pattern, bool sensitive, SearchOptions options, std::string* error)
        : options_(options), error_(error) {
        if (pattern.size() > 4096) { fail("Regex pattern exceeds 4096 bytes"); return; }
        int reason = 0;
        PCRE2_SIZE pos = 0;
        code_.reset(pcre2_compile(reinterpret_cast<PCRE2_SPTR>(pattern.data()), pattern.size(),
            PCRE2_UTF | PCRE2_UCP | PCRE2_AUTO_CALLOUT | PCRE2_NEVER_BACKSLASH_C |
            (sensitive ? 0 : PCRE2_CASELESS), &reason, &pos, nullptr));
        if (!code_) {
            PCRE2_UCHAR message[256]{};
            pcre2_get_error_message(reason, message, sizeof(message));
            fail(reinterpret_cast<const char*>(message));
            return;
        }
        context_.reset(pcre2_match_context_create(nullptr));
        data_.reset(pcre2_match_data_create_from_pattern(code_.get(), nullptr));
        if (!context_ || !data_) { fail("Regex allocation failed"); return; }
        pcre2_set_match_limit(context_.get(), 1000000);
        pcre2_set_depth_limit(context_.get(), 1000);
        pcre2_set_heap_limit(context_.get(), 8192);
        pcre2_set_callout(context_.get(), check, this);
    }

    template<class Append>
    bool scan(const std::string& text, Append append) {
        if (!context_ || !data_) return false;
        std::size_t begin = 0;
        while (begin <= text.size()) {
            if (expired()) return fail("Regex search canceled or timed out");
            const int rc = pcre2_match(code_.get(), reinterpret_cast<PCRE2_SPTR>(text.data()),
                text.size(), begin, begin ? PCRE2_NO_UTF_CHECK : 0, data_.get(), context_.get());
            if (rc == PCRE2_ERROR_NOMATCH) return true;
            if (rc < 0) return fail("Regex search exceeded limits or encountered invalid text");
            const auto* match = pcre2_get_ovector_pointer(data_.get());
            if (match[1] > match[0]) {
                if (!append(match[0], match[1] - match[0])) return false;
                begin = match[1];
            } else {
                begin = match[1] + 1;
                while (begin < text.size() && (static_cast<unsigned char>(text[begin]) & 0xc0) == 0x80) ++begin;
            }
        }
        return true;
    }
};
}
