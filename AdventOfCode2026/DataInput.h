#pragma once

#include "DataInputEnvironment.h"
#include "PuzzleInput.h"

#include <filesystem>
#include <optional>
#include <string>

// Searches the current directory, its parents, the executable directory and
// the project directory for `relativePath` (for example "3/TestData.txt").
std::optional<std::filesystem::path> findProjectFile(const std::string& relativePath);

// Loads the test data or the real puzzle input for the given day.
// Returns std::nullopt when the file does not exist or cannot be read.
std::optional<PuzzleInput> fetchData(int day, DataInputEnvironment environment);
