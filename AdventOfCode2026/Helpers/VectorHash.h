#pragma once

#include <cstddef>
#include <functional>
#include <vector>

template <typename T, typename Allocator = std::allocator<T>>
struct vector_hash
{
	std::size_t operator()(const std::vector<T, Allocator>& value) const noexcept
	{
		std::size_t seed = 0;
		for (const auto& element : value)
		{
			seed ^= std::hash<T>{}(element) + static_cast<std::size_t>(0x9e3779b9u) + (seed << 6) + (seed >> 2);
		}
		return seed;
	}
};
