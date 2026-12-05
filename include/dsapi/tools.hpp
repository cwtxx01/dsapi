/******************************************
 *@file         tools.hpp
 *@brief
 *@date         26-12-05
 ******************************************/
#ifndef DSAPI_TOOLS_HPP__
#define DSAPI_TOOLS_HPP__

#include "common.hpp"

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

#endif  // DSAPI_TOOLS_HPP__