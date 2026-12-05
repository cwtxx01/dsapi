#include "dsapi/common.hpp"

namespace dsapi {
std::pair<std::string, std::string> make_auth(std::string_view api_key) {
    return std::make_pair("Authorization",
                          std::string("Bearer ").append(api_key));
}
}  // namespace dsapi