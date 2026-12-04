#include "responses/response.hpp"

#include "responses/pimpl.tpp"

namespace responses {
inline namespace v1 {
namespace detail {
class Response {};
}  // namespace detail

}  // namespace v1

template class responses::Pimpl<v1::detail::Response>;
}  // namespace responses
