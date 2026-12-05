/******************************************
 *@file         chat_completions.hpp
 *@brief
 *@date         26-12-05
 ******************************************/
#ifndef DSAPI_CHAT_COMPLETIONS_HPP__
#define DSAPI_CHAT_COMPLETIONS_HPP__

#include "common.hpp"

namespace dsapi {
inline constexpr HttpMethod CHAT_COMPLETIONS_METHOD = HttpMethod::post;
inline constexpr char CHAT_COMPLETIONS_PATH[] = "/chat/completions";
}  // namespace dsapi

#endif  // DSAPI_CHAT_COMPLETIONS_HPP__