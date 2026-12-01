#pragma once

#include <cstddef>
#include <functional>

class Point
{
public:
	Point() = default;
	Point(int x, int y);

	double pythDistance(const Point& other) const;

	int distance(const Point& other) const;

	Point operator+(const Point& other) const;

	bool operator==(const Point& other) const;

	int x = 0;
	int y = 0;
};

struct PointHashFunction
{
	std::size_t operator()(const Point& point) const noexcept
	{
		std::size_t seed = std::hash<int>{}(point.x);
		seed ^= std::hash<int>{}(point.y) + static_cast<std::size_t>(0x9e3779b9u) + (seed << 6) + (seed >> 2);
		return seed;
	}
};
