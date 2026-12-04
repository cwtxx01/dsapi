/******************************************
 * @file        request.hpp
 * @brief
 * @author      cwtxx
 * @date        26-12-04
 ******************************************/
#ifndef RESPONSES_REQUEST_HPP__
#define RESPONSES_REQUEST_HPP__

#include <nlohmann/json_fwd.hpp>
#include <string_view>

#include "responses/pimpl.hpp"

namespace responses {
inline namespace v1 {
namespace detail {
class Request;
}  // namespace detail

class Request : public Pimpl<detail::Request> {
public:
    explicit Request(const nlohmann::json& j);

    Request(std::string_view model, std::string_view input);

    nlohmann::json to_json() const;
};
}  // namespace v1
}  // namespace responses

#endif  // RESPONSES_REQUEST_HPP__