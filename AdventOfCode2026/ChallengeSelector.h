#pragma once

#include <memory>

class IChallenge;

// Returns a fresh challenge for the given day (1-based).
// Throws std::invalid_argument when the day is outside 1-25 and
// std::logic_error when the day exists but has no implementation yet.
std::unique_ptr<IChallenge> createChallenge(int day);
