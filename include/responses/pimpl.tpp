/******************************************
 *@file         pimpl.tpp
 *@brief
 *@date         26-12-04
 ******************************************/
#ifndef RESPONSES_PIMPL_TPP__
#define RESPONSES_PIMPL_TPP__

#include <utility>

#include "responses/pimpl.hpp"

namespace responses {
template <typename Impl>
template <typename... Args>
inline Pimpl<Impl>::Pimpl(Args&&... args)
    : impl_(std::make_unique<Impl>(std::forward<Args>(args)...)) {}

template <typename Impl>
inline Pimpl<Impl>::Pimpl(Pimpl&& rval) noexcept
    : impl_(std::move(rval.impl_)) {}

template <typename Impl>
inline Pimpl<Impl>::~Pimpl() {}

template <typename Impl>
inline Pimpl<Impl>& Pimpl<Impl>::operator=(Pimpl<Impl>&& rval) noexcept {
    if (&rval != this) {
        impl_ = std::move(rval.impl_);
    }

    return *this;
}

template <typename Impl>
inline const Impl& Pimpl<Impl>::impl() const {
    return *impl_;
}
}  // namespace responses

#endif  // RESPONSES_PIMPL_TPP__