#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <type_traits>

namespace adm {
  namespace detail {

    /**
     * Minimal range over a pair of iterators
     * with `begin()`, `end()`, `empty()`, `size()`, `front()`, `back()` and
     * `operator[]`. `size()`, `back()` and `operator[]` need the iterator
     * category the caller relies on (random access for `operator[]`).
     */
    template <typename Iterator>
    class iterator_range {
     public:
      using iterator = Iterator;
      using const_iterator = Iterator;
      using value_type = typename std::iterator_traits<Iterator>::value_type;
      using reference = typename std::iterator_traits<Iterator>::reference;
      using difference_type =
          typename std::iterator_traits<Iterator>::difference_type;
      using size_type = std::size_t;

      iterator_range() = default;
      iterator_range(Iterator first, Iterator last)
          : first_(first), last_(last) {}
      // Accepts the underlying container's iterators when Iterator is an
      // explicitly constructible adaptor around them (see element_range.hpp).
      template <typename Other,
                typename = std::enable_if_t<
                    !std::is_same<Other, Iterator>::value &&
                    std::is_constructible<Iterator, Other>::value>>
      iterator_range(Other first, Other last) : first_(first), last_(last) {}

      Iterator begin() const { return first_; }
      Iterator end() const { return last_; }
      bool empty() const { return first_ == last_; }
      size_type size() const {
        return static_cast<size_type>(std::distance(first_, last_));
      }
      reference front() const { return *first_; }
      reference back() const { return *std::prev(last_); }
      reference operator[](size_type n) const {
        return first_[static_cast<difference_type>(n)];
      }

      /// Element-wise comparison with any container. Only the range-on-the-left
      /// form is provided.
      template <typename Range>
      friend bool operator==(const iterator_range& lhs, const Range& rhs) {
        return std::equal(lhs.begin(), lhs.end(), std::begin(rhs),
                          std::end(rhs));
      }
      template <typename Range>
      friend bool operator!=(const iterator_range& lhs, const Range& rhs) {
        return !(lhs == rhs);
      }

     private:
      Iterator first_{};
      Iterator last_{};
    };

    template <typename Iterator>
    iterator_range<Iterator> make_iterator_range(Iterator first,
                                                 Iterator last) {
      return iterator_range<Iterator>(first, last);
    }

  }  // namespace detail
}  // namespace adm
