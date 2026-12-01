#include "Utilities.h"

#include <algorithm>
#include <iostream>
#include <random>
#include <utility>

namespace Util
{
	std::vector<std::string> split(const std::string& value, const std::string& delimiter)
	{
		if (delimiter.empty())
			throw std::invalid_argument("Util::split requires a non-empty delimiter");

		std::vector<std::string> result;
		std::size_t start = 0;
		std::size_t end = 0;

		while ((end = value.find(delimiter, start)) != std::string::npos)
		{
			result.push_back(value.substr(start, end - start));
			start = end + delimiter.size();
		}

		result.push_back(value.substr(start));
		return result;
	}

	bool isInBounds(const std::pair<int, int>& position, const std::vector<std::vector<char>>& grid)
	{
		return position.first >= 0 &&
			position.second >= 0 &&
			!grid.empty() &&
			std::cmp_less(position.first, grid.size()) &&
			std::cmp_less(position.second, grid.front().size());
	}

	int random(int start, int end)
	{
		std::random_device device;
		std::mt19937 generator(device());
		std::uniform_int_distribution<int> distribution(start, end);

		return distribution(generator);
	}

	void print(const std::vector<std::vector<char>>& grid, const std::pair<int, int>& position)
	{
		for (std::size_t row = 0; row < grid.size(); ++row)
		{
			for (std::size_t column = 0; column < grid[row].size(); ++column)
			{
				if (std::cmp_equal(row, position.first) && std::cmp_equal(column, position.second))
					std::cout << "P";
				else
					std::cout << grid[row][column];
			}
			std::cout << std::endl;
		}
		std::cout << std::endl;
	}
}
