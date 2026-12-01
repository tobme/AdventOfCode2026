#include "ChallengeSelector.h"

#include <array>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>

#include "1/1.h"
#include "2/2.h"
#include "3/3.h"
#include "4/4.h"
#include "5/5.h"
#include "6/6.h"
#include "7/7.h"
#include "8/8.h"
#include "9/9.h"
#include "10/10.h"
#include "11/11.h"
#include "12/12.h"

namespace
{
	using ChallengeFactory = std::function<std::unique_ptr<IChallenge>()>;

	const std::array<ChallengeFactory, 25> factories{
		[] { return std::make_unique<Day1>(); },
		[] { return std::make_unique<Day2>(); },
		[] { return std::make_unique<Day3>(); },
		[] { return std::make_unique<Day4>(); },
		[] { return std::make_unique<Day5>(); },
		[] { return std::make_unique<Day6>(); },
		[] { return std::make_unique<Day7>(); },
		[] { return std::make_unique<Day8>(); },
		[] { return std::make_unique<Day9>(); },
		[] { return std::make_unique<Day10>(); },
		[] { return std::make_unique<Day11>(); },
		[] { return std::make_unique<Day12>(); },
	};
}

std::unique_ptr<IChallenge> createChallenge(int day)
{
	if (day < 1 || day > static_cast<int>(factories.size()))
		throw std::invalid_argument("Day must be between 1 and 25 (got " + std::to_string(day) + ")");

	const auto& factory = factories[day - 1];
	if (!factory)
		throw std::logic_error("Day " + std::to_string(day) + " is not implemented yet");

	return factory();
}
