#pragma once
#include <cctype>
#include <string>
#include <type_traits>

namespace Util {

inline void toLower(std::wstring& s) {
  for (wchar_t& c : s) c = std::tolower((unsigned char)c);
}

}  // namespace Util

namespace HashUtils {
template <typename T>
void combine(size_t& seed, const T& v) {
  std::hash<T> hasher;
  seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

template <typename... Args>
void combineAll(size_t& seed, const Args&... args) {
  (combine(seed, args), ...);
}
}  // namespace HashUtils
