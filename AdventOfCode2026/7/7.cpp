#include "7.h"

#include "../Helpers/PairHash.h"
#include "../PuzzleInput.h"

#include <cstddef>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace
{
	using Position = std::pair<int, int>;
	using Splits = std::unordered_set<Position, pair_hash>;
	using Memory = std::unordered_map<Position, unsigned long long, pair_hash>;

	struct Puzzle
	{
		Position start{};
		int height = 0;
		Splits splits;
	};

	Puzzle parse(const PuzzleInput& input)
	{
		Puzzle puzzle;

		for (std::size_t row = 0; row < input.lines().size(); ++row)
		{
			const auto& line = input.lines()[row];

			for (std::size_t column = 0; column < line.size(); ++column)
			{
				if (line[column] == 'S')
					puzzle.start = { static_cast<int>(row), static_cast<int>(column) };
				else if (line[column] == '^')
					puzzle.splits.insert({ static_cast<int>(row), static_cast<int>(column) });
			}
		}

		puzzle.height = static_cast<int>(input.lines().size());
		return puzzle;
	}

	int findNextSplit(const Splits& splits, Splits& usedSplits, const Position& position, int maxHeight)
	{
		Position current = position;
		++current.first;

		while (current.first <= maxHeight)
		{
			if (usedSplits.contains(current))
				return 0;

			if (splits.contains(current))
			{
				usedSplits.insert(current);
				return 1
					+ findNextSplit(splits, usedSplits, { current.first, current.second - 1 }, maxHeight)
					+ findNextSplit(splits, usedSplits, { current.first, current.second + 1 }, maxHeight);
			}

			++current.first;
		}

		return 0;
	}

	unsigned long long findNextSplit2(const Splits& splits, Memory& memory, const Position& position, int maxHeight)
	{
		Position current = position;
		++current.first;

		while (current.first <= maxHeight)
		{
			if (const auto it = memory.find(current); it != memory.end())
				return it->second;

			if (splits.contains(current))
			{
				const unsigned long long result =
					findNextSplit2(splits, memory, { current.first, current.second - 1 }, maxHeight) +
					findNextSplit2(splits, memory, { current.first, current.second + 1 }, maxHeight);

				memory.emplace(current, result);
				return result;
			}

			++current.first;
		}

		return 1;
	}
}

std::string Day7::runPart1(const PuzzleInput& input)
{
	const auto puzzle = parse(input);
	Splits usedSplits;

	return std::to_string(findNextSplit(puzzle.splits, usedSplits, puzzle.start, puzzle.height));
}

std::string Day7::runPart2(const PuzzleInput& input)
{
	const auto puzzle = parse(input);
	Memory memory;

	return std::to_string(findNextSplit2(puzzle.splits, memory, puzzle.start, puzzle.height));
}
