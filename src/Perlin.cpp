#include "Perlin.h"
#include <iostream>

#include <math.h>

int tmp = -1356;

void shift(){
    tmp++;
}

int xorShift32(uint32_t seed){
    seed += tmp;
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}

float smoothstep(float t){
    t = std::fmax(0.0, std::fmin(1.0, t));
    return t * t * (3.0 - 2.0 * t);
}

float cubicHermite(float x1, float x2, float t){
    float smooth = smoothstep(t);
    return std::lerp(x1, x2, smooth);
}

vec2 fract(vec2 a){
    return vec2(a.x - floor(a.x), a.y - floor(a.y));
}

vec2 hash(vec2 co) {
    float m = dot(co, vec2(12.9898, 78.233));
    return fract(vec2(sin(m),cos(m)) * 43758.5453) * 2.f - vec2(1., 1.);
}

vec2 randomVector(vec2 seed){
    return normalize(hash(seed));
}

float dot(vec2 a, vec2 b){
    return a.x * b.x + a.y * b.y;
}

float magnitude(vec2 v){
    return sqrt(v.x*v.x + v.y*v.y);
}

vec2 normalize(vec2 v){
    float l = magnitude(v);
    return vec2(v.x / l, v.y / l);
}

vec2 rotate(vec2 v, float theta){
    float c = std::cos(theta);
    float s = std::sin(theta);

    vec2 result =
    {
        v.x * c - v.y * s,
        v.x * s + v.y * c
    };

    return result;
}

float Perlin::GetNoise(float x, float y){
    vec2 a{floor(x), floor(y)};
    vec2 b{ceil(x), floor(y)};
    vec2 c{ceil(x), ceil(y)};
    vec2 d{floor(x), ceil(y)};

    vec2 va = randomVector(a);
    vec2 vb = randomVector(b);
    vec2 vc = randomVector(c);
    vec2 vd = randomVector(d);

    vec2 v{x, y};
    vec2 av{v.x - a.x, v.y - a.y};
    vec2 bv{v.x - b.x, v.y - b.y};
    vec2 cv{v.x - c.x, v.y - c.y};
    vec2 dv{v.x - d.x, v.y - d.y};

    float top = cubicHermite(dot(dv, vd), dot(cv, vc), av.x);
    float bottom = cubicHermite(dot(av, va), dot(bv, vb), av.x);
    float result = cubicHermite(bottom, top, av.y);

    result += 1.3f;
    result /= 2.f;

    

    return result;
}



