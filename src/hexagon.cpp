#include "hexagon.h"

template<IsNumber T>
Hexagon<T>::Hexagon() : c{0, 0}, r(1) { build(); }

template<IsNumber T>
Hexagon<T>::Hexagon(Point<T> cc, T rr) : c(cc), r(rr) { build(); }

template<IsNumber T>
Hexagon<T>::Hexagon(std::istream& is) {
    std::cout << "Введите cx cy R для 6-угольника: ";
    is >> c.x >> c.y >> r;
    build();
}

template<IsNumber T>
void Hexagon<T>::build() {
    v.clear();
    double step = 2 * std::numbers::pi_v<double> / 6;
    for (int i = 0; i < 6; ++i)
        v.push_back({c.x + r * std::cos(i * step), c.y + r * std::sin(i * step)});
}

template<IsNumber T>
double Hexagon<T>::shoelace(size_t i) const {
    if (v.size() < 3) return 0;
    if (i + 1 >= v.size())
        return v.back().x * v.front().y - v.front().x * v.back().y;
    return v[i].x * v[i + 1].y - v[i + 1].x * v[i].y + shoelace(i + 1);
}

template<IsNumber T>
T Hexagon<T>::Area() const { return std::abs(shoelace(0)) * 0.5; }

template<IsNumber T>
Point<T> Hexagon<T>::Center() const {
    double sx = 0, sy = 0;
    for (auto& p : v) { sx += p.x; sy += p.y; }
    return {sx / v.size(), sy / v.size()};
}

template<IsNumber T>
void Hexagon<T>::Print(std::ostream& os) const {
    os << "6-угольник: центр=" << c << ", r=" << r << ", вершины: ";
    for (size_t i = 0; i < v.size(); ++i) {
        os << v[i];
        if (i + 1 != v.size()) os << "; ";
    }
}

template<IsNumber T>
std::size_t Hexagon<T>::VertexCount() const { return v.size(); }

template<IsNumber T>
bool Hexagon<T>::IsEqual(const Figure<T>& other) const {
    const auto* o = dynamic_cast<const Hexagon*>(&other);
    if (!o) return false;
    return std::abs(static_cast<double>(Area()) - static_cast<double>(o->Area())) < 1e-5;
}

template<IsNumber T>
std::unique_ptr<Figure<T>> Hexagon<T>::Clone() const {
    return std::make_unique<Hexagon<T>>(*this);
}

template class Hexagon<double>;
