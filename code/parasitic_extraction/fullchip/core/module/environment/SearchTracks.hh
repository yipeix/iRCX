#pragma once
#include <charconv>
#include <cstring>
#include <stdexcept>
namespace ircx {
inline int searchTracks(const char* text) {
  if (!text) return 10;
  int count = 0;
  const char* end = text + std::strlen(text);
  const auto result = std::from_chars(text, end, count);
  if (result.ec != std::errc{} || result.ptr != end || count < 1 || count > 128)
    throw std::invalid_argument("IRCX_SEARCH_TRACKS must be an integer in [1,128]");
  return count;
}
}  // namespace ircx
