#include "InputTransformer.h"

std::vector<std::vector<char>> ToCharGrid(const PuzzleInput& input)
{
	std::vector<std::vector<char>> grid;
	grid.reserve(input.lines().size());

	for (const auto& line : input.lines())
		grid.emplace_back(line.begin(), line.end());

	return grid;
}
