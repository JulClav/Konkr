#ifndef GLOBAL_INCLUDE_H
#define GLOBAL_INCLUDE_H

#include <iostream>
#include <map>
#include <vector>
#include <memory>

#include <math.h>
#include <algorithm>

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
struct Point {
    T x, y;

    Point(T x = 0, T y = 0) : x(x), y(y) {}
};


#endif