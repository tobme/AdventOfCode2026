#include "5.h"

#include "../Helpers/Utilities.h"
#include "../PuzzleInput.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>
#include <unordered_set>
#include <queue>

namespace {
	class Buttons
	{
	public:
		virtual ~Buttons() = default;
		virtual int run(int v) = 0;
	};

	class AppendButton : public Buttons
	{
	public:
		AppendButton(char _val)
		{
			val = _val;
		}
		int run(int v) override
		{
			if (v == 0)
				return val - '0';

			std::string sV = std::to_string(v);
			sV = sV + val;
			return std::stoi(sV);
		}
	private:
		char val;
	};

	class MultButton : public Buttons
	{
	public:
		MultButton(int _val)
		{
			val = _val;
		}
		int run(int v) override
		{
			return v * val;
		}
	private:
		int val;
	};

	class DivButton : public Buttons
	{
	public:
		DivButton(int _val)
		{
			val = _val;
		}
		int run(int v) override
		{
			return std::tolower(v / val);
		}
	private:
		int val;
	};

	class ReplaceButton : public Buttons
	{
	public:
		ReplaceButton(int _replaceFrom, int _replaceWith)
		{
			replaceFrom = _replaceFrom;
			replaceWith = _replaceWith;
		}
		int run(int v) override
		{
			std::string sv = std::to_string(v);

			for (int i = 0; i < sv.size(); i++)
			{
				if (sv.at(i) - '0' == replaceFrom)
				{
					sv[i] = replaceWith + '0';
				}
			}

			return std::stoi(sv);
		}
	private:
		int replaceFrom;
		int replaceWith;
	};

	class OctalButton : public Buttons
	{
	public:
		OctalButton() {}
		int run(int v) override
		{
			std::string octal;

			do
			{
				octal.insert(octal.begin(), static_cast<char>('0' + v % 8));
				v /= 8;
			} while (v > 0);

			return std::stoi(octal);
		}
	};

	class RRemoveButton : public Buttons
	{
	public:
		int run(int v) override
		{
			std::string sv = std::to_string(v);

			sv.pop_back();

			if (sv.empty())
				return 0;

			return std::stoi(sv);
		}
	};
}

void pushButtons(std::unordered_set<std::string>& memory, std::unordered_set<int>& res, std::vector<Buttons*>& buttons, int step, int val)
{
	if (step > 2)
		return;

	step++;

	for (auto& b : buttons)
	{
		int newVal = b->run(val);

		std::string mem = std::to_string(newVal) + "_" + std::to_string(step);
		if (memory.contains(mem))
			continue;

		memory.insert(mem);
		res.insert(newVal);

		pushButtons(memory, res, buttons, step, newVal);
	}
}

std::string Day5::runPart1(const PuzzleInput& input)
{
	auto instr = input.lines().front();

	auto instV = Util::split(instr, " ");

	std::vector<Buttons*> buttons;

	for (auto& i : instV)
	{
		if (i.find('*') != std::string::npos)
		{
			buttons.push_back(new MultButton(i[2] - '0'));
		}
		else if (i.find('/') != std::string::npos)
		{
			buttons.push_back(new DivButton(i[2] - '0'));
		}
		else if (i.find("->") != std::string::npos)
		{
			buttons.push_back(new ReplaceButton(i[1] - '0', i[4] - '0'));
		}
		else if (i.find("oct") != std::string::npos)
		{
			buttons.push_back(new OctalButton());
		}
		else if (i.find("bksp") != std::string::npos)
		{
			buttons.push_back(new RRemoveButton());
		}
		else
		{
			buttons.push_back(new AppendButton(i[1]));
		}
	}

	std::unordered_set<std::string> memory;
	std::unordered_set<int> res;

	pushButtons(memory, res, buttons, 0, 0);

	for (auto& b : buttons)
	{
		delete(b);
	}

	int totRes = 0;
	for (int v : res)
	{
		totRes += v;
	}

	return std::to_string(totRes);
}

std::string Day5::runPart2(const PuzzleInput& input)
{
	auto instr = input.lines().front();

	auto instV = Util::split(instr, " ");

	std::vector<Buttons*> buttons;

	for (auto& i : instV)
	{
		if (i.find('*') != std::string::npos)
		{
			buttons.push_back(new MultButton(i[2] - '0'));
		}
		else if (i.find('/') != std::string::npos)
		{
			buttons.push_back(new DivButton(i[2] - '0'));
		}
		else if (i.find("->") != std::string::npos)
		{
			buttons.push_back(new ReplaceButton(i[1] - '0', i[4] - '0'));
		}
		else if (i.find("oct") != std::string::npos)
		{
			buttons.push_back(new OctalButton());
		}
		else if (i.find("bksp") != std::string::npos)
		{
			buttons.push_back(new RRemoveButton());
		}
		else
		{
			buttons.push_back(new AppendButton(i[1]));
		}
	}

	std::unordered_set<int> res;

	std::queue<int> queue;
	queue.push(0);
	res.insert(0);

	while (!queue.empty())
	{
		int val = queue.front();
		queue.pop();
		for (auto& b : buttons)
		{
			int newVal = b->run(val);

			if (newVal > 9999)
				continue;

			if (res.contains(newVal))
				continue;

			res.insert(newVal);
			queue.push(newVal);
		}
	}

	for (auto& b : buttons)
	{
		delete(b);
	}

	int totRes = 0;
	for (int v : res)
	{
		totRes += v;
	}

	return std::to_string(totRes);
}
