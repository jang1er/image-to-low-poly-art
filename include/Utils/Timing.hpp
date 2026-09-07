
#pragma once
#include <chrono>
namespace Timing {
inline long getElapsedMilliseconds(
    std::chrono::high_resolution_clock::time_point start) {
  auto end = std::chrono::high_resolution_clock::now();
  return std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
      .count();
}

inline long getElapsedSeconds(
    std::chrono::high_resolution_clock::time_point start) {
  auto end = std::chrono::high_resolution_clock::now();
  return std::chrono::duration_cast<std::chrono::seconds>(end - start).count();
}

}  // namespace Timing
