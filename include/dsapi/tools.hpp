#ifndef DSAPI_TOOLS_HPP__
#define DSAPI_TOOLS_HPP__

#include <vector>

#include "detail/common.hpp"
#include "detail/json_model.hpp"
#include "detail/pimpl.hpp"

namespace dsapi {
inline constexpr HttpMethod WEB_SEARCH_METHOD = HttpMethod::post;
inline constexpr HttpMethod WEB_FETCH_METHOD = HttpMethod::post;
inline constexpr HttpMethod OCR_METHOD = HttpMethod::post;
inline constexpr HttpMethod TTS_METHOD = HttpMethod::post;
inline constexpr HttpMethod ASR_METHOD = HttpMethod::post;
inline constexpr char WEB_SEARCH_PATH[] = "/v1/tools/search";
inline constexpr char WEB_FETCH_PATH[] = "/v1/tools/fetch";
inline constexpr char OCR_PATH[] = "/v1/tools/ocr";
inline constexpr char TTS_PATH[] = "/v1/tools/tts";
inline constexpr char ASR_PATH[] = "/v1/tools/asr";
}  // namespace dsapi

namespace dsapi::web_search {
namespace detail {
class Request;
}

struct Request : private dsapi::detail::Pimpl<detail::Request> {
    Request();
    explicit Request(const Json& src);
    ~Request();
    Request(Request&&) noexcept;
    Request& operator=(Request&&) noexcept;

    std::string& query();
    const std::string& query() const;
    Opt<int64_t>& count();
    const Opt<int64_t>& count() const;
    Opt<Nullable<std::string>>& ori_question();
    const Opt<Nullable<std::string>>& ori_question() const;
    Opt<std::string>& localization();
    const Opt<std::string>& localization() const;
    Opt<bool>& need_content();
    const Opt<bool>& need_content() const;
    Json& extra();
    const Json& extra() const;

    Json to_json() const;
    static Request from_json(const Json& src);

    friend void from_json(const Json& src, Request& dst);
    friend void to_json(Json& dst, const Request& src);
};

struct Result : dsapi::JsonModel<Result> {
    double rerank_score = {};
    std::string title;
    std::string url;
    std::string snippet;
    std::string summary;
    std::string content;
    Nullable<std::string> site_name;
    Nullable<std::string> site_icon;
    Nullable<std::string> date;
    int64_t authority = {};

    friend void from_json(const Json& src, Result& dst);
    friend void to_json(Json& dst, const Result& src);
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

    const std::vector<Result>& results() const;
    const Json& extra() const;

    Json to_json() const;
    static Response from_json(const Json& src);

    friend void from_json(const Json& src, Response& dst);
    friend void to_json(Json& dst, const Response& src);
};

}  // namespace dsapi::web_search

namespace dsapi::web_fetch {
namespace detail {
class Request;
}

struct Request : private dsapi::detail::Pimpl<detail::Request> {
    Request();
    explicit Request(const Json& src);
    ~Request();
    Request(Request&&) noexcept;
    Request& operator=(Request&&) noexcept;

    std::string& url();
    const std::string& url() const;
    Json& extra();
    const Json& extra() const;

    Json to_json() const;
    static Request from_json(const Json& src);

    friend void from_json(const Json& src, Request& dst);
    friend void to_json(Json& dst, const Request& src);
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

    const std::string& title() const;
    const std::string& content() const;
    const Json& extra() const;

    Json to_json() const;
    static Response from_json(const Json& src);

    friend void from_json(const Json& src, Response& dst);
    friend void to_json(Json& dst, const Response& src);
};

}  // namespace dsapi::web_fetch

namespace dsapi::ocr {
struct Page : dsapi::JsonModel<Page> {
    int64_t index = {};
    std::string text;
    std::string finish_reason;

    friend void from_json(const Json& src, Page& dst);
    friend void to_json(Json& dst, const Page& src);
};

struct Usage : dsapi::JsonModel<Usage> {
    int64_t input_tokens = {};
    int64_t output_tokens = {};
    int64_t total_tokens = {};

    friend void from_json(const Json& src, Usage& dst);
    friend void to_json(Json& dst, const Usage& src);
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
    const int64_t& created() const;
    const std::string& purpose() const;
    const int64_t& page_count() const;
    const std::vector<Page>& pages() const;
    const Usage& usage() const;
    const Json& extra() const;

    Json to_json() const;
    static Response from_json(const Json& src);

    friend void from_json(const Json& src, Response& dst);
    friend void to_json(Json& dst, const Response& src);
};

namespace detail {
class Request;
}

struct Request : private dsapi::detail::Pimpl<detail::Request> {
    Request();
    ~Request();
    Request(Request&&) noexcept;
    Request& operator=(Request&&) noexcept;

    UploadFile& file();
    const UploadFile& file() const;
    std::string& purpose();
    const std::string& purpose() const;
};
}  // namespace dsapi::ocr

namespace dsapi::tts {
namespace detail {
class Request;
}

struct Request : private dsapi::detail::Pimpl<detail::Request> {
    Request();
    explicit Request(const Json& src);
    ~Request();
    Request(Request&&) noexcept;
    Request& operator=(Request&&) noexcept;

    std::string& text();
    const std::string& text() const;
    Opt<std::string>& voice_id();
    const Opt<std::string>& voice_id() const;
    Opt<std::string>& format();
    const Opt<std::string>& format() const;
    Opt<bool>& filter_markdown();
    const Opt<bool>& filter_markdown() const;
    Json& extra();
    const Json& extra() const;

    Json to_json() const;
    static Request from_json(const Json& src);

    friend void from_json(const Json& src, Request& dst);
    friend void to_json(Json& dst, const Request& src);
};

enum class AudioFormat { wav, pcm };

namespace detail {
class Response;
}

struct Response : private dsapi::detail::Pimpl<detail::Response> {
    Response(AudioFormat format, std::string audio);
    ~Response();
    Response(Response&&) noexcept;
    Response& operator=(Response&&) noexcept;

    AudioFormat format() const;
    const std::string& audio() const;
};
}  // namespace dsapi::tts

namespace dsapi::asr {
namespace detail {
class Response;
}

struct Response : private dsapi::detail::Pimpl<detail::Response> {
    Response();
    explicit Response(const Json& src);
    ~Response();
    Response(Response&&) noexcept;
    Response& operator=(Response&&) noexcept;

    const std::string& request_id() const;
    const std::string& text() const;
    const int64_t& duration_ms() const;
    const Json& extra() const;

    Json to_json() const;
    static Response from_json(const Json& src);

    friend void from_json(const Json& src, Response& dst);
    friend void to_json(Json& dst, const Response& src);
};

namespace detail {
class Request;
}

struct Request : private dsapi::detail::Pimpl<detail::Request> {
    Request();
    ~Request();
    Request(Request&&) noexcept;
    Request& operator=(Request&&) noexcept;

    UploadFile& file();
    const UploadFile& file() const;
};
}  // namespace dsapi::asr

#endif  // DSAPI_TOOLS_HPP__
