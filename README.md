# Maximum Planar Subset

A C++17 solver for the maximum planar subset problem: given `n` chords of a circle, find the largest subset in which no two chords cross. It implements both top-down (memoized) and bottom-up dynamic programming and compares their running time and memory use.

This was Programming Assignment 2 of the Algorithms course (Fall 2025) at National Taiwan University, Department of Electrical Engineering. The problem appears in VLSI routing, where it models choosing the most connections that can be routed on one layer without crossings.

![The six chords of 12.in on the left, and the three chords of the maximum planar subset on the right](figures/chords_12.png)

## Problem

The `2n` chord endpoints are numbered `0` to `2n - 1` clockwise around the circle, and no two chords share an endpoint. Let `M(i, j)` be the size of the maximum planar subset among the chords with both endpoints in `[i, j]`. The program computes `M(0, 2n - 1)` and reports the chosen chords.

`PA2.pdf` has the full specification.

## Approach

### Recurrence

Let `k` be the endpoint paired with `j`.

| Case | Meaning | `M(i, j)` |
|---|---|---|
| `k` outside `[i, j]` | Chord `(k, j)` is not in the interval | `M(i, j - 1)` |
| `k = i` | Chord `(i, j)` spans the interval and never conflicts | `M(i + 1, j - 1) + 1` |
| `i < k < j` | Take chord `(k, j)` or skip it | `max(M(i, j - 1), M(i, k - 1) + 1 + M(k + 1, j - 1))` |

`M(i, j) = 0` when `i >= j`.

### Two methods

- **Top-down (`td`)** starts from `M(0, 2n - 1)` and recurses with memoization, so it computes only the subproblems the answer depends on.
- **Bottom-up (`bu`)** fills the table by increasing interval length, so it computes every interval.

### Data structures

- **`mate`**: an array of size `2n` where `mate[x]` is the endpoint paired with `x`, for O(1) lookup.
- **`memo` / `dp`**: a hash map from the packed pair `(i, j)` to `M(i, j)`. The table is sparse, so only computed subproblems use memory.
- **`choice`**: a hash map that records, for each subproblem, whether chord `(k, j)` was taken. The solution is rebuilt from it by following the recorded decisions from `(0, 2n - 1)`.

## Results

### Answers

| Input | Endpoints (`2n`) | Chords (`n`) | Maximum planar subset size |
|---|---|---|---|
| `12.in` | 12 | 6 | 3 |
| `1000.in` | 1,000 | 500 | 52 |
| `10000.in` | 10,000 | 5,000 | 176 |
| `60000.in` | 60,000 | 30,000 | 1 |
| `100000.in` | 100,000 | 50,000 | 566 |

The full chord lists are in `outputs/`.

![The 500 chords of 1000.in on the left, and the 52 chords of the maximum planar subset on the right](figures/chords_1000.png)

### Running time and memory

![Elapsed time and peak memory of the bottom-up and top-down methods at 1,000, 10,000, and 60,000 endpoints, on log-log axes](figures/performance.png)

Measured with `/usr/bin/time -v` on the course's Linux server.

| Input | Method | Elapsed time (min:sec) | Peak memory (MB) |
|---|---|---|---|
| `12.in` | Bottom-up | 0:00.02 | 3.12 |
| `12.in` | Top-down | 0:00.00 | 3.12 |
| `1000.in` | Bottom-up | 0:00.28 | 51.42 |
| `1000.in` | Top-down | 0:00.07 | 19.46 |
| `10000.in` | Bottom-up | 0:45.40 | 4,567.23 |
| `10000.in` | Top-down | 0:06.51 | 1,519.53 |
| `60000.in` | Bottom-up | 28:01.95 | 152,078.46 |
| `60000.in` | Top-down | 5:25.64 | 81,037.39 |

- At 10,000 endpoints, top-down is about 7 times faster and uses about one third of the memory.
- At 60,000 endpoints, top-down finishes in about 5.4 minutes with 81 GB, and bottom-up takes about 28 minutes with 152 GB.
- Top-down is faster because it skips the subproblems that the answer never needs. Bottom-up computes all of the roughly `(2n)^2 / 2` intervals.

### Order of first-visited subproblems

| Input | Method | Sequence |
|---|---|---|
| `12.in` | Bottom-up | (0,1), (1,2), (2,3), ..., (0,11) |
| `12.in` | Top-down | (0,11), (0,10), (0,9), ..., (9,10) |
| `1000.in` | Bottom-up | (0,1), (1,2), (2,3), ..., (0,999) |
| `1000.in` | Top-down | (0,999), (0,998), (0,997), ..., (420,682) |
| `10000.in` | Bottom-up | (0,1), (1,2), (2,3), ..., (0,9999) |
| `10000.in` | Top-down | (0,9999), (0,9998), (0,9997), ..., (4092,7761) |

## Build and run

The code includes `<bits/stdc++.h>`, so it needs GCC.

```bash
make
./bin/mps [--method=td|bu] <input_file> <output_file>
```

Example:

```bash
./bin/mps --method=td inputs/1000.in outputs/1000.out
```

- Without `--method`, the program uses top-down.
- With `--method`, it also prints the first three and the last first-visited subproblems.

### Input format

The first line is `2n`. Each of the next `n` lines holds the two endpoints of a chord. A line with a single `0` ends the input.

### Output format

The first line is the size of the maximum planar subset. Each following line holds the two endpoints of a chosen chord, sorted by the first endpoint.

## Repository layout

| Path | Contents |
|---|---|
| `src/mps.cpp`, `src/mps.hpp` | Top-down and bottom-up solvers, solution reconstruction |
| `src/main.cpp` | Argument parsing, input and output |
| `inputs/` | Test cases |
| `outputs/` | Solutions for each test case |
| `utilities/` | Course submission checker |
| `tools/plot_results.py` | Draws the figures in this README |
| `figures/` | Chord diagrams and the performance chart |
| `doc/report.pdf` | Report on data structures and performance |
| `PA2.pdf` | Assignment specification |

## Acknowledgements

The test cases and the submission checker were provided by the course staff (instructors Yao-Wen Chang and Cheng-Yu Chiang).
