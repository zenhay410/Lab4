#include "octagon.h"

template<IsNumber T>
Octagon<T>::Octagon() : c{0, 0}, r(1) { build(); }

template<IsNumber T>
Octagon<T>::Octagon(Point<T> cc, T rr) : c(cc), r(rr) { build(); }

template<IsNumber T>
Octagon<T>::Octagon(std::istream& is) {
    std::cout << "Введите cx cy R для 8-угольника: ";
    is >> c.x >> c.y >> r;
    build();
}

template<IsNumber T>
void Octagon<T>::build() {
    v.clear();
    double step = 2 * std::numbers::pi_v<double> / 8;
    for (int i = 0; i < 8; ++i)
        v.push_back({c.x + r * std::cos(i * step), c.y + r * std::sin(i * step)});
}

template<IsNumber T>
double Octagon<T>::shoelace(size_t i) const {
    if (v.size() < 3) return 0;
    if (i + 1 >= v.size())
        return v.back().x * v.front().y - v.front().x * v.back().y;
    return v[i].x * v[i + 1].y - v[i + 1].x * v[i].y + shoelace(i + 1);
}

template<IsNumber T>
T Octagon<T>::Area() const { return std::abs(shoelace(0)) * 0.5; }

template<IsNumber T>
Point<T> Octagon<T>::Center() const {
    double sx = 0, sy = 0;
    for (auto& p : v) { sx += p.x; sy += p.y; }
    return {sx / v.size(), sy / v.size()};
}

template<IsNumber T>
void Octagon<T>::Print(std::ostream& os) const {
    os << "8-угольник: центр=" << c << ", r=" << r << ", вершины: ";
    for (size_t i = 0; i < v.size(); ++i) {
        os << v[i];
        if (i + 1 != v.size()) os << "; ";
    }
}

template<IsNumber T>
std::size_t Octagon<T>::VertexCount() const { return v.size(); }

template<IsNumber T>
bool Octagon<T>::IsEqual(const Figure<T>& other) const {
    const auto* o = dynamic_cast<const Octagon*>(&other);
    if (!o) return false;
    return std::abs(static_cast<double>(Area()) - static_cast<double>(o->Area())) < 1e-5;
}

template<IsNumber T>
std::unique_ptr<Figure<T>> Octagon<T>::Clone() const {
    return std::make_unique<Octagon<T>>(*this);
}

template class Octagon<double>;
