#include "3.h"

#include "../PuzzleInput.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <tuple>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include "../Helpers/PairHash.h"
#include "../Helpers/TupleHash.h"

std::unordered_set<int> cirlcesFound;

int circle(const std::unordered_set<std::pair<int, int>, pair_hash>& coords, int x, int y, int size)
{
	bool r = coords.find({ x + size, y }) != coords.end();
	bool d = coords.find({ x + size, y + size }) != coords.end();
	bool l = coords.find({ x, y + size }) != coords.end();

	int val = x + y + (x + size + y) + (x + size + y + size) + (x + y + size);

	auto res = r && d && l && cirlcesFound.find(val) == cirlcesFound.end();

	return res;
}

using Coord = std::pair<int, int>;
using Square = std::tuple<Coord, Coord, Coord, Coord>;

std::unordered_set<Square, tuple_hash> rotCirlcesFound;

int rotCircle(const std::unordered_set<std::pair<int, int>, pair_hash>& coords, int x, int y, int xDiff, int yDiff)
{
	const Coord a{ x, y };
	const Coord b{ x + xDiff, y + yDiff };
	const Coord c{ b.first - yDiff, b.second + xDiff };
	const Coord d{ a.first - yDiff, a.second + xDiff };

	if (coords.find(b) == coords.end() ||
		coords.find(c) == coords.end() ||
		coords.find(d) == coords.end())
	{
		return 0;
	}

	std::array<Coord, 4> corners{ a, b, c, d };
	std::sort(corners.begin(), corners.end());

	const Square square{ corners[0], corners[1], corners[2], corners[3] };

	return rotCirlcesFound.insert(square).second ? 1 : 0;
}

std::string Day3::runPart1(const PuzzleInput& input)
{
	std::unordered_map<int, std::vector<int>> xToY;
	std::unordered_map<int, std::vector<int>> yToX;
	std::unordered_set<std::pair<int, int>, pair_hash> coords;

	auto instr = input.lines();

	for (int i = 0; i < instr.size(); i++)
	{
		for (int j = 0; j < instr.at(i).size(); j++)
		{
			if (instr[i][j] == '#')
			{
				yToX[i].push_back(j);
				xToY[j].push_back(i);
				coords.insert({ j,i });
			}
		}
	}

	
	int res = 0;
	for (auto& p : xToY)
	{
		for (int p2 = 0; p2 < p.second.size(); p2++)
			for (int p3 = p2 + 1; p3 < p.second.size(); p3++)
				res += circle(coords, p.first, p.second.at(p2), p.second.at(p3) - p.second.at(p2));
	}


	return std::to_string(res);
}

std::string Day3::runPart2(const PuzzleInput& input)
{
	std::unordered_map<int, std::vector<int>> xToY;
	std::unordered_map<int, std::vector<int>> yToX;
	std::unordered_set<std::pair<int, int>, pair_hash> coords;
	std::vector<std::pair<int, int>> points;

	auto instr = input.lines();

	for (int i = 0; i < instr.size(); i++)
	{
		for (int j = 0; j < instr.at(i).size(); j++)
		{
			if (instr[i][j] == '#')
			{
				yToX[i].push_back(j);
				xToY[j].push_back(i);
				coords.insert({ j,i });
				points.push_back({ j,i });
			}
		}
	}


	int res = 0;
	for (int i = 0; i < points.size(); i++)
	{
		for (int j = i + 1; j < points.size(); j++)
		{
			int xDiff = points.at(j).first - points.at(i).first;
			int yDiff = points.at(j).second - points.at(i).second;
			res += rotCircle(coords, points.at(i).first, points.at(i).second, xDiff, yDiff);
		}
	}


	return std::to_string(res);
}
