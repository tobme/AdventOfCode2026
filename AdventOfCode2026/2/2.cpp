#include "2.h"

#include "../Helpers/Utilities.h"
#include "../PuzzleInput.h"

#include <string>
#include <utility>
#include <vector>
#include<unordered_map>

std::string Day2::runPart1(const PuzzleInput& input)
{
	std::unordered_map<char, std::unordered_map<char, int>> mapDist;

	std::string pattern = { "roygbv" };

	for (int i = 0; i < pattern.size(); i++)
	{
		int j = i + 1;
		int step = 1;

		if (j == pattern.size())
			j = 0;

		while (true)
		{
			mapDist[pattern.at(i)][pattern.at(j)] = step;
			step++;

			if (j == i)
				break;

			j++;

			if (j == pattern.size())
				j = 0;
		}
	}

	auto instr = input.lines();

	char pos = 'r';

	int score = 0;

	for (char c : instr.front())
	{
		score += mapDist[pos][c];
		pos = c;
	}

	return std::to_string(score);

}

std::string Day2::runPart2(const PuzzleInput& input)
{
	char pos = 'r';

	std::string pattern = { "roygbv" };

	auto& instr = input.lines();

	std::string instr2 = instr.front();
	int steps = 0;

	for (auto it = instr2.begin(); it != instr2.end(); ++it)
	{
		auto patternPos = pattern.find_first_of(pos);

		if (patternPos != std::string::npos)
		{
			for (int i = 0; i < pattern.size(); i++)
			{
				auto found = instr2.find_first_of(pattern.at(patternPos), steps);

				if (found != std::string::npos)
				{
					auto temp = *it;
					*it = *(instr2.begin() + found);
					*(instr2.begin() + found) = temp;

					break;
				}
				else
				{
					patternPos--;
					if (patternPos == std::string::npos)
						patternPos = pattern.size() - 1;
				}
			}
		}
		steps++;
		pos = *it;
	}



	std::unordered_map<char, std::unordered_map<char, int>> mapDist;

	for (int i = 0; i < pattern.size(); i++)
	{
		int j = i + 1;
		int step = 1;

		if (j == pattern.size())
			j = 0;

		while (true)
		{
			mapDist[pattern.at(i)][pattern.at(j)] = step;
			step++;

			if (j == i)
				break;

			j++;

			if (j == pattern.size())
				j = 0;
		}
	}

	pos = 'r';

	int score = 0;

	for (char c : instr2)
	{
		score += mapDist[pos][c];
		pos = c;
	}

	return std::to_string(score);
}
