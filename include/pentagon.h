#pragma once
#include "figure.h"
#include <vector>
#include <cmath>
#include <numbers>

template<IsNumber T>
class Pentagon : public Figure<T> {
public:
    Pentagon();
    Pentagon(Point<T> cc, T rr);
    explicit Pentagon(std::istream& is);

    T Area() const override;
    Point<T> Center() const override;
    void Print(std::ostream& os) const override;
    std::size_t VertexCount() const override;
    bool IsEqual(const Figure<T>& other) const override;
    std::unique_ptr<Figure<T>> Clone() const override;

private:
    Point<T> c;
    T r;
    std::vector<Point<T>> v;

    void build();
    double shoelace(size_t i) const;
};
