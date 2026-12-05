/******************************************
 *@file         responses.hpp
 *@brief
 *@date         26-12-05
 ******************************************/
#ifndef DSAPI_RESPONSES_HPP__
#define DSAPI_RESPONSES_HPP__

#include "common.hpp"

namespace dsapi {
inline constexpr HttpMethod RESPONSES_METHOD = HttpMethod::post;
inline constexpr char RESPONSES_PATH[] = "/responses";
}  // namespace dsapi

#endif  // DSAPI_RESPONSES_HPP__