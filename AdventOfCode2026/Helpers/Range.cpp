#include "Range.h"

#include <algorithm>

template <typename T>
Range<T>::Range(T start, T end) : start(start), end(end)
{
}

template <typename T>
T Range<T>::getLength() const
{
	return end >= start ? static_cast<T>(end - start) : static_cast<T>(start - end);
}

template <typename T>
Range<T> findIntersection(const Range<T>& first, const Range<T>& second)
{
	return Range<T>(
		std::max(first.start, second.start),
		std::min(first.end, second.end));
}

template class Range<int>;
template class Range<unsigned int>;
