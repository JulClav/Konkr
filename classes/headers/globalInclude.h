#ifndef GLOBAL_INCLUDE_H
#define GLOBAL_INCLUDE_H

#include <iostream>
#include <map>
#include <vector>

#define CHECK(op) do { if ((op) == -1) exit(op); } while (0)

enum Color{
    BLACK,
    WHITE,
    OCEAN
};

#endif