#ifndef ACER_UTIL_CHECK_H
#define ACER_UTIL_CHECK_H

#include <cstdio>
#include <cstdlib>
#include <string>

namespace acer::detail {

[[noreturn]] inline void CheckFail(const char *expr, const char *file, int line, const std::string &msg) {
    std::fprintf(stderr, "ACER_CHECK failed: %s\n  at %s:%d\n  %s\n", expr, file, line, msg.c_str());
    std::abort();
}

}  // namespace acer::detail

#define ACER_CHECK(cond)                                                                 \
    do {                                                                                 \
        if (!(cond))                                                                     \
            ::acer::detail::CheckFail(#cond, __FILE__, __LINE__, "");                     \
    } while (0)

#define ACER_CHECK_MSG(cond, msg)                                                          \
    do {                                                                                 \
        if (!(cond))                                                                     \
            ::acer::detail::CheckFail(#cond, __FILE__, __LINE__, (msg));                 \
    } while (0)

#define ACER_CHECK_EQ(a, b) ACER_CHECK((a) == (b))
#define ACER_CHECK_NE(a, b) ACER_CHECK((a) != (b))
#define ACER_CHECK_LT(a, b) ACER_CHECK((a) < (b))
#define ACER_CHECK_LE(a, b) ACER_CHECK((a) <= (b))
#define ACER_CHECK_GT(a, b) ACER_CHECK((a) > (b))
#define ACER_CHECK_GE(a, b) ACER_CHECK((a) >= (b))

#endif  // ACER_UTIL_CHECK_H
