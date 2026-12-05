#ifndef DSAPI_DETAIL_JSON_MODEL_HPP__
#define DSAPI_DETAIL_JSON_MODEL_HPP__

#include "common.hpp"

namespace dsapi {

// Opt<T> means a field may be absent; Nullable<T> means it may be JSON null.
// Combine them as Opt<Nullable<T>> when both possibilities are meaningful.
template <typename T>
struct Nullable {
    Opt<T> value;

    Nullable() = default;
    Nullable(std::nullptr_t) {}
    Nullable(T v) : value(std::move(v)) {}

    friend void from_json(const Json& src, Nullable& dst) {
        if (src.is_null()) {
            dst.value.reset();
        } else {
            dst.value = src.template get<T>();
        }
    }

    friend void to_json(Json& dst, const Nullable& src) {
        dst = src.value ? Json(*src.value) : Json(nullptr);
    }
};

template <typename T>
struct JsonModel {
    // Unmodeled extension fields survive a round trip. Modeled fields take
    // precedence.
    Json extra = Json::object();

    Json to_json() const { return static_cast<const T&>(*this); }
    static T from_json(const Json& src) { return src.get<T>(); }
};
}  // namespace dsapi

#endif  // DSAPI_DETAIL_JSON_MODEL_HPP__
