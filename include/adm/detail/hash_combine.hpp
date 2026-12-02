#pragma once

#include <cstddef>
#include <functional>

namespace adm {
  namespace detail {

    /**
     * Mixes `std::hash<T>(value)` into `seed`, using the classic
     * hash_combine formula. The per-value hash is `std::hash`, so the
     * resulting numbers differ from those of the previous implementation.
     */
    template <typename T>
    void hash_combine(std::size_t& seed, const T& value) {
      seed ^= std::hash<T>{}(value) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }

  }  // namespace detail
}  // namespace adm
