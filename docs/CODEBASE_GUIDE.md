# Codebase Guide — Library Catalog Algorithmic Decision System

A presentation-oriented map of the implementation. Start with the [project README](../README.md), then follow the links below into the source. The program is written in C11 and has no third-party dependencies.

## Project at a glance

The project models a library catalog and compares data-structure and algorithm choices through a command-line application, benchmark harness, and six test suites. Its central design is a dynamic array of `Book` records, with an ISBN hash index that points into the array. Sorting changes the array order and rebuilds that index; adding or removing records invalidates the catalog's sorted-state marker.

```text
CLI (main.c) ──> Catalog engine (engine.c) ──> ISBN hash table (hash.c)
                       │
                       ├──> searching (search.c)
                       ├──> sorting (sort.c)
                       └──> acquisition optimization (dcg.c)
Benchmark harness (bench.c) exercises these modules and writes CSV evidence.
```

## Repository map

| Area | Purpose |
|---|---|
| [include/engine.h](../include/engine.h) | Public `Book`, `Catalog`, search/sort enums, statistics, and catalog API. `Catalog` internals are intentionally opaque. |
| [include/hash.h](../include/hash.h) | Hash-table API and probe/collision statistics. |
| [include/sort.h](../include/sort.h) | Standalone sorting API and its comparison/move-counting contract. |
| [include/dcg.h](../include/dcg.h) | Greedy and divide-and-conquer acquisition types and APIs. |
| [src/engine.c](../src/engine.c) | Dynamic catalog storage, validation, mutations, ISBN-index coordination, CSV I/O, and seeded record generation. |
| [src/search.c](../src/search.c) | Linear and binary searches plus measured-cost strategy selection. |
| [src/sort.c](../src/sort.c) | Insertion, recursive/iterative merge, heap, and quick sort. |
| [src/hash.c](../src/hash.c) | Prime-capacity, open-addressed ISBN-to-array-position table. |
| [src/dcg.c](../src/dcg.c) | Greedy demand-per-price selection and recursive divide-and-conquer 0/1 knapsack. |
| [src/main.c](../src/main.c) | Interactive menu, display/input helpers, demos, and runtime strategy recommendation. |
| [src/bench.c](../src/bench.c) | Repeatable algorithm experiments and CSV export. |
| [data/books.csv](../data/books.csv) | Small realistic CSV catalog for the demo. |
| [Makefile](../Makefile) | Build, run, benchmark, test, and cleanup targets. |
| [results/](../results/) | Checked-in benchmark CSV outputs. See [sorting](../results/sorting_bench.csv), [hashing](../results/hash_bench.csv), [search break-even](../results/search_break_even.csv), and [acquisition](../results/dcg_bench.csv). |

## Data model and engine

`Book` stores ID, ISBN, title, author, category, year, price, and available-copy count. `Catalog` owns a resizable array, its current length/capacity, an ISBN hash table, and the field (if any) on which the array is currently sorted. The public header exposes only an incomplete `Catalog` type, so callers must use the API rather than manipulate its internals.

- **Creation and lifetime:** `catalog_create()` allocates the catalog and its ISBN table; `catalog_destroy()` frees owned resources.
- **Insert/remove:** `catalog_add()` validates fields and rejects duplicate IDs or ISBNs. `catalog_remove_by_id()` deletes the ISBN key and fills a removed array slot with the last record, updating that moved record's hash position. Both operations make binary-search sortedness unknown.
- **Sorting integration:** `catalog_sort()` sorts a copy, constructs a matching replacement ISBN table, and only then swaps the new structures into the catalog. This keeps the old catalog intact if preparation fails. Sorting is by a requested field, and updates the sorted-field marker.
- **ISBN lookup:** `catalog_find_by_isbn()` asks the hash table for an array position and returns the corresponding read-only book.
- **CSV:** load uses a replacement catalog and commits it only after every row is valid; malformed input does not partially replace current data. Quoted commas and doubled quote characters are supported, but records must occupy one physical line. Save writes the array's current order.
- **Repeatable data:** `catalog_generate_random()` uses a seed and replaces the catalog with unique IDs/ISBNs. The same seed and count reproduce the generated records.

API definitions and contracts are in [engine.h](../include/engine.h); implementation is in [engine.c](../src/engine.c). The loader's transaction-like replacement is useful to explain: build and validate new state first, then replace live state.

## Search choices

Implemented in [search.c](../src/search.c), the algorithms return the first match:

| Method | Requirement | Cost | Best use |
|---|---|---|---|
| Linear | None | $O(n)$ time, $O(1)$ extra space | Unsorted data or a small number of queries. |
| Iterative binary | Catalog already sorted by the same field | $O(\log n)$ time, $O(1)$ extra space | Many queries after sorting. |
| Recursive binary | Same sorted-field requirement | $O(\log n)$ time and recursion stack | Comparing recursive and iterative formulations. |
| ISBN hash lookup | ISBN index is maintained by catalog operations | Expected $O(1)$, worst $O(n)$ probes | Direct key lookup by ISBN. |

The engine tracks which field is sorted. Binary search returns no result when that marker does not match the requested field; it does not silently search unsorted data. Binary variants continue left after equality so duplicates resolve to the first match.

`catalog_decide_search()` recommends linear or binary search using measured per-query costs, the expected query count, and a one-time sort cost. If the catalog is not sorted on the chosen field, the model compares

$$
T_{linear}=qL,\qquad T_{binary}=S+qB,
$$

where $q$ is expected queries, $L$ and $B$ are measured linear/binary per-query costs, and $S$ is measured sort cost. The recommendation function selects binary only when the estimated total is lower; it recommends but does not execute the sort/search.

## Sorting choices

All algorithms sort complete `Book` records by one supported field; the standalone implementations are in [sort.c](../src/sort.c). `CmpCtx` records comparator calls, element moves/swaps, and CPU time from `clock()`.

| Algorithm | Typical / worst time | Extra space | Notes |
|---|---:|---:|---|
| Insertion | $O(n^2)$ / $O(n^2)$; $O(n)$ when already sorted | $O(1)$ | Simple and effective on small or nearly sorted input. |
| Recursive merge | $O(n\log n)$ / $O(n\log n)$ | $O(n)$ buffer plus $O(\log n)$ stack | Stable merge behavior. |
| Iterative merge | $O(n\log n)$ / $O(n\log n)$ | $O(n)$ buffer | Bottom-up merge passes, no recursion. |
| Heap | $O(n\log n)$ / $O(n\log n)$ | $O(1)$ | In-place and worst-case bounded. |
| Quick | Average $O(n\log n)$; worst $O(n^2)$ | $O(\log n)$ stack in this implementation | Median-of-three pivot and smaller-side recursion limit stack depth. |

These are standalone sort costs. A catalog-level sort additionally copies records and rebuilds the ISBN index, so the complete catalog operation uses $O(n+m)$ extra space for $n$ books and hash capacity $m$.

## ISBN hash table

[hash.c](../src/hash.c) uses a prime-sized, open-addressed table with linear probing. ISBN strings map to current catalog array positions. Empty, occupied, and tombstone states are distinct: a tombstone marks a deleted slot but does not end a later lookup's probe sequence. Normal catalog tables resize automatically above a target load threshold; the benchmark can disable resizing to study fixed-capacity load factors.

Expected operations are $O(1)$ at controlled load, but can degrade to $O(m)$ probes as the table fills or keys cluster. The table counts probes and collisions, and supports delete and index-position updates. After an array reorder, the engine rebuilds the table so every ISBN points at the right book.

## Acquisition optimization

[dcg.c](../src/dcg.c) compares two ways to select one copy of each item under a budget. Each item has a price (weight) and demand (value).

- **Greedy:** sort by demand/price ratio and take affordable items in that order. This is fast, but does not guarantee the optimal 0/1-knapsack solution.
- **Divide and conquer:** split the items; calculate one-dimensional 0/1-knapsack DP value tables for each half across budgets $0$ to $B$; choose the best budget split; recurse to recover selections. Worst-case time is $O(nB+n\log n)$ and extra space is $O(B+\log n)$ for this implementation.

The presentation's counterexample has budget $50$: greedy selects value $160$, while the exact approach selects value $220$. It demonstrates why a locally attractive ratio can lose to a globally better combination.

## CLI and benchmarks

[main.c](../src/main.c) is a menu-driven demonstration. It supports seeded generation, CSV load/save, listing, add/remove, sorting, linear and binary ID search, ISBN lookup, the acquisition comparison, and measured search-strategy recommendation. The input and result display helpers are in the same file.

[bench.c](../src/bench.c) generates controlled inputs, repeats sort runs, tracks comparisons/moves, measures hash probes at several loads, explores search break-even, and compares acquisition algorithms. It writes:

- [sorting_bench.csv](../results/sorting_bench.csv)
- [hash_bench.csv](../results/hash_bench.csv)
- [search_break_even.csv](../results/search_break_even.csv)
- [dcg_bench.csv](../results/dcg_bench.csv)

Measurements use `clock()` CPU time and depend on compiler, hardware, and run conditions. Use CSV outputs as the source for exact claims, and rerun benchmarks before presenting exact timings.

## Tests and build workflow

Test code is organized by behavior: [test_engine.c](../tests/test_engine.c), [test_search.c](../tests/test_search.c), [test_sort.c](../tests/test_sort.c), [test_hash.c](../tests/test_hash.c), [test_dcg.c](../tests/test_dcg.c), and [test_integration.c](../tests/test_integration.c). The integration suite is especially relevant to explaining why array mutation, sorting, ISBN-index rebuilding, and CSV round-tripping must agree.

From the repository root:

1. `make` builds the CLI, benchmark, and test executables into `build/`.
2. `make test` runs all six suites.
3. `make run` starts the interactive menu.
4. `make bench` runs the harness and refreshes the CSVs in `results/`.

At the time this guide was prepared, `make test` passed all six suites. That status can change with later edits; rerun it before the presentation. For the defense script and likely questions, see [DEFENSE_GUIDE.md](DEFENSE_GUIDE.md).
