/******************************************
 *@file         pimpl.tpp
 *@brief
 *@date         26-12-04
 ******************************************/
#ifndef DSAPI_PIMPL_TPP__
#define DSAPI_PIMPL_TPP__

#include <utility>

#include "pimpl.hpp"

namespace dsapi::detail {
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
inline Impl& Pimpl<Impl>::impl() {
    return *impl_;
}

template <typename Impl>
inline const Impl& Pimpl<Impl>::impl() const {
    return *impl_;
}
}  // namespace dsapi::detail

#endif  // DSAPI_PIMPL_TPP__