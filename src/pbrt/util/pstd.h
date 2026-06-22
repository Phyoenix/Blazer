#ifndef ACER_UTIL_PSTD_H
#define ACER_UTIL_PSTD_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <functional>
#include <memory>
#include <memory_resource>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace acer::pstd {

using std::array;
using std::function;
using std::make_optional;
using std::make_unique;
using std::nullopt;
using std::optional;
using std::pair;
using std::string;
using std::string_view;
using std::unique_ptr;
using std::variant;
using std::vector;

using std::clamp;
using std::max;
using std::min;

namespace pmr = std::pmr;

}  // namespace acer::pstd

#endif  // ACER_UTIL_PSTD_H
