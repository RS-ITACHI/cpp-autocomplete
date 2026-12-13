# C++ Trie Autocomplete Engine

A fast, frequency-ranked command-line autocomplete engine built from scratch in **C++17** using a **Trie (Prefix Tree)** and a **size-$k$ Min-Heap (`std::priority_queue`)**.

## Features
- **Fast Prefix Lookup:** $O(L)$ word insertion and prefix traversal (where $L$ is word/prefix length).
- **Min-Heap Top-$k$ Ranking:** Uses a bounded Min-Heap (`std::priority_queue`) to return the top $k$ most frequent suggestions in $O(N \log k)$ time and $O(k)$ extra space, with alphabetical tie-breaking.
- **Input Normalization:** Case-insensitive matching that strips punctuation and non-alphabetic characters.
- **Interactive CLI & Live Learning:** Query prefixes interactively or insert new words at runtime using `:add <word>`.
- **Automated Tests & CI:** `<cassert>` unit test suite (`tests.cpp`), `Makefile` build automation, and GitHub Actions CI running on every push.
- **Built-in Benchmarking:** `<chrono>` latency measurement for dictionary loading and 10,000 prefix queries (`--bench`).

## Build & Run

Requires `g++` (C++17) and `make`.

```bash
# Build both the CLI and test runner (-O2 enabled)
make

# Run unit tests
make test

# Run interactive autocomplete
./autocomplete words.txt

# Run benchmark (dictionary load time + 10,000 prefix queries)
./autocomplete words.txt --bench

# Clean compiled binaries
make clean
```

### Interactive Commands
```text
> ap                 # Show top 5 suggestions starting with "ap"
> :add antigravity   # Insert a new word into the Trie at runtime
> quit               # Exit the program
```

## Benchmark Results (5,000-word dataset, `-O2`)
| Metric | Result |
|---|---|
| Dictionary Load (5,000 words) | ~4.5 ms (`4530 us`) |
| 10,000 Top-5 Prefix Queries | ~5–9 ms (< 1 µs/query) |

## Project Structure
- `trie.hpp` — `TrieNode` & `Suggestion` structs and public API declarations
- `trie.cpp` — Trie insertion, search, DFS prefix traversal, size-$k$ Min-Heap ranking, input normalization, and recursive memory cleanup (`freeTrie`)
- `main.cpp` — Interactive CLI, dictionary file loader, `:add` command, and `<chrono>` `--bench` mode
- `tests.cpp` — Automated `<cassert>` unit test suite
- `words.txt` — Sample word-frequency dataset
- `Makefile` — Build, test, and clean targets
- `.github/workflows/ci.yml` — GitHub Actions workflow running `make` and `make test`
