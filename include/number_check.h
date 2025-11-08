#pragma once
#include <type_traits>

template<class T>
concept IsNumber = std::is_arithmetic_v<T>;
