#include "dsapi/files.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi::files {
namespace detail {
class File : public dsapi::JsonModel<File> {
public:
    std::string id;
    std::string object;
    int64_t bytes = {};
    int64_t created_at = {};
    std::string filename;
    std::string purpose;
    Opt<Nullable<int64_t>> expires_at;
};

DSAPI_JSON(File, DSAPI_FIELD(id), DSAPI_FIELD(object), DSAPI_FIELD(bytes),
           DSAPI_FIELD(created_at), DSAPI_FIELD(filename), DSAPI_FIELD(purpose),
           DSAPI_FIELD(expires_at))
}  // namespace detail

DSAPI_PIMPL_JSON(File)
DSAPI_PIMPL_GET(File, std::string, id)
DSAPI_PIMPL_GET(File, std::string, object)
DSAPI_PIMPL_GET(File, int64_t, bytes)
DSAPI_PIMPL_GET(File, int64_t, created_at)
DSAPI_PIMPL_GET(File, std::string, filename)
DSAPI_PIMPL_GET(File, std::string, purpose)
DSAPI_PIMPL_GET(File, Opt<Nullable<int64_t>>, expires_at)
DSAPI_PIMPL_GET(File, Json, extra)

namespace detail {
class ListRequest : public dsapi::JsonModel<ListRequest> {
public:
    Opt<std::string> after;
    Opt<int64_t> limit;
    Opt<std::string> order;
    Opt<std::string> purpose;
};

DSAPI_JSON(ListRequest, DSAPI_FIELD(after), DSAPI_FIELD(limit),
           DSAPI_FIELD(order), DSAPI_FIELD(purpose))
}  // namespace detail

DSAPI_PIMPL_JSON(ListRequest)
DSAPI_PIMPL_ACCESS(ListRequest, Opt<std::string>, after)
DSAPI_PIMPL_ACCESS(ListRequest, Opt<int64_t>, limit)
DSAPI_PIMPL_ACCESS(ListRequest, Opt<std::string>, order)
DSAPI_PIMPL_ACCESS(ListRequest, Opt<std::string>, purpose)
DSAPI_PIMPL_ACCESS(ListRequest, Json, extra)

namespace detail {
class ListResponse : public dsapi::JsonModel<ListResponse> {
public:
    std::string object;
    std::vector<files::File> data;
    bool has_more = {};
    Opt<Nullable<std::string>> first_id;
    Opt<Nullable<std::string>> last_id;
};

DSAPI_JSON(ListResponse, DSAPI_FIELD(object), DSAPI_FIELD(data),
           DSAPI_FIELD(has_more), DSAPI_FIELD(first_id), DSAPI_FIELD(last_id))
}  // namespace detail

DSAPI_PIMPL_JSON(ListResponse)
DSAPI_PIMPL_GET(ListResponse, std::string, object)
DSAPI_PIMPL_GET(ListResponse, std::vector<File>, data)
DSAPI_PIMPL_GET(ListResponse, bool, has_more)
DSAPI_PIMPL_GET(ListResponse, Opt<Nullable<std::string>>, first_id)
DSAPI_PIMPL_GET(ListResponse, Opt<Nullable<std::string>>, last_id)
DSAPI_PIMPL_GET(ListResponse, Json, extra)

namespace detail {
class DeleteResponse : public dsapi::JsonModel<DeleteResponse> {
public:
    std::string id;
    std::string object;
    bool deleted = {};
};

DSAPI_JSON(DeleteResponse, DSAPI_FIELD(id), DSAPI_FIELD(object),
           DSAPI_FIELD(deleted))
}  // namespace detail

DSAPI_PIMPL_JSON(DeleteResponse)
DSAPI_PIMPL_GET(DeleteResponse, std::string, id)
DSAPI_PIMPL_GET(DeleteResponse, std::string, object)
DSAPI_PIMPL_GET(DeleteResponse, bool, deleted)
DSAPI_PIMPL_GET(DeleteResponse, Json, extra)

namespace detail {
class UploadRequest {
public:
    UploadFile file;
    std::string purpose;
    Opt<std::string> expires_after_anchor;
    Opt<int64_t> expires_after_seconds;
};

}  // namespace detail

DSAPI_PIMPL_LIFETIME(UploadRequest)
DSAPI_PIMPL_ACCESS(UploadRequest, UploadFile, file)
DSAPI_PIMPL_ACCESS(UploadRequest, std::string, purpose)
DSAPI_PIMPL_ACCESS(UploadRequest, Opt<std::string>, expires_after_anchor)
DSAPI_PIMPL_ACCESS(UploadRequest, Opt<int64_t>, expires_after_seconds)

namespace detail {
class FileRequest {
public:
    std::string file_id;
};

}  // namespace detail

DSAPI_PIMPL_LIFETIME(FileRequest)
DSAPI_PIMPL_ACCESS(FileRequest, std::string, file_id)

}  // namespace dsapi::files
