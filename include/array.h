#pragma once
#include <cstddef>
#include <iostream>
#include <utility>
#include <memory>

template<class T>
class Array {
public:
    Array() : sz(0), cap(0), data(nullptr) {}
    ~Array() { delete[] data; }

    void PushBack(const T& x) {
        if (sz == cap) Grow();
        data[sz++] = x;
    }

    void PushBack(T&& x) {
        if (sz == cap) Grow();
        data[sz++] = std::move(x);
    }

    void Erase(std::size_t idx) {
        if (idx >= sz) return;
        for (std::size_t i = idx; i + 1 < sz; ++i) data[i] = std::move(data[i + 1]);
        --sz;
    }

    std::size_t Size() const { return sz; }
    T& operator[](std::size_t i) { return data[i]; }
    const T& operator[](std::size_t i) const { return data[i]; }

private:
    std::size_t sz, cap;
    T* data;

    void Grow() {
        std::size_t newCap = cap ? cap * 2 : 2;
        T* tmp = new T[newCap];
        for (std::size_t i = 0; i < sz; ++i) tmp[i] = std::move(data[i]);
        delete[] data;
        data = tmp;
        cap = newCap;
    }
};

template<class T>
double SumAreasValues(const Array<T>& a, std::size_t i = 0) {
    if (i >= a.Size()) return 0;
    return static_cast<double>(a[i]) + SumAreasValues(a, i + 1);
}

template<class T>
double SumAreasPtrs(const Array<std::shared_ptr<T>>& a, std::size_t i = 0) {
    if (i >= a.Size()) return 0;
    return static_cast<double>(*a[i]) + SumAreasPtrs(a, i + 1);
}
