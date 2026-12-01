# Advent of Code 2026

Solutions for [Advent of Code](https://adventofcode.com/) in C++20 (Visual Studio 2022).

## Layout

```
AdventOfCode2026/
  main.cpp                    entry point, timing and --check runner
  ChallengeSelector.*         day number -> challenge instance
  PuzzleInput.*               reads the input file once (vector<string>)
  DataInput.*                 locates <day>/TestData.txt and <day>/InputData.txt
  IChallenge.h                runPart1(const PuzzleInput&) / runPart2(const PuzzleInput&)
  Helpers/                    split, grid/matrix helpers, small geometry types
  1/ .. 12/                   one folder per day: <day>.cpp / <day>.h + puzzle data
tests/ExpectedAnswers.txt     verified answers for the test data (`check` mode)
AdventOfCode2026.sln
```

Each day implements `IChallenge` and receives the same read-only `PuzzleInput`
for both parts, so parts can be run in any order and repeated without rewinding
a stream.

## Build and run

```
msbuild AdventOfCode2026.sln /p:Configuration=Debug /p:Platform=x64
x64\Debug\AdventOfCode2026.exe <day>
```

Examples:

```
x64\Debug\AdventOfCode2026.exe 3       # test data + real data for day 3
x64\Debug\AdventOfCode2026.exe all     # every day that has input
x64\Debug\AdventOfCode2026.exe check   # verify tests/ExpectedAnswers.txt
```

Without an argument the program asks for a day. `c` picks the current calendar
day.

## Input data

`FetchInput.py` downloads the real input for the current day (December) or a
day given with `--day N`:

```
python FetchInput.py --day 3
```

It reads the session cookie from `session.txt`, which is intentionally ignored
by git. Never commit that file; treat the value as a password and rotate it if
it has been committed anywhere.

## Adding a day

Run `python GenerateChallanges.py` to create missing `<day>/<day>.cpp` and
`<day>/<day>.h` stubs, then add them to the `.vcxproj`/`.filters` and register
the class in `ChallengeSelector.cpp`.

Already-implemented days can be verified with `check` mode, which compares the
answers against `tests/ExpectedAnswers.txt`.
