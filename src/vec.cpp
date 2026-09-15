#include "vec.h"

vec2 vec2::operator * (float num){
    return {x * num, y * num};
}

vec2 vec2::operator / (float num){
    return {x / num, y / num};
}

vec2 vec2::operator + (vec2 v){
    return {x + v.x, y + v.y};
}

vec2 vec2::operator - (vec2 v){
    return {x - v.x, y - v.y};
}


std::ostream &operator<<(std::ostream &os, vec2 const &v){
    return os << "vec2(" << v.x << "," << v.y << ")";
}
