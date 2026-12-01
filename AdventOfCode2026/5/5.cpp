#include "5.h"

#include "../Helpers/Utilities.h"
#include "../PuzzleInput.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace
{
	using Range = std::pair<unsigned long long, unsigned long long>;

	struct Puzzle
	{
		std::vector<Range> ranges;
		std::vector<unsigned long long> ids;
	};

	Puzzle parse(const PuzzleInput& input)
	{
		Puzzle puzzle;
		const auto& lines = input.lines();

		std::size_t index = 0;
		while (index < lines.size() && !lines[index].empty())
		{
			const auto bounds = Util::split(lines[index], "-");
			puzzle.ranges.emplace_back(std::stoull(bounds.at(0)), std::stoull(bounds.at(1)));
			++index;
		}

		for (++index; index < lines.size(); ++index)
		{
			if (!lines[index].empty())
				puzzle.ids.push_back(std::stoull(lines[index]));
		}

		return puzzle;
	}

	std::vector<Range> mergeRanges(std::vector<Range> ranges)
	{
		std::sort(ranges.begin(), ranges.end());

		std::vector<Range> merged;

		for (const auto& range : ranges)
		{
			if (merged.empty() || range.first > merged.back().second)
			{
				merged.push_back(range);
			}
			else
			{
				merged.back().second = std::max(merged.back().second, range.second);
			}
		}

		return merged;
	}

	bool contains(const std::vector<Range>& ranges, unsigned long long id)
	{
		return std::any_of(ranges.begin(), ranges.end(), [id](const Range& range)
			{
				return id >= range.first && id <= range.second;
			});
	}
}

std::string Day5::runPart1(const PuzzleInput& input)
{
	const auto puzzle = parse(input);
	const auto ranges = mergeRanges(puzzle.ranges);

	unsigned long long result = 0;

	for (const auto id : puzzle.ids)
	{
		if (contains(ranges, id))
			++result;
	}

	return std::to_string(result);
}

std::string Day5::runPart2(const PuzzleInput& input)
{
	const auto puzzle = parse(input);
	const auto ranges = mergeRanges(puzzle.ranges);

	unsigned long long result = 0;

	for (const auto& [start, end] : ranges)
		result += end - start + 1;

	return std::to_string(result);
}
