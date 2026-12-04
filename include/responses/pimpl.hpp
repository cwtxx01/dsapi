/******************************************
 *@file         pimpl.hpp
 *@brief
 *@date         26-12-04
 ******************************************/
#ifndef RESPONSES_PIMPL_HPP__
#define RESPONSES_PIMPL_HPP__

#include <memory>

namespace responses {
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

    const Impl& impl() const;
};
}  // namespace responses

#endif  // RESPONSES_PIMPL_HPP__