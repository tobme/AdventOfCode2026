#include "ChallengeSelector.h"
#include "DataInput.h"
#include "IChallenge.h"
#include "PuzzleInput.h"

#include <chrono>
#include <ctime>
#include <exception>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>

namespace
{
	constexpr int kFirstDay = 1;
	constexpr int kLastDay = 25;

	std::string currentDay()
	{
		const std::time_t now = std::time(nullptr);
		std::tm local{};
#if defined(_MSC_VER)
		localtime_s(&local, &now);
#else
		localtime_r(&now, &local);
#endif
		return std::to_string(local.tm_mday);
	}

	int parseDay(const std::string& text)
	{
		std::size_t parsed = 0;
		const int day = std::stoi(text, &parsed);

		if (parsed != text.size())
			throw std::invalid_argument("Invalid day: " + text);

		return day;
	}

	void runChallenge(int day, const std::string& label, const PuzzleInput& input)
	{
		auto challenge = createChallenge(day);

		const auto begin = std::chrono::steady_clock::now();
		const std::string answerPart1 = challenge->runPart1(input);
		const auto part1Done = std::chrono::steady_clock::now();
		const std::string answerPart2 = challenge->runPart2(input);
		const auto end = std::chrono::steady_clock::now();

		const auto part1Ms = std::chrono::duration_cast<std::chrono::milliseconds>(part1Done - begin).count();
		const auto part2Ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - part1Done).count();

		std::cout << "[" << label << "] Part 1: " << answerPart1 << " (" << part1Ms << " ms)\n"
			<< "[" << label << "] Part 2: " << answerPart2 << " (" << part2Ms << " ms)\n";
	}

	int runDay(int day, bool reportMissing = true)
	{
		const auto testInput = fetchData(day, DataInputEnvironment::TEST_DATA);
		const auto realInput = fetchData(day, DataInputEnvironment::REAL_DATA);

		if (!testInput && !realInput)
		{
			if (reportMissing)
			{
				std::cerr << "Day " << day << ": no input found (looked for "
					<< day << "/TestData.txt and " << day << "/InputData.txt)\n";
			}
			return 2;
		}

		std::cout << "=== Day " << day << " ===\n";

		try
		{
			if (testInput)
				runChallenge(day, "test", *testInput);

			if (realInput)
				runChallenge(day, "real", *realInput);
		}
		catch (const std::exception& e)
		{
			std::cerr << "Day " << day << ": " << e.what() << '\n';
			return 1;
		}

		return 0;
	}

	int runChecks()
	{
		const auto expectedPath = findProjectFile("tests/ExpectedAnswers.txt");

		if (!expectedPath)
		{
			std::cerr << "Could not find tests/ExpectedAnswers.txt\n";
			return 1;
		}

		std::ifstream file(expectedPath->string());
		if (!file)
		{
			std::cerr << "Could not open " << expectedPath->string() << '\n';
			return 1;
		}

		std::unordered_map<int, PuzzleInput> inputs;
		std::unordered_map<int, std::unique_ptr<IChallenge>> challenges;
		std::string line;
		int checks = 0;
		int failures = 0;

		while (std::getline(file, line))
		{
			if (line.empty() || line.front() == '#')
				continue;

			std::istringstream lineStream(line);
			int day = 0;
			int part = 0;
			std::string expected;

			if (!(lineStream >> day >> part >> expected))
			{
				std::cerr << "Skipping malformed expectation: " << line << '\n';
				continue;
			}

			try
			{
				if (!challenges.contains(day))
				{
					challenges.emplace(day, createChallenge(day));

					auto input = fetchData(day, DataInputEnvironment::TEST_DATA);
					if (!input)
						throw std::runtime_error("test data missing");

					inputs.emplace(day, std::move(*input));
				}

				auto& challenge = challenges.at(day);
				auto& input = inputs.at(day);

				const std::string actual = part == 1
					? challenge->runPart1(input)
					: challenge->runPart2(input);

				++checks;

				if (actual == expected)
				{
					std::cout << "[check] Day " << day << " part " << part << ": OK (" << actual << ")\n";
				}
				else
				{
					++failures;
					std::cout << "[check] Day " << day << " part " << part << ": FAIL (expected "
						<< expected << ", got " << actual << ")\n";
				}
			}
			catch (const std::exception& e)
			{
				++checks;
				++failures;
				std::cout << "[check] Day " << day << " part " << part << ": ERROR (" << e.what() << ")\n";
			}
		}

		std::cout << checks << " checks, " << failures << " failed\n";
		return failures == 0 ? 0 : 1;
	}
}

int main(int argc, char* argv[])
{
	std::string argument;

	if (argc > 1)
	{
		argument = argv[1];
	}
	else
	{
		std::cout << "Day (1-25, 'c' for current day, 'all' for every day, 'check' to verify test data): ";
		std::cin >> argument;
		std::cout << std::endl;
	}

	if (argument == "c")
		argument = currentDay();

	try
	{
		if (argument == "check" || argument == "--check")
			return runChecks();

		if (argument == "all")
		{
			int failures = 0;

			for (int day = kFirstDay; day <= kLastDay; ++day)
				failures += runDay(day, false) == 1 ? 1 : 0;

			return failures == 0 ? 0 : 1;
		}

		const int day = parseDay(argument);

		if (day < kFirstDay || day > kLastDay)
			throw std::invalid_argument("Day must be between 1 and 25");

		return runDay(day);
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}
}
