#include "PuzzleInput.h"

#include <fstream>
#include <utility>

PuzzleInput::PuzzleInput(std::vector<std::string> lines) : m_lines(std::move(lines))
{
}

std::optional<PuzzleInput> PuzzleInput::loadFromFile(const std::string& path)
{
	std::ifstream file(path);

	if (!file)
		return std::nullopt;

	std::vector<std::string> lines;
	std::string line;

	while (std::getline(file, line))
		lines.push_back(std::move(line));

	return PuzzleInput(std::move(lines));
}

const std::vector<std::string>& PuzzleInput::lines() const
{
	return m_lines;
}
