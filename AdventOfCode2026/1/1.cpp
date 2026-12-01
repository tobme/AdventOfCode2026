#include "1.h"

#include "../PuzzleInput.h"

#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>

std::string Day1::runPart1(const PuzzleInput& input)
{
	std::unordered_map<int, int> nums;

	for (const auto& line : input.lines())
		nums[std::stoi(line)] += 1;

	std::vector<std::pair<int, int>> res;

	for (const auto& num : nums)
		res.push_back(num);

	std::sort(res.begin(), res.end(), [](const auto& t1, const auto& t2){ return t1.second > t2.second; });

	int fin = res[0].first * res[1].first * res[2].first;

	return std::to_string(fin);
}

std::string Day1::runPart2(const PuzzleInput& input)
{
	std::unordered_map<int, int> nums;

	for (const auto& line : input.lines())
		nums[std::stoi(line)] += 1;

	std::vector<std::pair<int, int>> res;

	for (const auto& num : nums)
		res.push_back(num);

	std::sort(res.begin(), res.end(), [](const auto& t1, const auto& t2) { return t1.second < t2.second; });

	int fin = res[0].first * res[1].first * res[2].first;

	return std::to_string(fin);
}
