#pragma once

#include <optional>
#include <string>
#include <vector>

// All puzzle input for a single day, read once and shared read-only by both
// parts. This replaces the old IInput/std::fstream inheritance (and the
// "remember to rewind the stream" contract between part 1 and part 2).
class PuzzleInput
{
public:
	PuzzleInput() = default;
	explicit PuzzleInput(std::vector<std::string> lines);

	static std::optional<PuzzleInput> loadFromFile(const std::string& path);

	const std::vector<std::string>& lines() const;

private:
	std::vector<std::string> m_lines;
};
