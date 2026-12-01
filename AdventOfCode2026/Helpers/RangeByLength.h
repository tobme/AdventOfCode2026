#pragma once

template <typename T>
class RangeByLength
{
public:
	RangeByLength(T start, unsigned long length);

	T getStartValue() const;
	unsigned long getLength() const;

private:
	T start{};
	unsigned long length = 0;
};

template <typename T>
RangeByLength<T> findIntersection(const RangeByLength<T>& first, const RangeByLength<T>& second);
