#ifndef ACER_UTIL_TAGGED_POINTER_H
#define ACER_UTIL_TAGGED_POINTER_H

#include <pbrt/util/check.h>
#include <pbrt/util/pstd.h>

#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>

namespace acer::detail {

template <typename F, typename R, typename T>
inline R Dispatch(F &&func, const void *ptr, int index) {
    ACER_CHECK_EQ(index, 0);
    return func(reinterpret_cast<const T *>(ptr));
}

template <typename F, typename R, typename T0, typename T1>
inline R Dispatch(F &&func, const void *ptr, int index) {
    ACER_CHECK(index >= 0 && index < 2);
    if (index == 0)
        return func(reinterpret_cast<const T0 *>(ptr));
    return func(reinterpret_cast<const T1 *>(ptr));
}

template <typename F, typename R, typename T0, typename T1, typename T2>
inline R Dispatch(F &&func, const void *ptr, int index) {
    ACER_CHECK(index >= 0 && index < 3);
    switch (index) {
    case 0:
        return func(reinterpret_cast<const T0 *>(ptr));
    case 1:
        return func(reinterpret_cast<const T1 *>(ptr));
    default:
        return func(reinterpret_cast<const T2 *>(ptr));
    }
}

template <typename F, typename R, typename T0, typename T1, typename T2, typename T3>
inline R Dispatch(F &&func, const void *ptr, int index) {
    ACER_CHECK(index >= 0 && index < 4);
    switch (index) {
    case 0:
        return func(reinterpret_cast<const T0 *>(ptr));
    case 1:
        return func(reinterpret_cast<const T1 *>(ptr));
    case 2:
        return func(reinterpret_cast<const T2 *>(ptr));
    default:
        return func(reinterpret_cast<const T3 *>(ptr));
    }
}

template <typename F, typename R, typename... Ts>
inline R Dispatch(F &&func, const void *ptr, int index) {
    ACER_CHECK(index >= 0 && index < (int)sizeof...(Ts));
    R result{};
    bool found = false;
    int i = 0;
    auto dispatchOne = [&](auto typeTag) {
        using T = decltype(typeTag);
        if (i == index) {
            result = func(reinterpret_cast<const T *>(ptr));
            found = true;
        }
        ++i;
    };
    (dispatchOne(Ts{}), ...);
    ACER_CHECK(found);
    return result;
}

}  // namespace acer::detail

namespace acer {

template <typename... Ts>
class TaggedPointer {
  public:
    TaggedPointer() = default;

    template <typename T>
    TaggedPointer(T *ptr) {
        static_assert((std::is_same_v<T, Ts> || ...), "type not in TaggedPointer list");
        int index = TypeIndex<T>();
        bits = (reinterpret_cast<uintptr_t>(ptr) & ~kTagMask) | (static_cast<uintptr_t>(index) << kTagShift);
    }

    TaggedPointer(const TaggedPointer &other) = default;
    TaggedPointer &operator=(const TaggedPointer &other) = default;

    bool IsValid() const { return (bits & ~kTagMask) != 0; }
    bool operator==(const TaggedPointer &other) const { return bits == other.bits; }
    bool operator!=(const TaggedPointer &other) const { return bits != other.bits; }

    template <typename T>
    bool Is() const {
        return IsValid() && Tag() == TypeIndex<T>();
    }

    template <typename T>
    T *Cast() {
        ACER_CHECK(Is<T>());
        return reinterpret_cast<T *>(bits & ~kTagMask);
    }

    template <typename T>
    const T *Cast() const {
        ACER_CHECK(Is<T>());
        return reinterpret_cast<const T *>(bits & ~kTagMask);
    }

    template <typename F>
    auto Visit(F &&func) const {
        using R = std::invoke_result_t<F, const Ts &...>;
        const void *ptr = reinterpret_cast<const void *>(bits & ~kTagMask);
        return detail::Dispatch<F, R, Ts...>(std::forward<F>(func), ptr, Tag());
    }

    template <typename F>
    auto Visit(F &&func) {
        using R = std::invoke_result_t<F, Ts &...>;
        void *ptr = reinterpret_cast<void *>(bits & ~kTagMask);
        return detail::Dispatch<F, R, Ts...>(std::forward<F>(func), ptr, Tag());
    }

  private:
    static constexpr int kTagBits = 4;
    static constexpr uintptr_t kTagMask = ((uintptr_t(1) << kTagBits) - 1) << (64 - kTagBits);
    static constexpr int kTagShift = 64 - kTagBits;

    template <typename T>
    static int TypeIndex() {
        int index = 0;
        bool found = false;
        auto check = [&](auto typeTag) {
            using U = decltype(typeTag);
            if (std::is_same_v<T, U>)
                found = true;
            else if (!found)
                ++index;
        };
        (check(Ts{}), ...);
        ACER_CHECK(found);
        return index;
    }

    int Tag() const { return static_cast<int>((bits & kTagMask) >> kTagShift); }

    uintptr_t bits = 0;
};

}  // namespace acer

#endif  // ACER_UTIL_TAGGED_POINTER_H
