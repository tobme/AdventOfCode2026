#include "4.h"

#include "../Helpers/InputTransformer.h"
#include "../Helpers/Utilities.h"
#include "../PuzzleInput.h"

#include <string>
#include <utility>
#include <vector>

std::string getInput(const std::string& input, int step)
{
	if (input.find_first_of('?') == std::string::npos)
		return input;

	std::string res = input;
	const int size = static_cast<int>(res.size());

	for (int r = 0; r < step && r < size; ++r)
	{
		char value = 0;
		for (int i = r; i < size; i += step)
		{
			if (res[i] != '?')
			{
				value = res[i];
				break;
			}
		}

		if (value == 0)
			value = 'r';

		for (int i = r; i < size; i += step)
		{
			if (res[i] == '?')
				res[i] = value;
		}
	}

	return res;
}


int instructions(std::string ogInput, int shortestRes)
{
	int repeatsize = 1;
	int pos = 0;

	std::string instr(1, ogInput.front());

	while (pos < ogInput.size())
	{
		std::string input = getInput(ogInput, repeatsize);
		std::string instrS = input.substr(pos, repeatsize);
		instr = input.substr(0, repeatsize);
		std::string instrRepeat = instr.substr(0, std::min(instr.size(), input.size() - (pos)));

		if (instrS == instrRepeat)
		{
			pos += repeatsize;
		}
		else
		{
			pos = 0;
			repeatsize++;

			if (repeatsize >= shortestRes)
				return shortestRes + 1;
		}
	}

	return repeatsize;
}

std::string Day4::runPart1(const PuzzleInput& input)
{
	
	int res = 0;
	for (auto& s : input.lines())
	{
		std::vector<std::string> inputs;

		inputs.push_back(s);

		int lowest = 9999;
		for (auto& s : inputs)
		{
			int tmp = instructions(s, lowest);
			if (tmp < lowest)
				lowest = tmp;
		}
		res += lowest;
	}

	return std::to_string(res);
}

std::string Day4::runPart2(const PuzzleInput& input)
{
	std::string instr = "";

	for (auto& s : input.lines())
	{
		instr += s;
	}

	int res = instructions(instr, 99999);
	
	return std::to_string(res);
}
