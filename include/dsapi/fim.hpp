/******************************************
 *@file         fim.hpp
 *@brief
 *@date         26-12-05
 ******************************************/
#ifndef DSAPI_FIM_HPP__
#define DSAPI_FIM_HPP__

#include "common.hpp"

namespace dsapi {
inline constexpr HttpMethod FIM_METHOD = HttpMethod::get;
inline constexpr char FIM_PATH[] = "/beta/completions";
}  // namespace dsapi

#endif  // DSAPI_FIM_HPP__