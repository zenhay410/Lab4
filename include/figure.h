#pragma once
#include <iostream>
#include <memory>
#include "number_check.h"
#include "point.h"

template<IsNumber T>
class Figure {
public:
    Figure() = default;
    virtual ~Figure() = default;

    virtual T Area() const = 0;
    virtual Point<T> Center() const = 0;
    virtual void Print(std::ostream& os) const = 0;
    virtual std::size_t VertexCount() const = 0;
    virtual bool IsEqual(const Figure<T>& other) const = 0;
    virtual std::unique_ptr<Figure<T>> Clone() const = 0;

    explicit operator double() const { return static_cast<double>(Area()); }
    bool operator==(const Figure<T>& other) const { return IsEqual(other); }
};

template<IsNumber T>
std::ostream& operator<<(std::ostream& os, const Figure<T>& f) {
    os << "центр=" << f.Center() << ", S=" << static_cast<double>(f);
    return os;
}
