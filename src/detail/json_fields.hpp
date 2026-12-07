#ifndef DSAPI_JSON_FIELDS_HPP__
#define DSAPI_JSON_FIELDS_HPP__

#include "dsapi/detail/json_model.hpp"

namespace dsapi::detail {
template <typename Model, typename T, bool Defaulted>
struct Field {
    const char* key;
    T Model::* member;
    static constexpr bool defaulted = Defaulted;
};

template <bool Defaulted = false, typename Model, typename T>
constexpr auto field(const char* key, T Model::* member) {
    return Field<Model, T, Defaulted>{key, member};
}

template <typename T>
void read_field(const Json& src, const char* key, T& value) {
    src.at(key).get_to(value);
}

template <typename T>
void read_field(const Json& src, const char* key, Opt<T>& value) {
    const auto it = src.find(key);
    if (it != src.end()) {
        value = it->template get<T>();
    }
}

template <typename T>
void write_field(Json& dst, const char* key, const T& value) {
    dst[key] = value;
}

template <typename T>
void write_field(Json& dst, const char* key, const Opt<T>& value) {
    if (value) {
        dst[key] = *value;
    } else {
        dst.erase(key);
    }
}

template <typename T, typename F>
void read_member(const Json& src, T& dst, F field) {
    if constexpr (F::defaulted) {
        if (const auto it = src.find(field.key); it != src.end()) {
            it->get_to(dst.*field.member);
        }
    } else {
        read_field(src, field.key, dst.*field.member);
    }
}

template <typename T, typename F>
void write_member(Json& dst, const T& src, F field) {
    if constexpr (F::defaulted) {
        static const T defaults{};
        Json value = src.*field.member;
        if (value != Json(defaults.*field.member)) {
            dst[field.key] = std::move(value);
        } else {
            dst.erase(field.key);
        }
    } else {
        write_field(dst, field.key, src.*field.member);
    }
}

template <typename T, typename... M>
void decode(const Json& src, T& dst, M... fields) {
    T tmp;
    (void)src.get_ref<const Json::object_t&>();
    (read_member(src, tmp, fields), ...);
    if constexpr (std::is_base_of_v<JsonModel<T>, T>) {
        tmp.extra = src;
        (tmp.extra.erase(fields.key), ...);
    }
    dst = std::move(tmp);
}

template <typename T, typename... M>
void encode(Json& dst, const T& src, M... fields) {
    auto tmp = Json::object();
    if constexpr (std::is_base_of_v<JsonModel<T>, T>) {
        tmp = src.extra;
        (void)tmp.template get_ref<const Json::object_t&>();
    }
    (write_member(tmp, src, fields), ...);
    dst = std::move(tmp);
}

template <typename T>
struct OptTrait : std::false_type {};

template <typename U>
struct OptTrait<Opt<U>> : std::true_type {
    using value_type = U;
};

template <typename T>
static constexpr bool is_optional = OptTrait<T>::value;

template <typename T>
struct NullableTrait : std::false_type {};

template <typename U>
struct NullableTrait<Nullable<U>> : std::true_type {
    using value_type = U;
};

template <typename T>
static constexpr bool is_nullable = NullableTrait<T>::value;

template <typename T>
struct ArrayTrait : std::false_type {};

template <typename U>
struct ArrayTrait<std::vector<U>> : std::true_type {
    using value_type = U;
};

template <typename U, size_t N>
struct ArrayTrait<std::array<U, N>> : std::true_type {
    using value_type = U;
};

template <typename T>
static constexpr bool is_array = ArrayTrait<T>::value;

template <typename T>
static constexpr bool is_string =
    std::is_same_v<T, std::string> || std::is_same_v<T, std::string_view>;

template <typename T>
const std::string_view basic_type_description() {
    using Type = std::decay_t<T>;
    if constexpr (std::is_same_v<Type, int64_t>) {
        static constexpr char INTEGER_TYPENAME[] = "integer";
        return INTEGER_TYPENAME;
    } else if constexpr (std::is_same_v<Type, double>) {
        static constexpr char NUMBER_TYPENAME[] = "number";
        return NUMBER_TYPENAME;
    } else if constexpr (is_array<Type>) {
        static constexpr char ARRAY_TYPENAME[] = "array";
        return ARRAY_TYPENAME;
    } else if constexpr (is_string<Type>) {
        static constexpr char STRING_TYPENAME[] = "string";
        return STRING_TYPENAME;
    } else {
        static constexpr char OBJECT_TYPENAME[] = "object";
        return OBJECT_TYPENAME;
    }
}

template <typename T>
const std::string_view field_typelist_description() {
    using Type = std::decay_t<T>;
    if constexpr (is_optional<Type>) {
        static const std::string type_list =
            std::string("optional,")
                .append(field_typelist_description<Type::value_type>());
        return type_list;
    } else if constexpr (is_nullable<Type>) {
        static const std::string type_list =
            std::string("nullable,")
                .append(field_typelist_description<Type::value_type>());
        return type_list;
    } else {
        return basic_type_description<Type>();
    }
}
}  // namespace dsapi::detail

#define DSAPI_FIELD(name) dsapi::detail::field(#name, &Model::name)
// Default-initialized when missing; omitted on output when equal to the
// default.

#define DSAPI_DEFAULT_FIELD(name) \
    dsapi::detail::field<true>(#name, &Model::name)

#define DSAPI_JSON(Type, ...)                           \
    void from_json(const dsapi::Json& src, Type& dst) { \
        using Model = Type;                             \
        dsapi::detail::decode(src, dst, __VA_ARGS__);   \
    }                                                   \
    void to_json(dsapi::Json& dst, const Type& src) {   \
        using Model = Type;                             \
        dsapi::detail::encode(dst, src, __VA_ARGS__);   \
    }

#endif  // DSAPI_JSON_FIELDS_HPP__
