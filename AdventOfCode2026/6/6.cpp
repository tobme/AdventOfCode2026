#include "6.h"

#include "../PuzzleInput.h"

#include <cctype>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace
{
	using Value = unsigned long long;

	Value applySign(char sign, const std::vector<Value>& values)
	{
		Value result = sign == '+' ? 0 : 1;

		for (const auto value : values)
			result = sign == '+' ? result + value : result * value;

		return result;
	}
}

std::string Day6::runPart1(const PuzzleInput& input)
{
	std::vector<std::vector<Value>> rows;
	std::vector<char> signs;

	for (const auto& line : input.lines())
	{
		std::vector<Value> row;
		std::string current;

		for (const char c : line)
		{
			if (c == '*' || c == '+')
			{
				signs.push_back(c);
			}
			else if (c == ' ')
			{
				if (!current.empty())
				{
					row.push_back(std::stoull(current));
					current.clear();
				}
			}
			else
			{
				current += c;
			}
		}

		if (!current.empty())
			row.push_back(std::stoull(current));

		if (!row.empty())
			rows.push_back(std::move(row));
	}

	if (rows.empty())
		return "0";

	Value result = 0;

	for (std::size_t column = 0; column < rows.front().size(); ++column)
	{
		std::vector<Value> values;
		values.reserve(rows.size());

		for (const auto& row : rows)
			values.push_back(row.at(column));

		result += applySign(signs.at(column), values);
	}

	return std::to_string(result);
}

std::string Day6::runPart2(const PuzzleInput& input)
{
	const auto& grid = input.lines();

	if (grid.empty())
		return "0";

	char lastKnownSign = ' ';
	Value result = 0;
	std::vector<Value> numbers;

	for (std::size_t column = 0; column < grid.front().size(); ++column)
	{
		std::string digits;

		for (const auto& row : grid)
		{
			if (column >= row.size())
				continue;

			const char c = row[column];

			if (std::isdigit(static_cast<unsigned char>(c)))
				digits += c;
			else if (c == '+' || c == '*')
				lastKnownSign = c;
		}

		if (!digits.empty())
		{
			numbers.push_back(std::stoull(digits));
			continue;
		}

		if (!numbers.empty())
		{
			result += applySign(lastKnownSign, numbers);
			numbers.clear();
		}
	}

	if (!numbers.empty())
		result += applySign(lastKnownSign, numbers);

	return std::to_string(result);
}
