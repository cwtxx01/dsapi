#ifndef DSAPI_UPLOAD_FILE_HPP__
#define DSAPI_UPLOAD_FILE_HPP__

#include "detail/common.hpp"

namespace dsapi {
// A binary string owns the complete file, including any embedded NUL bytes.
struct UploadFile {
    std::string filename;
    std::string content_type;
    std::string bytes;
};

}  // namespace dsapi

#endif  // DSAPI_UPLOAD_FILE_HPP__
