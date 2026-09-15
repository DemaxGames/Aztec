#pragma once

#include "vec.h"
#include <cstdint>

int xorShift32(uint32_t seed);
int hash(int n);
void shift();
float dot(vec2 a, vec2 b);
float magnitude(vec2 v);
vec2 normalize(vec2 v);
vec2 rotate(vec2 v, float theta);


class Perlin{
public:
    float GetNoise(float x, float y);
};