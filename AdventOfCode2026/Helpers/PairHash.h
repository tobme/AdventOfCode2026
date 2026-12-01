#pragma once

#include <cstddef>
#include <functional>
#include <utility>

struct pair_hash
{
	std::size_t operator()(const std::pair<int, int>& value) const noexcept
	{
		std::size_t seed = std::hash<int>{}(value.first);
		seed ^= std::hash<int>{}(value.second) + static_cast<std::size_t>(0x9e3779b9u) + (seed << 6) + (seed >> 2);
		return seed;
	}
};
