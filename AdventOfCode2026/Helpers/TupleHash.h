#pragma once

#include <cstddef>
#include <functional>
#include <tuple>
#include <utility>

namespace tuple_hash_detail
{
	inline void combine(std::size_t& seed, std::size_t value) noexcept
	{
		seed ^= value + static_cast<std::size_t>(0x9e3779b9u) + (seed << 6) + (seed >> 2);
	}

	template <typename T>
	std::size_t hashValue(const T& value) noexcept
	{
		return std::hash<T>{}(value);
	}

	template <typename T1, typename T2>
	std::size_t hashValue(const std::pair<T1, T2>& value) noexcept
	{
		std::size_t seed = 0;
		combine(seed, hashValue(value.first));
		combine(seed, hashValue(value.second));
		return seed;
	}
}

struct tuple_hash
{
	template <typename... Ts>
	std::size_t operator()(const std::tuple<Ts...>& value) const noexcept
	{
		std::size_t seed = 0;
		std::apply([&seed](const auto&... elements)
		{
			(tuple_hash_detail::combine(seed, tuple_hash_detail::hashValue(elements)), ...);
		}, value);
		return seed;
	}
};
