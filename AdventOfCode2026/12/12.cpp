#include "12.h"

#include "../Helpers/PairHash.h"
#include "../PuzzleInput.h"

#include <cstddef>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
	class Present
	{
	public:
		std::unordered_set<std::pair<int, int>, pair_hash> positions;
	};

	std::vector<Present> parsePresents(const PuzzleInput& input)
	{
		std::vector<Present> presents;
		const auto& lines = input.lines();

		std::size_t index = 0;
		while (index < lines.size())
		{
			if (lines[index].find('x') != std::string::npos)
				break;

			// The line we just consumed is the "N:" header of the shape.
			++index;

			Present present;
			int row = 0;

			while (index < lines.size() && !lines[index].empty())
			{
				const auto& line = lines[index];

				for (std::size_t column = 0; column < line.size(); ++column)
				{
					if (line[column] == '#')
						present.positions.insert({ static_cast<int>(column), row });
				}

				++row;
				++index;
			}

			if (index < lines.size() && lines[index].empty())
				++index;

			presents.push_back(std::move(present));
		}

		return presents;
	}
}

std::string Day12::runPart1(const PuzzleInput& input)
{
	const auto presents = parsePresents(input);
	(void)presents;

	return "";
}

std::string Day12::runPart2(const PuzzleInput& input)
{
	(void)input;
	return "";
}
