#ifndef GLOBAL_INCLUDE_H
#define GLOBAL_INCLUDE_H

#include <iostream>
#include <map>
#include <vector>
#include <memory>


#define CHECK(op) do { if ((op) == -1) exit(op); } while (0)

enum Color{
    BLACK,
    WHITE,
    OCEAN
};

#endif