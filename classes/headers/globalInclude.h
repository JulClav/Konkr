#ifndef GLOBAL_INCLUDE_H
#define GLOBAL_INCLUDE_H

#include <iostream>
#include <map>
#include <vector>
#include <memory>

#include <math.h>
#include<algorithm>

#define CHECK(op) do { if ((op) == -1) exit(op); } while (0)

/// @brief A enumeration of a type of tiles
enum ColorEnum{
    EMPTY,
    PLAYER_CONNECTED,
    PLAYER_NO_CONNECTED,
    MUD
};

/// @brief A structure representing a 2D vertex 
typedef struct st_vertex {
    /// @brief X coordinate
    int16_t x;
    /// @brief Y coordinate
    int16_t y;
} Point;

#endif