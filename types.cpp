#pragma once

#include <iostream>
#include <ostream>
#define println(...) {std::vector tmp {__VA_ARGS__};for (auto x : tmp) {std::cout << x << ' ';};std::cout<<'\n';}

extern "C" {
    #include <raylib.h>
}


Vector2 operator - (Vector2 lhs, Vector2 rhs) {
    return Vector2{lhs.x - rhs.x, lhs.y - rhs.y};
}

Vector2 operator + (Vector2 lhs, Vector2 rhs) {
    return Vector2{lhs.x + rhs.x, lhs.y + rhs.y};
}

void operator -= (Vector2& lhs, Vector2 rhs) {
    lhs.x -= rhs.x;
    lhs.y -= rhs.y;
}

void operator += (Vector2& lhs, Vector2 rhs) {
    lhs.x += rhs.x;
    lhs.y += rhs.y;
}

Vector2 operator * (Vector2 lhs, float fac) {
    return Vector2{lhs.x*fac, lhs.y*fac};
}

Vector2 operator / (Vector2 lhs, Vector2 rhs) {
    return Vector2{lhs.x/rhs.x, lhs.y/rhs.y};
}

Vector2 operator / (Vector2 lhs, float fac) {
    return Vector2{lhs.x/fac, lhs.y/fac};
}

void operator *= (Vector2&rhs, float fac) {
    rhs.x *= fac;
    rhs.y *= fac;
}

void operator /= (Vector2&rhs, float fac) {
    rhs.x /= fac;
    rhs.y /= fac;
}


std::ostream& operator << (std::ostream&out, Vector2 v) {
    out << "{x:" << v.x << ", y:" << v.y << "}";
    return out;
}
