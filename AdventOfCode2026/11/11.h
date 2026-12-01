#pragma once

#include "../IChallenge.h"

class Day11 : public IChallenge
{
public:
	std::string runPart1(const PuzzleInput& input) override;
	std::string runPart2(const PuzzleInput& input) override;
};
