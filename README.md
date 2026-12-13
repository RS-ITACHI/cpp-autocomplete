# cpp-autocomplete
# C++ Trie Autocomplete Engine

A fast, frequency-ranked command-line autocomplete engine written in modern **C++17** using a **Trie (Prefix Tree)**.

## Features
- **Fast Prefix Lookup:** O(L) insertion and prefix traversal (where *L* is word/prefix length).
- **Frequency-Ranked Top-K Suggestions:** Ranks matching words by usage frequency with alphabetical tie-breaking.
- **Input Normalization:** Case-insensitive matching that strips punctuation and non-alphabetic characters.
- **Interactive CLI & Live Learning:** Query prefixes interactively or add new words at runtime with `:add <word>`.
- **Automated Unit Tests & Benchmarks:** `<cassert>` test suite (`tests.cpp`) and `<chrono>` latency benchmarking (`--bench`).

## Build & Run

Requires `g++` (C++17) and `make`.

```bash
# Build both the CLI and test runner
make

# Run unit tests
make test

# Run interactive autocomplete
./autocomplete words.txt

# Run benchmark (load time + 10,000 prefix queries)
./autocomplete words.txt --bench
```

## Benchmark Results (5,000-word dataset, `-O2`)
| Metric | Result |
|---|---|
| Dictionary Load (5,000 words) | YOUR_LOAD_US us |
| 10,000 Top-5 Prefix Queries | YOUR_QUERY_MS ms |

## Project Structure
- `trie.hpp` — `TrieNode` & `Suggestion` structs and public API declarations
- `trie.cpp` — Trie insertion, search, DFS backtracking collection, ranking, and recursive cleanup
- `main.cpp` — Interactive CLI, file loader, and `<chrono>` benchmark mode
- `tests.cpp` — Automated unit tests using `<cassert>`
- `words.txt` — Sample word-frequency dataset
- `Makefile` — Build, test, and clean targets
