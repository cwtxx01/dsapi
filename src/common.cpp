#include "dsapi/detail/common.hpp"

#include <cstddef>
#include <functional>
#include <mutex>
#include <shared_mutex>
#include <unordered_set>
#include "dsapi/detail/json_model.hpp"

namespace dsapi {
namespace {
struct LiteralHash {
    using is_transparent = void;

    std::size_t operator()(std::string_view key) const noexcept {
        return std::hash<std::string_view>{}(key);
    }
};
}  // namespace

std::string_view Literal::from(std::string_view key) {
    static std::unordered_set<std::string, LiteralHash, std::equal_to<>>
        literals;
    static std::shared_mutex mutex;

    {
        std::shared_lock lock(mutex);
        if (const auto it = literals.find(key); it != literals.end()) {
            return *it;
        }
    }

    std::unique_lock lock(mutex);
    // Another thread may have inserted the key after the read lock was
    // released.
    return *literals.emplace(key).first;
}

Row<std::string> FieldSchema::to_text() const {
    return Row<std::string>{
        std::string(name),
        std::string(types),
        required ? "yes" : "no",
        nullable ? "yes" : "no",
        [this]() {
            std::string elements_str;
            for (const auto& elem : elements) {
                if (elements_str.empty()) {
                    elements_str.append(elem.name);
                } else {
                    elements_str.append(1, DELIM).append(elem.name);
                }
            }
            return elements_str;
        }(),
        extra};
}
}  // namespace dsapi