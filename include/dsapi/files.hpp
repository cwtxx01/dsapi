#ifndef DSAPI_FILES_HPP__
#define DSAPI_FILES_HPP__

#include <vector>

#include "detail/common.hpp"
#include "detail/json_model.hpp"
#include "detail/pimpl.hpp"

namespace dsapi {
inline constexpr HttpMethod UPLOAD_FILES_METHOD = HttpMethod::post;
inline constexpr HttpMethod LIST_FILES_METHOD = HttpMethod::get;
inline constexpr HttpMethod QUERY_FILES_METHOD = HttpMethod::get;
inline constexpr HttpMethod DELETE_FILES_METHOD = HttpMethod::del;
inline constexpr char FILES_PATH[] =
    "/files";  ///< Append /<encoded file ID> for retrieve/delete.
}  // namespace dsapi

namespace dsapi::files {
namespace detail {
class File;
}

struct File : private dsapi::detail::Pimpl<detail::File> {
    File();
    explicit File(const Json& src);
    ~File();
    File(File&&) noexcept;
    File& operator=(File&&) noexcept;

    const std::string& id() const;
    const std::string& object() const;
    const int64_t& bytes() const;
    const int64_t& created_at() const;
    const std::string& filename() const;
    const std::string& purpose() const;
    const Opt<Nullable<int64_t>>& expires_at() const;
    const Json& extra() const;

    Json to_json() const;
    static File from_json(const Json& src);

    friend void from_json(const Json& src, File& dst);
    friend void to_json(Json& dst, const File& src);
};

namespace detail {
class ListRequest;
}

struct ListRequest : private dsapi::detail::Pimpl<detail::ListRequest> {
    ListRequest();
    explicit ListRequest(const Json& src);
    ~ListRequest();
    ListRequest(ListRequest&&) noexcept;
    ListRequest& operator=(ListRequest&&) noexcept;

    Opt<std::string>& after();
    const Opt<std::string>& after() const;
    Opt<int64_t>& limit();
    const Opt<int64_t>& limit() const;
    Opt<std::string>& order();
    const Opt<std::string>& order() const;
    Opt<std::string>& purpose();
    const Opt<std::string>& purpose() const;
    Json& extra();
    const Json& extra() const;

    Json to_json() const;
    static ListRequest from_json(const Json& src);

    friend void from_json(const Json& src, ListRequest& dst);
    friend void to_json(Json& dst, const ListRequest& src);
};

namespace detail {
class ListResponse;
}

struct ListResponse : private dsapi::detail::Pimpl<detail::ListResponse> {
    ListResponse();
    explicit ListResponse(const Json& src);
    ~ListResponse();
    ListResponse(ListResponse&&) noexcept;
    ListResponse& operator=(ListResponse&&) noexcept;

    const std::string& object() const;
    const std::vector<File>& data() const;
    const bool& has_more() const;
    const Opt<Nullable<std::string>>& first_id() const;
    const Opt<Nullable<std::string>>& last_id() const;
    const Json& extra() const;

    Json to_json() const;
    static ListResponse from_json(const Json& src);

    friend void from_json(const Json& src, ListResponse& dst);
    friend void to_json(Json& dst, const ListResponse& src);
};

namespace detail {
class DeleteResponse;
}

struct DeleteResponse : private dsapi::detail::Pimpl<detail::DeleteResponse> {
    DeleteResponse();
    explicit DeleteResponse(const Json& src);
    ~DeleteResponse();
    DeleteResponse(DeleteResponse&&) noexcept;
    DeleteResponse& operator=(DeleteResponse&&) noexcept;

    const std::string& id() const;
    const std::string& object() const;
    const bool& deleted() const;
    const Json& extra() const;

    Json to_json() const;
    static DeleteResponse from_json(const Json& src);

    friend void from_json(const Json& src, DeleteResponse& dst);
    friend void to_json(Json& dst, const DeleteResponse& src);
};

namespace detail {
class UploadRequest;
}

struct UploadRequest : private dsapi::detail::Pimpl<detail::UploadRequest> {
    UploadRequest();
    ~UploadRequest();
    UploadRequest(UploadRequest&&) noexcept;
    UploadRequest& operator=(UploadRequest&&) noexcept;

    UploadFile& file();
    const UploadFile& file() const;
    std::string& purpose();
    const std::string& purpose() const;
    Opt<std::string>& expires_after_anchor();
    const Opt<std::string>& expires_after_anchor() const;
    Opt<int64_t>& expires_after_seconds();
    const Opt<int64_t>& expires_after_seconds() const;
};

namespace detail {
class FileRequest;
}

struct FileRequest : private dsapi::detail::Pimpl<detail::FileRequest> {
    FileRequest();
    ~FileRequest();
    FileRequest(FileRequest&&) noexcept;
    FileRequest& operator=(FileRequest&&) noexcept;

    std::string& file_id();
    const std::string& file_id() const;
};

using UploadResponse = File;
using RetrieveRequest = FileRequest;
using RetrieveResponse = File;
using DeleteRequest = FileRequest;
}  // namespace dsapi::files

#endif  // DSAPI_FILES_HPP__
