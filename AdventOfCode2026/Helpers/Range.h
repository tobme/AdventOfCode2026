#pragma once

template <typename T>
class Range
{
public:
	Range() = default;
	Range(T start, T end);

	T start{};
	T end{};

	// Absolute length of the interval.
	T getLength() const;
};

// Returns the overlapping interval. If the ranges do not overlap the returned
// start is greater than the returned end (isEmpty() == true).
template <typename T>
Range<T> findIntersection(const Range<T>& first, const Range<T>& second);
