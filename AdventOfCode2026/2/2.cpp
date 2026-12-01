#include "2.h"

#include "../Helpers/Utilities.h"
#include "../PuzzleInput.h"

#include <string>
#include <utility>
#include <vector>

namespace
{
	using Range = std::pair<unsigned long long, unsigned long long>;

	std::vector<Range> parseRanges(const PuzzleInput& input)
	{
		std::vector<Range> ranges;

		if (input.lines().empty())
			return ranges;

		for (const auto& token : Util::split(input.lines().front(), ","))
		{
			const auto bounds = Util::split(token, "-");
			ranges.emplace_back(std::stoull(bounds.at(0)), std::stoull(bounds.at(1)));
		}

		return ranges;
	}

	bool isValidPart1(const std::string& number)
	{
		if (number.empty() || number.front() == '0')
			return false;

		if (number.size() % 2 != 0)
			return true;

		const auto half = number.size() / 2;
		return number.substr(0, half) != number.substr(half);
	}

	bool isValidPart2(const std::string& number)
	{
		if (number.empty() || number.front() == '0')
			return false;

		for (std::size_t length = 1; length <= number.size() / 2; ++length)
		{
			// A repetition must tile the whole number; otherwise a trailing
			// partial block would always make the check pass.
			if (number.size() % length != 0)
				continue;

			const auto pattern = number.substr(0, length);
			bool repeats = true;

			for (std::size_t position = length; position < number.size(); position += length)
			{
				if (number.compare(position, length, pattern) != 0)
				{
					repeats = false;
					break;
				}
			}

			if (repeats)
				return false;
		}

		return true;
	}

	std::string solve(const PuzzleInput& input, bool (*isValid)(const std::string&))
	{
		unsigned long long result = 0;

		for (const auto& [start, end] : parseRanges(input))
		{
			for (unsigned long long number = start; number <= end; ++number)
			{
				if (!isValid(std::to_string(number)))
					result += number;
			}
		}

		return std::to_string(result);
	}
}

std::string Day2::runPart1(const PuzzleInput& input)
{
	return solve(input, isValidPart1);
}

std::string Day2::runPart2(const PuzzleInput& input)
{
	return solve(input, isValidPart2);
}
