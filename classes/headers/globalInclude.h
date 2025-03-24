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
enum enumColor{
    EMPTY,
    PLAYER_CONNECTED,
    PLAYER_NO_CONNECTED,
    MUD
};

#endif