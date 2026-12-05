#ifndef DSAPI_FIM_HPP__
#define DSAPI_FIM_HPP__

#include <vector>

#include "completion.hpp"
#include "detail/pimpl.hpp"

namespace dsapi {
inline constexpr HttpMethod FIM_METHOD = HttpMethod::post;
inline constexpr char FIM_PATH[] = "/beta/completions";
}  // namespace dsapi

namespace dsapi::fim {
namespace detail {
class Request;
}

struct Request : private dsapi::detail::Pimpl<detail::Request> {
    Request();
    explicit Request(const Json& src);
    ~Request();
    Request(Request&&) noexcept;
    Request& operator=(Request&&) noexcept;

    std::string& model();
    const std::string& model() const;
    std::string& prompt();
    const std::string& prompt() const;
    Opt<Nullable<bool>>& echo();
    const Opt<Nullable<bool>>& echo() const;
    Opt<Nullable<int64_t>>& logprobs();
    const Opt<Nullable<int64_t>>& logprobs() const;
    Opt<Nullable<int64_t>>& max_tokens();
    const Opt<Nullable<int64_t>>& max_tokens() const;
    Opt<Json>& stop();
    const Opt<Json>& stop() const;
    Opt<Nullable<bool>>& stream();
    const Opt<Nullable<bool>>& stream() const;
    Opt<Nullable<StreamOptions>>& stream_options();
    const Opt<Nullable<StreamOptions>>& stream_options() const;
    Opt<Nullable<std::string>>& suffix();
    const Opt<Nullable<std::string>>& suffix() const;
    Opt<Nullable<double>>& temperature();
    const Opt<Nullable<double>>& temperature() const;
    Opt<Nullable<double>>& top_p();
    const Opt<Nullable<double>>& top_p() const;
    Opt<Json>& frequency_penalty();
    const Opt<Json>& frequency_penalty() const;
    Opt<Json>& presence_penalty();
    const Opt<Json>& presence_penalty() const;
    Json& extra();
    const Json& extra() const;

    Json to_json() const;
    static Request from_json(const Json& src);

    friend void from_json(const Json& src, Request& dst);
    friend void to_json(Json& dst, const Request& src);
};

struct Logprobs : dsapi::JsonModel<Logprobs> {
    Opt<std::vector<int64_t>> text_offset;
    Opt<std::vector<Nullable<double>>> token_logprobs;
    Opt<std::vector<std::string>> tokens;
    Opt<std::vector<Json>> top_logprobs;

    friend void from_json(const Json& src, Logprobs& dst);
    friend void to_json(Json& dst, const Logprobs& src);
};

struct Choice : dsapi::JsonModel<Choice> {
    std::string text;
    int64_t index = {};
    Nullable<std::string> finish_reason;
    Opt<Nullable<Logprobs>> logprobs;

    friend void from_json(const Json& src, Choice& dst);
    friend void to_json(Json& dst, const Choice& src);
};

namespace detail {
class Response;
}

struct Response : private dsapi::detail::Pimpl<detail::Response> {
    Response();
    explicit Response(const Json& src);
    ~Response();
    Response(Response&&) noexcept;
    Response& operator=(Response&&) noexcept;

    const std::string& id() const;
    const std::string& object() const;
    const std::string& model() const;
    const int64_t& created() const;
    const std::vector<Choice>& choices() const;
    const Opt<Nullable<std::string>>& system_fingerprint() const;
    const Opt<Nullable<CompletionUsage>>& usage() const;
    const Json& extra() const;

    Json to_json() const;
    static Response from_json(const Json& src);

    friend void from_json(const Json& src, Response& dst);
    friend void to_json(Json& dst, const Response& src);
};

}  // namespace dsapi::fim

#endif  // DSAPI_FIM_HPP__
