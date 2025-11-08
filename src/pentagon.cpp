#include "pentagon.h"

template<IsNumber T>
Pentagon<T>::Pentagon() : c{0, 0}, r(1) { build(); }

template<IsNumber T>
Pentagon<T>::Pentagon(Point<T> cc, T rr) : c(cc), r(rr) { build(); }

template<IsNumber T>
Pentagon<T>::Pentagon(std::istream& is) {
    std::cout << "Введите cx cy R для 5-угольника: ";
    is >> c.x >> c.y >> r;
    build();
}

template<IsNumber T>
void Pentagon<T>::build() {
    v.clear();
    double step = 2 * std::numbers::pi_v<double> / 5;
    for (int i = 0; i < 5; ++i)
        v.push_back({c.x + r * std::cos(i * step), c.y + r * std::sin(i * step)});
}

template<IsNumber T>
double Pentagon<T>::shoelace(size_t i) const {
    if (v.size() < 3) return 0;
    if (i + 1 >= v.size())
        return v.back().x * v.front().y - v.front().x * v.back().y;
    return v[i].x * v[i + 1].y - v[i + 1].x * v[i].y + shoelace(i + 1);
}

template<IsNumber T>
T Pentagon<T>::Area() const { return std::abs(shoelace(0)) * 0.5; }

template<IsNumber T>
Point<T> Pentagon<T>::Center() const {
    double sx = 0, sy = 0;
    for (auto& p : v) { sx += p.x; sy += p.y; }
    return {sx / v.size(), sy / v.size()};
}

template<IsNumber T>
void Pentagon<T>::Print(std::ostream& os) const {
    os << "5-угольник: центр=" << c << ", r=" << r << ", вершины: ";
    for (size_t i = 0; i < v.size(); ++i) {
        os << v[i];
        if (i + 1 != v.size()) os << "; ";
    }
}

template<IsNumber T>
std::size_t Pentagon<T>::VertexCount() const { return v.size(); }

template<IsNumber T>
bool Pentagon<T>::IsEqual(const Figure<T>& other) const {
    const auto* o = dynamic_cast<const Pentagon*>(&other);
    if (!o) return false;
    return std::abs(static_cast<double>(Area()) - static_cast<double>(o->Area())) < 1e-5;
}

template<IsNumber T>
std::unique_ptr<Figure<T>> Pentagon<T>::Clone() const {
    return std::make_unique<Pentagon<T>>(*this);
}

template class Pentagon<double>;
