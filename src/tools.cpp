#include "dsapi/tools.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi::web_search {
DSAPI_JSON(Result, DSAPI_FIELD(rerank_score), DSAPI_FIELD(title),
           DSAPI_FIELD(url), DSAPI_FIELD(snippet), DSAPI_FIELD(summary),
           DSAPI_FIELD(content), DSAPI_FIELD(site_name), DSAPI_FIELD(site_icon),
           DSAPI_FIELD(date), DSAPI_FIELD(authority))

namespace detail {
class Request : public dsapi::JsonModel<Request> {
public:
    std::string query;
    Opt<int64_t> count;
    Opt<Nullable<std::string>> ori_question;
    Opt<std::string> localization;
    Opt<bool> need_content;
};

DSAPI_JSON(Request, DSAPI_FIELD(query), DSAPI_FIELD(count),
           DSAPI_FIELD(ori_question), DSAPI_FIELD(localization),
           DSAPI_FIELD(need_content))
}  // namespace detail

DSAPI_PIMPL_JSON(Request)
DSAPI_PIMPL_ACCESS(Request, std::string, query)
DSAPI_PIMPL_ACCESS(Request, Opt<int64_t>, count)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<std::string>>, ori_question)
DSAPI_PIMPL_ACCESS(Request, Opt<std::string>, localization)
DSAPI_PIMPL_ACCESS(Request, Opt<bool>, need_content)
DSAPI_PIMPL_ACCESS(Request, Json, extra)

namespace detail {
class Response : public dsapi::JsonModel<Response> {
public:
    std::vector<Result> results;
};

DSAPI_JSON(Response, DSAPI_FIELD(results))
}  // namespace detail

DSAPI_PIMPL_JSON(Response)
DSAPI_PIMPL_GET(Response, std::vector<Result>, results)
DSAPI_PIMPL_GET(Response, Json, extra)

}  // namespace dsapi::web_search

namespace dsapi::web_fetch {

namespace detail {
class Request : public dsapi::JsonModel<Request> {
public:
    std::string url;
};

DSAPI_JSON(Request, DSAPI_FIELD(url))
}  // namespace detail

DSAPI_PIMPL_JSON(Request)
DSAPI_PIMPL_ACCESS(Request, std::string, url)
DSAPI_PIMPL_ACCESS(Request, Json, extra)

namespace detail {
class Response : public dsapi::JsonModel<Response> {
public:
    std::string title;
    std::string content;
};

DSAPI_JSON(Response, DSAPI_FIELD(title), DSAPI_FIELD(content))
}  // namespace detail

DSAPI_PIMPL_JSON(Response)
DSAPI_PIMPL_GET(Response, std::string, title)
DSAPI_PIMPL_GET(Response, std::string, content)
DSAPI_PIMPL_GET(Response, Json, extra)

}  // namespace dsapi::web_fetch

namespace dsapi::ocr {
namespace detail {
class Request {
public:
    UploadFile file;
    std::string purpose;
};
}  // namespace detail

DSAPI_PIMPL_LIFETIME(Request)
DSAPI_PIMPL_ACCESS(Request, UploadFile, file)
DSAPI_PIMPL_ACCESS(Request, std::string, purpose)

DSAPI_JSON(Page, DSAPI_FIELD(index), DSAPI_FIELD(text),
           DSAPI_FIELD(finish_reason))
DSAPI_JSON(Usage, DSAPI_FIELD(input_tokens), DSAPI_FIELD(output_tokens),
           DSAPI_FIELD(total_tokens))

namespace detail {
class Response : public dsapi::JsonModel<Response> {
public:
    std::string id;
    std::string object;
    int64_t created = {};
    std::string purpose;
    int64_t page_count = {};
    std::vector<Page> pages;
    Usage usage;
};

DSAPI_JSON(Response, DSAPI_FIELD(id), DSAPI_FIELD(object), DSAPI_FIELD(created),
           DSAPI_FIELD(purpose), DSAPI_FIELD(page_count), DSAPI_FIELD(pages),
           DSAPI_FIELD(usage))
}  // namespace detail

DSAPI_PIMPL_JSON(Response)
DSAPI_PIMPL_GET(Response, std::string, id)
DSAPI_PIMPL_GET(Response, std::string, object)
DSAPI_PIMPL_GET(Response, int64_t, created)
DSAPI_PIMPL_GET(Response, std::string, purpose)
DSAPI_PIMPL_GET(Response, int64_t, page_count)
DSAPI_PIMPL_GET(Response, std::vector<Page>, pages)
DSAPI_PIMPL_GET(Response, Usage, usage)
DSAPI_PIMPL_GET(Response, Json, extra)

}  // namespace dsapi::ocr

namespace dsapi::tts {
namespace detail {
class Response {
public:
    AudioFormat format;
    std::string audio;
};
}  // namespace detail

Response::Response(AudioFormat format, std::string audio)
    : Pimpl(detail::Response{format, std::move(audio)}) {}
Response::~Response() = default;
Response::Response(Response&&) noexcept = default;
Response& Response::operator=(Response&&) noexcept = default;
AudioFormat Response::format() const { return impl().format; }
DSAPI_PIMPL_GET(Response, std::string, audio)

namespace detail {
class Request : public dsapi::JsonModel<Request> {
public:
    std::string text;
    Opt<std::string> voice_id;
    Opt<std::string> format;
    Opt<bool> filter_markdown;
};

DSAPI_JSON(Request, DSAPI_FIELD(text), DSAPI_FIELD(voice_id),
           DSAPI_FIELD(format), DSAPI_FIELD(filter_markdown))
}  // namespace detail

DSAPI_PIMPL_JSON(Request)
DSAPI_PIMPL_ACCESS(Request, std::string, text)
DSAPI_PIMPL_ACCESS(Request, Opt<std::string>, voice_id)
DSAPI_PIMPL_ACCESS(Request, Opt<std::string>, format)
DSAPI_PIMPL_ACCESS(Request, Opt<bool>, filter_markdown)
DSAPI_PIMPL_ACCESS(Request, Json, extra)

}  // namespace dsapi::tts

namespace dsapi::asr {
namespace detail {
class Request {
public:
    UploadFile file;
};
}  // namespace detail

DSAPI_PIMPL_LIFETIME(Request)
DSAPI_PIMPL_ACCESS(Request, UploadFile, file)

namespace detail {
class Response : public dsapi::JsonModel<Response> {
public:
    std::string request_id;
    std::string text;
    int64_t duration_ms = {};
};

DSAPI_JSON(Response, DSAPI_FIELD(request_id), DSAPI_FIELD(text),
           DSAPI_FIELD(duration_ms))
}  // namespace detail

DSAPI_PIMPL_JSON(Response)
DSAPI_PIMPL_GET(Response, std::string, request_id)
DSAPI_PIMPL_GET(Response, std::string, text)
DSAPI_PIMPL_GET(Response, int64_t, duration_ms)
DSAPI_PIMPL_GET(Response, Json, extra)

}  // namespace dsapi::asr
