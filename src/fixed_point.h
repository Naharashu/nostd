#pragma once 

#include <cstdint>
#include <compare>

namespace nostd {
    template<typename T> struct wider;
    template<> struct wider<int8_t>  { using type = int16_t; };
    template<> struct wider<int16_t> { using type = int32_t; };
    template<> struct wider<int32_t> { using type = int64_t; };
#ifdef __SIZEOF_INT128__
    template<> struct wider<int64_t> { using type = __int128; };
#endif
    template<typename T, uint8_t Frac>
    struct fixed_point {
        static_assert(T(-1) < T(0), "Must be signed integer");
        static_assert(Frac < sizeof(T)*8);
        using W = typename wider<T>::type;
        T raw;
        static constexpr fixed_point from_int(T v) { return {T(v << Frac)}; }
        static constexpr fixed_point from_raw(T r) { return {r}; }
        constexpr T to_int() const {
            return T(raw >> Frac);
        }
        constexpr double to_double() const { return double(raw) / (T(1)<<Frac); }
        constexpr fixed_point operator+(fixed_point o) const { return {T(raw + o.raw)}; }
        constexpr fixed_point operator-(fixed_point o) const { return {T(raw - o.raw)}; }

        constexpr fixed_point operator-() const { return {T(-raw)}; }

        constexpr fixed_point operator*(T k) const { return {T(raw * k)}; }
        constexpr fixed_point operator/(T k) const { return {T(raw / k)}; }

        constexpr fixed_point operator*(fixed_point o) const { return {T((W(raw) * o.raw) >> Frac)}; }
        constexpr fixed_point operator/(fixed_point o) const { return {T((W(raw) << Frac) / o.raw)}; }

        constexpr fixed_point operator>>(uint8_t n) const { return {T(raw >> n)}; }
        constexpr fixed_point operator<<(uint8_t n) const { return {T(raw << n)}; }

        constexpr auto operator<=>(fixed_point o) const { return raw <=> o.raw; }
    };
}

