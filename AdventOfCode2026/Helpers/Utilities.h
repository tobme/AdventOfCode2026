#pragma once

#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace Util
{
	template <typename T>
	T parse(const std::string& value)
	{
		if constexpr (std::is_same_v<T, char>)
		{
			if (value.empty())
				throw std::invalid_argument("Cannot parse a char from an empty string");
			return value.front();
		}
		else if constexpr (std::is_same_v<T, int>)
			return std::stoi(value);
		else if constexpr (std::is_same_v<T, long long>)
			return std::stoll(value);
		else if constexpr (std::is_same_v<T, unsigned long long>)
			return std::stoull(value);
		else if constexpr (std::is_same_v<T, double>)
			return std::stod(value);
		else
			static_assert(sizeof(T) == 0, "Util::parse<T> has no implementation for this type");
	}

	std::vector<std::string> split(const std::string& value, const std::string& delimiter);

	bool isInBounds(const std::pair<int, int>& position, const std::vector<std::vector<char>>& grid);

	int random(int start, int end);

	void print(const std::vector<std::vector<char>>& grid, const std::pair<int, int>& position);
}
