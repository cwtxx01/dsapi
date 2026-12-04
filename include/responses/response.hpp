/******************************************
 *@file         responses.hpp
 *@brief
 *@date         26-12-04
 ******************************************/
#ifndef RESPONSES_RESPONSE_HPP__
#define RESPONSES_RESPONSE_HPP__

#include <nlohmann/json_fwd.hpp>

#include "responses/pimpl.hpp"

namespace responses {
inline namespace v1 {
namespace detail {
class Response;
}

class Response : public Pimpl<detail::Response> {
public:
    explicit Response(const nlohmann::json& j);

    nlohmann::json to_json() const;
};
}  // namespace v1
}  // namespace responses

#endif  // RESPONSES_RESPONSE_HPP__