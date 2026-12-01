#include "RangeByLength.h"

#include <algorithm>

template <typename T>
RangeByLength<T>::RangeByLength(T start, unsigned long length) : start(start), length(length)
{
}

template <typename T>
T RangeByLength<T>::getStartValue() const
{
	return start;
}

template <typename T>
unsigned long RangeByLength<T>::getLength() const
{
	return length;
}

template <typename T>
RangeByLength<T> findIntersection(const RangeByLength<T>& first, const RangeByLength<T>& second)
{
	const T intersectionStart = std::max(first.getStartValue(), second.getStartValue());
	const T intersectionEnd = std::min(
		first.getStartValue() + static_cast<T>(first.getLength()),
		second.getStartValue() + static_cast<T>(second.getLength()));

	if (intersectionEnd <= intersectionStart)
		return RangeByLength<T>(intersectionStart, 0);

	return RangeByLength<T>(intersectionStart, static_cast<unsigned long>(intersectionEnd - intersectionStart));
}

template class RangeByLength<int>;
