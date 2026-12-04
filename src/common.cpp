#include "responses/common.hpp"

namespace responses {
std::pair<std::string, std::string> make_auth(std::string_view api_key) {
    return std::make_pair("Authorization",
                          std::string("Bearer ").append(api_key));
}
}  // namespace responses