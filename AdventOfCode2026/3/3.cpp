#include "3.h"

#include "../PuzzleInput.h"

#include <cstddef>
#include <string>

namespace
{
	constexpr int kDigitsPart2 = 12;

	// Index of the largest digit in [from, s.size() - reserved).
	std::size_t findLargestIndex(const std::string& digits, std::size_t from, std::size_t reserved)
	{
		std::size_t best = from;

		for (std::size_t i = from; i < digits.size() - reserved; ++i)
		{
			if (digits[i] > digits[best])
				best = i;
		}

		return best;
	}
}

std::string Day3::runPart1(const PuzzleInput& input)
{
	int result = 0;

	for (const auto& line : input.lines())
	{
		if (line.size() < 2)
			continue;

		int largest = 0;
		int secondLargest = 0;

		for (std::size_t i = 0; i < line.size(); ++i)
		{
			const int digit = line[i] - '0';

			if (digit > largest && i != line.size() - 1)
			{
				largest = digit;
				secondLargest = 0;
			}
			else if (digit > secondLargest)
			{
				secondLargest = digit;
			}
		}

		result += largest * 10 + secondLargest;
	}

	return std::to_string(result);
}

std::string Day3::runPart2(const PuzzleInput& input)
{
	unsigned long long result = 0;

	for (const auto& line : input.lines())
	{
		if (line.size() < kDigitsPart2)
			continue;

		std::size_t index = 0;
		unsigned long long value = 0;

		for (int remaining = kDigitsPart2 - 1; remaining >= 0; --remaining)
		{
			index = findLargestIndex(line, index, static_cast<std::size_t>(remaining));
			value = value * 10 + static_cast<unsigned long long>(line[index] - '0');
			++index;
		}

		result += value;
	}

	return std::to_string(result);
}
