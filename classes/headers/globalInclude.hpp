#ifndef GLOBAL_INCLUDE_H
#define GLOBAL_INCLUDE_H

#include <iostream>
#include <ostream>
#include <map>
#include <vector>
#include <memory>

#include <math.h>
#include <algorithm>
#include <cstdlib>
#include <cmath>

#include <string>

// #define DEBUG
#define GAP_COLOR_PLAYER 3

/// @brief A enumeration of a type of tiles
enum ColorEnum{
    EMPTY,
    WHITE_COLOR,
    BLACK_BORDER_TILE,
    WAWE_BORDER_TILE,
    MUD,
    HUD_BLACK,
    HUD_BORDER,
    HUD_BACK_BRIGHT,
    HUD_BACK_DARK,
    HUD_BUTTON,
    NO_LAND,
    NO_LAND_HIGHLIGHT,
    COLOR1_UNCONNECTED,
    COLOR1, // <-- START_PLAYER_COLOR
    COLOR1_HIGHLIGHT,
    COLOR2_UNCONNECTED,
    COLOR2, // <-- GAP_COLOR_PLAYER
    COLOR2_HIGHLIGHT,
    COLOR3_UNCONNECTED,
    COLOR3,
    COLOR3_HIGHLIGHT,
    COLOR4_UNCONNECTED,
    COLOR4,
    COLOR4_HIGHLIGHT
};

/// @brief A template for a vec2 implementation
/// @tparam T Name of the template 
template <typename T>
struct vec2_t {
    T x, y;

    constexpr vec2_t(T x = 0, T y = 0) : x(x), y(y) {}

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
    
    bool operator==(const vec2_t& vect) const {return (x == vect.x) && (y == vect.y);}
};


using iPoint = vec2_t<int>;
using i16Point = vec2_t<int16_t>;

using i8Point = vec2_t<int8_t>;
using i8PointVector = std::vector<i8Point>;

using vect = vec2_t<int16_t>;
using i16PointVector = std::vector<i16Point>;

#ifdef DEBUG

template <typename T>
std::ostream& operator<<(std::ostream& os, const vec2_t<T>& point) {
    os << "(" << point.x << ", " << point.y << ")";
    return os;
}

#endif

#endif