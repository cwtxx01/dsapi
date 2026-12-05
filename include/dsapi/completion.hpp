#ifndef DSAPI_COMPLETION_HPP__
#define DSAPI_COMPLETION_HPP__

#include <vector>

#include "detail/pimpl.hpp"
#include "detail/json_model.hpp"

namespace dsapi {
struct SafetyCheck : dsapi::JsonModel<SafetyCheck> {
    std::string level;

    friend void from_json(const Json& src, SafetyCheck& dst);
    friend void to_json(Json& dst, const SafetyCheck& src);
};

struct Title : dsapi::JsonModel<Title> {
    bool enabled = {};

    friend void from_json(const Json& src, Title& dst);
    friend void to_json(Json& dst, const Title& src);
};

struct StreamOptions : dsapi::JsonModel<StreamOptions> {
    Opt<bool> include_usage;

    friend void from_json(const Json& src, StreamOptions& dst);
    friend void to_json(Json& dst, const StreamOptions& src);
};

struct PromptTokensDetails : dsapi::JsonModel<PromptTokensDetails> {
    Opt<int64_t> cached_tokens;

    friend void from_json(const Json& src, PromptTokensDetails& dst);
    friend void to_json(Json& dst, const PromptTokensDetails& src);
};

struct CompletionTokensDetails
    : dsapi::JsonModel<CompletionTokensDetails> {
    Opt<int64_t> reasoning_tokens;
    Opt<int64_t> safety_tokens;

    friend void from_json(const Json& src, CompletionTokensDetails& dst);
    friend void to_json(Json& dst, const CompletionTokensDetails& src);
};

struct ServerToolUse : dsapi::JsonModel<ServerToolUse> {
    Opt<int64_t> web_search_requests;
    Opt<int64_t> web_fetch_requests;
    Opt<int64_t> tool_search;
    Opt<int64_t> tool_fetch;
    Opt<int64_t> tool_image_search;

    friend void from_json(const Json& src, ServerToolUse& dst);
    friend void to_json(Json& dst, const ServerToolUse& src);
};

struct CompletionUsage : dsapi::JsonModel<CompletionUsage> {
    int64_t prompt_tokens = {};
    int64_t completion_tokens = {};
    int64_t total_tokens = {};
    Opt<Nullable<PromptTokensDetails>> prompt_tokens_details;
    Opt<int64_t> prompt_cache_hit_tokens;
    Opt<int64_t> prompt_cache_miss_tokens;
    Opt<Nullable<CompletionTokensDetails>> completion_tokens_details;
    Opt<Nullable<ServerToolUse>> server_tool_use;

    friend void from_json(const Json& src, CompletionUsage& dst);
    friend void to_json(Json& dst, const CompletionUsage& src);
};

struct ErrorInfo : dsapi::JsonModel<ErrorInfo> {
    std::string message;
    Opt<std::string> type;
    Opt<Json> code;
    Opt<Json> param;

    friend void from_json(const Json& src, ErrorInfo& dst);
    friend void to_json(Json& dst, const ErrorInfo& src);
};

namespace detail {
class ErrorResponse;
}

struct ErrorResponse : private dsapi::detail::Pimpl<detail::ErrorResponse> {
    ErrorResponse();
    explicit ErrorResponse(const Json& src);
    ~ErrorResponse();
    ErrorResponse(ErrorResponse&&) noexcept;
    ErrorResponse& operator=(ErrorResponse&&) noexcept;

    const ErrorInfo& error() const;
    const Json& extra() const;

    Json to_json() const;
    static ErrorResponse from_json(const Json& src);

    friend void from_json(const Json& src, ErrorResponse& dst);
    friend void to_json(Json& dst, const ErrorResponse& src);
};

}  // namespace dsapi

#endif  // DSAPI_COMPLETION_HPP__
