#pragma once

#include <string>

class PuzzleInput;

class IChallenge
{
public:
	virtual ~IChallenge() = default;

	virtual std::string runPart1(const PuzzleInput& input) = 0;
	virtual std::string runPart2(const PuzzleInput& input) = 0;
};
