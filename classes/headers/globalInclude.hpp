#ifndef GLOBAL_INCLUDE_H
#define GLOBAL_INCLUDE_H

#include <iostream>
#include <ostream>
#include <map>
#include <vector>
#include <memory>

#include <math.h>
#include <algorithm>

// #define DEBUG

/// @brief A enumeration of a type of tiles
enum ColorEnum{
    EMPTY,
    PLAYER_CONNECTED,
    PLAYER_NO_CONNECTED,
    MUD,
    HIGHLIGHT
};

/// @brief A template for a vec2 implementation
/// @tparam T Name of the template 
template <typename T>
struct vec2_t {
    T x, y;

    vec2_t(T x = 0, T y = 0) : x(x), y(y) {}

    vec2_t operator+(T scalar) const {return vec2_t(x+scalar, y+scalar);}
    vec2_t operator-(T scalar) const {return vec2_t(x-scalar, y-scalar);}
    vec2_t operator/(T scalar) const {return vec2_t(x/scalar, y/scalar);}
    vec2_t operator*(T scalar) const {return vec2_t(x*scalar, y*scalar);}

    vec2_t operator+(vec2_t vect) const {return vec2_t(x+vect.x, y+vect.y);}
    vec2_t operator-(vec2_t vect) const {return vec2_t(x-vect.x, y-vect.y);}
    vec2_t operator/(vec2_t vect) const {return vec2_t(x/vect.x, y/vect.y);}
    vec2_t operator*(vec2_t vect) const {return vec2_t(x*vect.x, y*vect.y);}

    vec2_t& operator+=(T scalar) {x += scalar; y += scalar; return *this;}
    vec2_t& operator-=(T scalar) {x -= scalar; y -= scalar; return *this;}
    vec2_t& operator/=(T scalar) {x /= scalar; y /= scalar; return *this;}
    vec2_t& operator*=(T scalar) {x *= scalar; y *= scalar; return *this;}

    vec2_t& operator+=(vec2_t vect) {x += vect.x; y += vect.y; return *this;}
    vec2_t& operator-=(vec2_t vect) {x -= vect.x; y -= vect.y; return *this;}
    vec2_t& operator/=(vec2_t vect) {x /= vect.x; y /= vect.y; return *this;}
    vec2_t& operator*=(vec2_t vect) {x *= vect.x; y *= vect.y; return *this;}
};


using iPoint = vec2_t<int>;
using i16Point = vec2_t<int16_t>;
using Vect = vec2_t<int16_t>;

#ifdef DEBUG

template <typename T>
std::ostream& operator<<(std::ostream& os, const vec2_t<T>& point) {
    os << "(" << point.x << ", " << point.y << ")";
    return os;
}

#endif

#endif