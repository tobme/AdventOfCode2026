#include "DataInput.h"

#include <iostream>
#include <vector>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace
{
	std::filesystem::path executableDirectory()
	{
#if defined(_WIN32)
		char buffer[MAX_PATH]{};
		const DWORD length = GetModuleFileNameA(nullptr, buffer, MAX_PATH);
		if (length > 0 && length < MAX_PATH)
			return std::filesystem::path(buffer).parent_path();
#endif
		return {};
	}

	std::vector<std::filesystem::path> candidateRoots()
	{
		std::vector<std::filesystem::path> roots;
		std::error_code error;

		for (const auto& start : { std::filesystem::current_path(error), executableDirectory() })
		{
			for (auto base = start; !base.empty();)
			{
				roots.push_back(base);
				// The solution keeps the puzzle folders next to the .vcxproj.
				roots.push_back(base / "AdventOfCode2026");

				const auto parent = base.parent_path();
				if (parent == base)
					break;
				base = parent;
			}
		}

		return roots;
	}
}

std::optional<std::filesystem::path> findProjectFile(const std::string& relativePath)
{
	std::error_code error;

	for (const auto& root : candidateRoots())
	{
		const auto candidate = root / relativePath;

		if (std::filesystem::is_regular_file(candidate, error))
			return candidate;
	}

	return std::nullopt;
}

std::optional<PuzzleInput> fetchData(int day, DataInputEnvironment environment)
{
	const std::string fileName = environment == DataInputEnvironment::TEST_DATA ? "TestData.txt" : "InputData.txt";

	const auto path = findProjectFile(std::to_string(day) + "/" + fileName);
	if (!path)
		return std::nullopt;

	auto input = PuzzleInput::loadFromFile(path->string());

	if (!input)
		std::cerr << "Error opening file: " << path->string() << std::endl;

	return input;
}
