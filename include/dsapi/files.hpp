/******************************************
 *@file         files.hpp
 *@brief
 *@date         26-12-05
 ******************************************/
#ifndef DSAPI_FILES_HPP__
#define DSAPI_FILES_HPP__

#include "common.hpp"

namespace dsapi {
inline constexpr HttpMethod UPLOAD_FILES_METHOD = HttpMethod::post;
inline constexpr HttpMethod LIST_FILES_METHOD = HttpMethod::get;
inline constexpr HttpMethod QUERY_FILES_METHOD = HttpMethod::get;
inline constexpr HttpMethod DELETE_FILES_METHOD = HttpMethod::del;

inline constexpr char FILES_PATH[] = "/files";
}  // namespace dsapi

#endif  // DSAPI_FILES_HPP__