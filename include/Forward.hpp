#pragma once
#include <type_traits>

template<typename T>
constexpr T&& forward(std::remove_reference_t<T>& arg) noexcept {
 return static_cast<T&&>(arg);
}

template<typename T>
constexpr T&& forward(std::remove_reference_t<T>&& arg) noexcept {
      static_assert(!std::is_lvalue_reference_v<T>,
                  "bad forward of rvalue as lvalue");
return static_cast<T&&>(arg);
}
