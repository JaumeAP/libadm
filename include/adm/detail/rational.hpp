#pragma once

#include <numeric>
#include <ostream>
#include <stdexcept>

namespace adm {
  namespace detail {

    /**
     * Normalised fraction of signed integers.
     *
     * The value is kept normalised: the denominator is positive and the
     * numerator and denominator have no common factor. A zero denominator
     * throws `std::domain_error`. Only the operations libadm uses are
     * provided: construction, `numerator()`, `denominator()`, `==`, `!=`,
     * binary `-` and `operator<<`.
     *
     * Subtraction uses the gcd-based scheme of Knuth (TAOCP 4.5.1), so that
     * intermediate products overflow less often than a naive
     * `a.n * b.d - b.n * a.d` would. Results are exact whenever the reduced
     * result and the intermediate products fit in T.
     */
    template <typename T>
    class Rational {
     public:
      Rational() : num_(0), den_(1) {}
      Rational(T num, T den) : num_(num), den_(den) { normalise(); }

      T numerator() const { return num_; }
      T denominator() const { return den_; }

      friend bool operator==(const Rational& a, const Rational& b) {
        return a.num_ == b.num_ && a.den_ == b.den_;
      }
      friend bool operator!=(const Rational& a, const Rational& b) {
        return !(a == b);
      }

      friend Rational operator-(const Rational& a, const Rational& b) {
        const T g = std::gcd(a.den_, b.den_);
        const T t = a.num_ * (b.den_ / g) - b.num_ * (a.den_ / g);
        const T g2 = std::gcd(t, g);
        return Rational(t / g2, (a.den_ / g) * (b.den_ / g2));
      }

      friend std::ostream& operator<<(std::ostream& os, const Rational& r) {
        return os << r.num_ << '/' << r.den_;
      }

     private:
      void normalise() {
        if (den_ == 0) {
          throw std::domain_error("Rational: zero denominator");
        }
        if (den_ < 0) {
          num_ = -num_;
          den_ = -den_;
        }
        const T g = std::gcd(num_, den_);
        if (g > 1) {
          num_ /= g;
          den_ /= g;
        }
      }

      T num_;
      T den_;
    };

  }  // namespace detail
}  // namespace adm
