#pragma once

#include "../PuzzleInput.h"
#include "Utilities.h"

#include <vector>

// Splits every line on `delimiter` and converts each token. Used for input
// shaped as a matrix of numbers.
template <typename T>
std::vector<std::vector<T>> ToMatrix(const PuzzleInput& input, const std::string& delimiter = " ")
{
	std::vector<std::vector<T>> matrix;
	matrix.reserve(input.lines().size());

	for (const auto& line : input.lines())
	{
		std::vector<T> row;
		for (const auto& token : Util::split(line, delimiter))
		{
			if (!token.empty())
				row.push_back(Util::parse<T>(token));
		}
		matrix.push_back(std::move(row));
	}

	return matrix;
}

// Turns the input into a grid of individual characters (delimiters are not
// used; every character in every line becomes a cell).
std::vector<std::vector<char>> ToCharGrid(const PuzzleInput& input);
