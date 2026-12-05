/******************************************
 *@file         messages.hpp
 *@brief
 *@date         26-12-05
 ******************************************/
#ifndef DSAPI_MESSAGES_HPP__
#define DSAPI_MESSAGES_HPP__

#include "common.hpp"

namespace dsapi {
inline constexpr HttpMethod MESSAGES_METHOD = HttpMethod::post;
inline constexpr char MESSAGES_PATH[] = "/anthropic/v1/messages";
}  // namespace dsapi

#endif  // DSAPI_MESSAGES_HPP__