#include "responses/request.hpp"

#include "responses/pimpl.tpp"

namespace responses {
inline namespace v1 {
namespace detail {
class Request {};
}  // namespace detail

}  // namespace v1

template class Pimpl<v1::detail::Request>;
}  // namespace responses
