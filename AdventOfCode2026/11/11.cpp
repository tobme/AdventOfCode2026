#include "11.h"

#include "../Helpers/Utilities.h"
#include "../PuzzleInput.h"

#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
	using Paths = std::unordered_map<std::string, std::vector<std::string>>;
	using Memory = std::unordered_map<std::string, unsigned long long>;

	Paths parse(const PuzzleInput& input)
	{
		Paths paths;

		for (const auto& line : input.lines())
		{
			const auto separator = line.find(':');
			if (separator == std::string::npos)
				continue;

			const auto node = line.substr(0, separator);
			std::vector<std::string> outputs;

			for (const auto& output : Util::split(line.substr(separator + 1), " "))
			{
				if (!output.empty())
					outputs.push_back(output);
			}

			paths[node] = std::move(outputs);
		}

		return paths;
	}

	unsigned long long pathFound(const std::string& node, const Paths& paths, Memory& memory)
	{
		if (node == "out")
			return 1;

		if (const auto it = memory.find(node); it != memory.end())
			return it->second;

		unsigned long long result = 0;

		if (const auto it = paths.find(node); it != paths.end())
		{
			for (const auto& next : it->second)
				result += pathFound(next, paths, memory);
		}

		memory.emplace(node, result);
		return result;
	}

	unsigned long long pathFound2(const std::string& node, const Paths& paths, Memory& memory, bool visitedDac, bool visitedFft)
	{
		if (node == "dac")
			visitedDac = true;
		if (node == "fft")
			visitedFft = true;

		if (node == "out")
			return visitedDac && visitedFft;

		const std::string key = node + "-" + std::to_string(visitedDac) + "-" + std::to_string(visitedFft);

		if (const auto it = memory.find(key); it != memory.end())
			return it->second;

		unsigned long long result = 0;

		if (const auto it = paths.find(node); it != paths.end())
		{
			for (const auto& next : it->second)
				result += pathFound2(next, paths, memory, visitedDac, visitedFft);
		}

		memory.emplace(key, result);
		return result;
	}
}

std::string Day11::runPart1(const PuzzleInput& input)
{
	const auto paths = parse(input);
	Memory memory;

	return std::to_string(pathFound("you", paths, memory));
}

std::string Day11::runPart2(const PuzzleInput& input)
{
	const auto paths = parse(input);
	Memory memory;

	return std::to_string(pathFound2("svr", paths, memory, false, false));
}
