#include "pentagon.h"
#include "hexagon.h"
#include "octagon.h"
#include "array.h"

template class Array<std::shared_ptr<Figure<double>>>;
template double SumAreasPtrs(const Array<std::shared_ptr<Figure<double>>>&, std::size_t);
