#include "Point.h"

#include <cmath>
#include <cstdlib>

Point::Point(int x, int y) : x(x), y(y)
{
}

double Point::pythDistance(const Point& other) const
{
	return std::hypot(static_cast<double>(x - other.x), static_cast<double>(y - other.y));
}

int Point::distance(const Point& other) const
{
	return std::abs(x - other.x) + std::abs(y - other.y);
}

Point Point::operator+(const Point& other) const
{
	return Point(x + other.x, y + other.y);
}

bool Point::operator==(const Point& other) const
{
	return x == other.x && y == other.y;
}
