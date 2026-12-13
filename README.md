# DNA Restriction Mapping – Partial Digest Pro

**Language:** English | [Polski](README_PL.md)

An exact algorithm for reconstructing DNA restriction maps from a multiset of pairwise distances. The solver is implemented in C++, with a Python script for generating reproducible synthetic test instances.

## Problem description

The Partial Digest Problem (PDP), also known as the Turnpike Problem, is a combinatorial reconstruction problem motivated by restriction mapping of linear DNA. Given the multiset of all pairwise distances between restriction sites and the two endpoints, the goal is to reconstruct a set of positions consistent with those distances.

For `k` internal restriction sites, there are `k + 2` points (including both endpoints) and `(k + 2)(k + 1)/2` input distances. Repeated distances must be preserved.

$$
m=|A|=\binom{k+2}{2}=\frac{(k+2)(k+1)}{2}.
$$

The program returns one valid restriction map as the lengths of consecutive DNA segments. A map and its mirror image yield the same distance multiset; in general, other distinct maps may also be valid.

## Algorithm

The implementation uses **exact recursive backtracking** with depth-first search (DFS), symmetry breaking and constraint-based pruning.

1. Determine the number of internal restriction sites from the input cardinality.
2. Set `L` to the largest distance and initialize the set of placed points with `0` and `L`. Remove one occurrence of `L` from the remaining multiset `D`.
3. Break reflection symmetry by placing the first internal point at `L - max(D)`.
4. At each recursive step, let `y = max(D)` and consider only two possible positions: `L - y` and `y`.
5. Accept a candidate only if all distances to already placed points are present in `D`, with the required multiplicities. Remove those distances and recurse.
6. If a branch fails, restore the removed distances and backtrack. Stop at the first complete map that consumes all input distances.

### Data structures and complexity

| Structure | Purpose |
| --- | --- |
| `std::vector<int>` | Input distances and records of removed distances |
| `std::set<int>` | Ordered positions of placed restriction sites |
| `std::multiset<int>` | Unused distances, preserving multiplicities |
| `std::chrono::steady_clock` | Elapsed-time measurement |

For `k` internal restriction sites, the search has at most two branches per level and a depth of O(k). Each candidate requires O(k log k) time to check and update the data structures. The worst-case time upper bound is **O(2^k · k log k)**, with **O(k²)** auxiliary space. Pruning can substantially reduce the actual search effort.

## Repository contents

| Path | Description |
| --- | --- |
| `ZAD IV/` | C++ solver and Visual Studio project files |
| `ZAD IV.sln` | Visual Studio solution |
| `Generator_inst.py` | Synthetic instance generator |
| `instancje/benchmarks/` | Benchmark input instances |
| `instancje/wygenerowane/` | Generated input instances |
| `mapy_wzorcowe/` | Reference restriction maps |

## Getting started

### Run the C++ solver

1. Clone the repository: `git clone https://github.com/werner2011/Mapowanie.git`.
2. Open `ZAD IV.sln` in Visual Studio with the Desktop development with C++ workload installed.
3. Build and run the project (preferably in Release mode for performance measurements).
4. When prompted, enter the path to a text file containing whitespace-separated integer distances. Use a path without spaces, as the original program reads a single filename token. Relative paths are resolved from the program's working directory.

### Example

Input file:

```text
2 2 3 3 4 5 6 7 8 10
```

Program output (excluding the elapsed-time line):

```text
Mapa: 2 2 3 3
```

The reconstructed positions are `0, 2, 4, 7, 10`:

```text
0       2       4           7           10
|---2---|---2---|-----3-----|-----3-----|
```

The program also prints elapsed time in microseconds. The measured interval includes data structure initialization, the search and printing the map, but excludes file loading.

### Generate test instances

From the repository root, run:

```bash
python Generator_inst.py
```

The script uses only the Python standard library. With the default seed (`2026`), it creates the `instances_pdp/` directory, containing 8 synthetic maps, 24 input files and 8 reference files.

| Internal restriction sites | Pairwise distances | Generated maps |
| ---: | ---: | ---: |
| 5 | 21 | 2 |
| 8 | 45 | 2 |
| 11 | 78 | 2 |
| 14 | 120 | 2 |

For each map, the generator produces ascending (`.txt`), descending (`.desc.txt`) and shuffled (`.shuf.txt`) input files, as well as a reference file (`.truth.txt`) containing the original segment lengths and positions. Reference files are not solver inputs.
