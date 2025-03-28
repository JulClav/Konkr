#ifndef GLOBAL_INCLUDE_H
#define GLOBAL_INCLUDE_H

#include <iostream>
#include <map>
#include <vector>
#include <memory>

#include <math.h>
#include<algorithm>

/// @brief A enumeration of a type of tiles
enum ColorEnum{
    EMPTY,
    PLAYER_CONNECTED,
    PLAYER_NO_CONNECTED,
    MUD,
    HIGHLIGHT
};

/// @brief 
/// @tparam T 
template <typename T>
struct Point {
    T x, y;

    Point(T x = 0, T y = 0) : x(x), y(y) {}
};

/// @brief 
typedef struct rtn_inputs{
    /// @brief 
    bool gameLoopRun;
    /// @brief 
    Point<int> click;
} RtnInputs;

#endif