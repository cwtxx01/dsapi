#ifndef DSAPI_PIMPL_MODEL_HPP__
#define DSAPI_PIMPL_MODEL_HPP__

#include "dsapi/detail/pimpl.tpp"
#include "json_fields.hpp"

#define DSAPI_PIMPL_LIFETIME(Type)         \
    Type::Type() = default;                \
    Type::~Type() = default;               \
    Type::Type(Type&&) noexcept = default; \
    Type& Type::operator=(Type&&) noexcept = default;

#define DSAPI_PIMPL_JSON(Type)                                             \
    DSAPI_PIMPL_LIFETIME(Type)                                             \
    Type::Type(const dsapi::Json& src) : Pimpl(src.get<detail::Type>()) {} \
    dsapi::Json Type::to_json() const { return impl(); }                   \
    Type Type::from_json(const dsapi::Json& src) { return Type(src); }     \
    void from_json(const dsapi::Json& src, Type& dst) { dst = Type(src); } \
    void to_json(dsapi::Json& dst, const Type& src) { dst = src.to_json(); }

#define DSAPI_PIMPL_GET(Type, FieldType, field) \
    const FieldType& Type::field() const { return impl().field; }

#define DSAPI_PIMPL_VALUE(Type, FieldType, field) \
    FieldType Type::field() const { return impl().field; }

#define DSAPI_PIMPL_ACCESS(Type, FieldType, field) \
    DSAPI_PIMPL_GET(Type, FieldType, field)        \
    FieldType& Type::field() { return impl().field; }

#endif  // DSAPI_PIMPL_MODEL_HPP__
