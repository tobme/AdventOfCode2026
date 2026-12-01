#include "10.h"

#include "../Helpers/Utilities.h"
#include "../PuzzleInput.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
	using Presses = long long;

	struct Machine
	{
		std::vector<std::vector<int>> buttons;
		std::vector<int> targets;
	};

	struct LightState
	{
		std::string lights;
		Presses presses;
	};

	struct LightStateCompare
	{
		bool operator()(const LightState& lhs, const LightState& rhs) const
		{
			return lhs.presses > rhs.presses;
		}
	};

	// Recursive solver with pruning. `best` is the best total found so far.
	void solve(const Machine& machine, std::size_t buttonIndex, Presses currentTotal, std::vector<int>& state, Presses& best)
	{
		if (currentTotal >= best)
			return;

		if (buttonIndex == machine.buttons.size())
		{
			if (state == machine.targets)
				best = currentTotal;
			return;
		}

		const auto& button = machine.buttons[buttonIndex];

		int maxPresses = std::numeric_limits<int>::max();
		for (const int counter : button)
			maxPresses = std::min(maxPresses, machine.targets[counter] - state[counter]);

		for (int presses = maxPresses; presses >= 0; --presses)
		{
			for (const int counter : button)
				state[counter] += presses;

			solve(machine, buttonIndex + 1, currentTotal + presses, state, best);

			for (const int counter : button)
				state[counter] -= presses;
		}
	}

	std::vector<int> parseNumbers(const std::string& text)
	{
		std::string cleaned;

		for (const char c : text)
		{
			if (std::isdigit(static_cast<unsigned char>(c)) || c == ',')
				cleaned += c;
		}

		std::replace(cleaned.begin(), cleaned.end(), ',', ' ');

		std::vector<int> numbers;
		std::stringstream stream(cleaned);
		int number = 0;

		while (stream >> number)
			numbers.push_back(number);

		return numbers;
	}

	Machine parseMachine(const std::string& line)
	{
		Machine machine;

		const auto targetPosition = line.find('{');
		if (targetPosition == std::string::npos)
			return machine;

		machine.targets = parseNumbers(line.substr(targetPosition));

		std::stringstream stream(line.substr(0, targetPosition));
		std::string part;

		while (stream >> part)
		{
			if (!part.empty() && part.front() == '(')
				machine.buttons.push_back(parseNumbers(part));
		}

		return machine;
	}
}

std::string Day10::runPart1(const PuzzleInput& input)
{
	unsigned long long result = 0;

	for (const auto& line : input.lines())
	{
		const auto tokens = Util::split(line, " ");
		if (tokens.empty())
			continue;

		std::string goal;
		for (const char c : tokens.front())
		{
			if (c == '[' || c == ']')
				continue;
			goal += c == '#' ? '1' : '0';
		}

		std::vector<std::vector<int>> buttons;
		for (std::size_t i = 1; i + 1 < tokens.size(); ++i)
			buttons.push_back(parseNumbers(tokens[i]));

		std::priority_queue<LightState, std::vector<LightState>, LightStateCompare> queue;
		queue.push({ std::string(goal.size(), '0'), 0 });

		std::unordered_set<std::string> seen;

		while (!queue.empty())
		{
			const LightState current = queue.top();
			queue.pop();

			if (!seen.insert(current.lights).second)
				continue;

			if (current.lights == goal)
			{
				result += current.presses;
				break;
			}

			for (const auto& button : buttons)
			{
				auto lights = current.lights;

				for (const int light : button)
					lights.at(light) = lights.at(light) == '1' ? '0' : '1';

				queue.push({ std::move(lights), current.presses + 1 });
			}
		}
	}

	return std::to_string(result);
}

std::string Day10::runPart2(const PuzzleInput& input)
{
	unsigned long long result = 0;

	for (const auto& line : input.lines())
	{
		if (line.find('{') == std::string::npos)
			continue;

		const auto machine = parseMachine(line);

		Presses best = std::numeric_limits<Presses>::max();
		std::vector<int> state(machine.targets.size(), 0);

		solve(machine, 0, 0, state, best);

		if (best != std::numeric_limits<Presses>::max())
			result += best;
	}

	return std::to_string(result);
}
