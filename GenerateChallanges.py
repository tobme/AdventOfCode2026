"""Create empty day stubs for the current Advent of Code year.

Existing files are never overwritten. After running this script, add the new
files to AdventOfCode2026.vcxproj / .vcxproj.filters and register the class in
ChallengeSelector.cpp.
"""

from pathlib import Path


ROOT = Path(__file__).resolve().parent
PROJECT = ROOT / "AdventOfCode2026"
DAYS = range(1, 26)

HEADER_TEMPLATE = """#pragma once

#include "../IChallenge.h"

class Day{day} : public IChallenge
{{
public:
\tstd::string runPart1(const PuzzleInput& input) override;
\tstd::string runPart2(const PuzzleInput& input) override;
}};
"""

SOURCE_TEMPLATE = """#include "{day}.h"

#include "../PuzzleInput.h"

std::string Day{day}::runPart1(const PuzzleInput& input)
{{
\t(void)input;
\treturn "";
}}

std::string Day{day}::runPart2(const PuzzleInput& input)
{{
\t(void)input;
\treturn "";
}}
"""


def create_if_missing(path: Path, content: str) -> None:
    if path.exists():
        print(f"kept existing {path.relative_to(ROOT)}")
        return

    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8", newline="\n")
    print(f"created {path.relative_to(ROOT)}")


def main() -> None:
    for day in DAYS:
        directory = PROJECT / str(day)
        create_if_missing(directory / f"{day}.h", HEADER_TEMPLATE.format(day=day))
        create_if_missing(directory / f"{day}.cpp", SOURCE_TEMPLATE.format(day=day))

    print("\nRemember to add new files to the Visual Studio project and to "
          "ChallengeSelector.cpp.")


if __name__ == "__main__":
    main()
