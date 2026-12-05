/******************************************
 *@file         pimpl.hpp
 *@brief
 *@date         26-12-04
 ******************************************/
#ifndef DSAPI_PIMPL_HPP__
#define DSAPI_PIMPL_HPP__

#include <memory>

namespace dsapi::detail {
template <typename Impl>
class Pimpl {
    std::unique_ptr<Impl> impl_{nullptr};

protected:
    template <typename... Args>
    Pimpl(Args&&... args);

    Pimpl(const Pimpl&) = delete;

    Pimpl(Pimpl&& rval) noexcept;

    ~Pimpl();

    Pimpl& operator=(const Pimpl&) = delete;

    Pimpl& operator=(Pimpl&& rval) noexcept;

    Impl& impl();

    const Impl& impl() const;
};
}  // namespace dsapi::detail

#endif  // DSAPI_PIMPL_HPP__