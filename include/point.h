#pragma once
#include <iostream>
#include "number_check.h"

template<IsNumber T>
struct Point {
    T x{};
    T y{};

    Point() = default;
    Point(T xx, T yy) : x(xx), y(yy) {}
    ~Point() = default;
};

template<IsNumber T>
std::ostream& operator<<(std::ostream& os, const Point<T>& p) {
    os << "(" << p.x << ", " << p.y << ")";
    return os;
}
