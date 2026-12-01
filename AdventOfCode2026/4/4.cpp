#include "4.h"

#include "../Helpers/InputTransformer.h"
#include "../Helpers/Utilities.h"
#include "../PuzzleInput.h"

#include <string>
#include <utility>
#include <vector>

namespace
{
	bool canBePickedUp(const std::vector<std::vector<char>>& grid, int row, int column)
	{
		int adjacentRolls = 0;

		for (int deltaRow = -1; deltaRow <= 1; ++deltaRow)
		{
			for (int deltaColumn = -1; deltaColumn <= 1; ++deltaColumn)
			{
				if (deltaRow == 0 && deltaColumn == 0)
					continue;

				const std::pair<int, int> neighbor{ row + deltaRow, column + deltaColumn };

				if (!Util::isInBounds(neighbor, grid))
					continue;

				if (grid.at(neighbor.first).at(neighbor.second) == '@' && ++adjacentRolls == 4)
					return false;
			}
		}

		return true;
	}
}

std::string Day4::runPart1(const PuzzleInput& input)
{
	const auto grid = ToCharGrid(input);

	int result = 0;

	for (std::size_t row = 0; row < grid.size(); ++row)
	{
		for (std::size_t column = 0; column < grid[row].size(); ++column)
		{
			if (grid[row][column] == '@' && canBePickedUp(grid, static_cast<int>(row), static_cast<int>(column)))
				++result;
		}
	}

	return std::to_string(result);
}

std::string Day4::runPart2(const PuzzleInput& input)
{
	auto grid = ToCharGrid(input);

	int result = 0;
	bool removedAny = true;

	while (removedAny)
	{
		removedAny = false;

		for (std::size_t row = 0; row < grid.size(); ++row)
		{
			for (std::size_t column = 0; column < grid[row].size(); ++column)
			{
				if (grid[row][column] != '@')
					continue;

				if (!canBePickedUp(grid, static_cast<int>(row), static_cast<int>(column)))
					continue;

				grid[row][column] = '.';
				++result;
				removedAny = true;
			}
		}
	}

	return std::to_string(result);
}
