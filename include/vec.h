#pragma once

#include <iostream>

struct iPoint{
    int x, y;
    unsigned char r, g, b;
};

struct vec2{
    float x, y;
    vec2 operator * (float num);
    vec2 operator / (float num);
    vec2 operator + (vec2 v);
    vec2 operator - (vec2 v);
};

std::ostream &operator<<(std::ostream &os, vec2 const &v);

