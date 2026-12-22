# Presentation File Links — Slide-by-Slide & Role-by-Role Map

This document maps every slide in `Library-Catalog-Algorithms-Evidence-Base` (8 slides) to the exact source files, headers, tests, and benchmark CSVs in this repository, organized by **slide** and **team member role** (per [README.md](README.md)).

---

## Quick Role-to-File Index

| Role | Member(s) | Core Source & Header Files | Tests & Evidence |
|---|---|---|---|
| **A: Search Architect** | Rohnahx Sajulga | [src/search.c](src/search.c), [include/engine.h](include/engine.h#L47-L82) | [tests/test_search.c](tests/test_search.c), [results/search_break_even.csv](results/search_break_even.csv) |
| **B: Sort & Measure Engineer** | Nina Tayo, Carl Joshua | [src/sort.c](src/sort.c), [include/sort.h](include/sort.h), [src/bench.c](src/bench.c) | [tests/test_sort.c](tests/test_sort.c), [results/sorting_bench.csv](results/sorting_bench.csv) |
| **C: Hash & Integration Lead** | Kurt Cambonga, Kier Villacura | [src/hash.c](src/hash.c), [include/hash.h](include/hash.h), [src/engine.c](src/engine.c), [include/engine.h](include/engine.h), [src/main.c](src/main.c), [Makefile](Makefile) | [tests/test_hash.c](tests/test_hash.c), [tests/test_engine.c](tests/test_engine.c), [tests/test_integration.c](tests/test_integration.c), [results/hash_bench.csv](results/hash_bench.csv) |
| **D: Divide-and-Conquer & Greedy Analyst** | Joe Vincent Miranda | [src/dcg.c](src/dcg.c), [include/dcg.h](include/dcg.h) | [tests/test_dcg.c](tests/test_dcg.c), [results/dcg_bench.csv](results/dcg_bench.csv) |

---

## Slide-by-Slide Code Links

### Slide 1 — Library Book Catalog System (System Map & Overview)
**Presenter(s):** Kurt Cambonga / Kier Villacura (Role C — Integration Lead)
- **Build configuration (`-std=c11 -O2`, 6 test suites):** [Makefile](Makefile#L1-L14)
- **Public data model (`Book`, opaque `Catalog`, enums):** [include/engine.h](include/engine.h#L12-L51)
- **Interactive CLI entry point:** [src/main.c](src/main.c#L432)
- **Sample catalog dataset:** [data/books.csv](data/books.csv)
- **Project overview & team roles:** [README.md](README.md#L85-L93)

### Slide 2 — 01 · Search Decision (Linear vs. Sort + Binary Break-Even)
**Presenter:** Rohnahx Sajulga (Role A — Search Architect)
- **Key comparator (`compare_key`):** [src/search.c](src/search.c#L22-L68)
- **Linear search (`catalog_linear_search`):** [src/search.c](src/search.c#L100-L127)
- **Iterative binary search (`catalog_binary_search_iterative`):** [src/search.c](src/search.c#L136-L182)
- **Recursive binary search (`catalog_binary_search_recursive`):** [src/search.c](src/search.c#L228-L252)
- **Decision rule (`catalog_decide_search`, $T_{\text{linear}} = qL$ vs. $T_{\text{binary}} = S + qB$):** [src/search.c](src/search.c#L259-L311)
- **Search API & `SearchBenchmark` struct:** [include/engine.h](include/engine.h#L59-L65), [include/engine.h](include/engine.h#L151-L187)
- **Break-even benchmark (`benchmark_search_break_even`):** [src/bench.c](src/bench.c#L245-L367)
- **Search break-even CSV output:** [results/search_break_even.csv](results/search_break_even.csv)
- **Search unit tests:** [tests/test_search.c](tests/test_search.c)

### Slide 3 — 02 · Sorting (Insertion, Merge, Heap, Quick at $n = 5,000$)
**Presenter(s):** Nina Tayo & Carl Joshua (Role B — Sort & Measure Engineer)
- **Standalone sort contract & `CmpCtx` accounting:** [include/sort.h](include/sort.h#L13-L25), [include/engine.h](include/engine.h#L71-L75)
- **Insertion sort (`insertion_sort`):** [src/sort.c](src/sort.c#L85-L108)
- **Iterative merge sort (`iterative_merge_sort`):** [src/sort.c](src/sort.c#L117-L168)
- **Recursive merge sort (`recursive_merge` / `recursive_merge_sort`):** [src/sort.c](src/sort.c#L176-L222)
- **Heap sort (`heap_sift_down` / `heap_sort`):** [src/sort.c](src/sort.c#L231-L277)
- **Quick sort with median-of-three & smaller-side recursion (`median_of_three`, `quick_partition`, `quick_sort`):** [src/sort.c](src/sort.c#L279-L377)
- **Dispatcher & `clock()` timing (`sort_books`):** [src/sort.c](src/sort.c#L379-L470)
- **Sorting benchmark (`benchmark_sorting`):** [src/bench.c](src/bench.c#L75-L146)
- **Sorting benchmark CSV output:** [results/sorting_bench.csv](results/sorting_bench.csv)
- **Sorting unit tests:** [tests/test_sort.c](tests/test_sort.c)

### Slide 4 — 03 · Hashing (Load Factor, Linear Probing & Tombstones)
**Presenter(s):** Kurt Cambonga & Kier Villacura (Role C — Hash & Integration Lead)
- **Slot states (`HASH_EMPTY`, `HASH_OCCUPIED`, `HASH_TOMBSTONE`) & `HashTable` struct:** [src/hash.c](src/hash.c#L17-L36)
- **Prime capacity (`is_prime`, `next_prime`) & FNV-1a hash (`hash_string`, `hash_index`):** [src/hash.c](src/hash.c#L38-L84)
- **Auto-resize trigger (`(size + 1) * 4 > capacity * 3`, i.e., $\alpha > 0.75$) & `hash_insert`:** [src/hash.c](src/hash.c#L222-L300)
- **Lookup & probe/collision counting (`hash_find`):** [src/hash.c](src/hash.c#L302-L336)
- **Tombstone deletion & tombstone-ratio rebuild (`hash_delete`):** [src/hash.c](src/hash.c#L338-L383)
- **Position update after swap-remove (`hash_update_position`):** [src/hash.c](src/hash.c#L385-L394)
- **Public hash API & `HashStats`:** [include/hash.h](include/hash.h#L14-L50)
- **Fixed-capacity 1,009-slot load-factor benchmark (`benchmark_hashing`):** [src/bench.c](src/bench.c#L147-L244)
- **Hash benchmark CSV output:** [results/hash_bench.csv](results/hash_bench.csv)
- **Hash unit tests:** [tests/test_hash.c](tests/test_hash.c)

### Slide 5 — 04 · Optimization (Greedy vs. Divide-and-Conquer 0/1 Knapsack)
**Presenter:** Joe Vincent Miranda (Role D — Divide-and-Conquer & Greedy Analyst)
- **Acquisition types & API (`AcquisitionItem`, `AcquisitionResult`):** [include/dcg.h](include/dcg.h#L10-L30)
- **Greedy comparator (`demand/price` cross-multiplication) & `greedy_acquisition`:** [src/dcg.c](src/dcg.c#L18-L96)
- **1D knapsack DP on a half (`knapsack_half`):** [src/dcg.c](src/dcg.c#L104-L132)
- **Hirschberg-style recursive divide-and-conquer (`dc_solve`, `dc_acquisition`):** [src/dcg.c](src/dcg.c#L152-L222)
- **CLI counterexample demo (`dcg_demo` — budget 50: greedy 160 vs. optimal 220):** [src/main.c](src/main.c#L254-L280)
- **Acquisition benchmark (`benchmark_dcg`):** [src/bench.c](src/bench.c#L418-L507)
- **Acquisition benchmark CSV output:** [results/dcg_bench.csv](results/dcg_bench.csv)
- **Acquisition unit tests:** [tests/test_dcg.c](tests/test_dcg.c)

### Slide 6 — 05 · Theory Check (Measured Growth vs. Recurrences & Big-O)
**Presenter(s):** Nina Tayo / Carl Joshua (Sort metrics) & Rohnahx Sajulga (Search metrics)
- **Insertion sorted ($n - 1$ comparisons) & random ($\Theta(n^2)$ scaling) rows:** [results/sorting_bench.csv](results/sorting_bench.csv#L2-L5), [results/sorting_bench.csv](results/sorting_bench.csv#L42-L45)
- **Merge sort random comparisons ($55,248 < 5,000 \log_2 5,000 \approx 61,439$):** [results/sorting_bench.csv](results/sorting_bench.csv#L49)
- **Comparison & move counting hooks:** [src/sort.c](src/sort.c#L12-L76), [src/search.c](src/search.c#L22-L68)
- **Search speed comparison:** [src/bench.c](src/bench.c#L288-L324), [results/search_break_even.csv](results/search_break_even.csv)

### Slide 7 — 06 · CO2 Argument (Implementation Trade-offs & Information Hiding)
**Presenter(s):** Nina Tayo / Carl Joshua (Merge variants) & Kurt Cambonga / Kier Villacura (Opaque `Catalog` & Engine)
- **Recursive vs. iterative merge sort implementations:** [src/sort.c](src/sort.c#L117-L222)
- **Opaque `Catalog` declaration in public header:** [include/engine.h](include/engine.h#L24)
- **Hidden `struct Catalog` definition in engine:** [src/engine.c](src/engine.c#L14-L20)
- **Sorted-state invalidation on add/remove:** [src/engine.c](src/engine.c#L161-L215)
- **Copy-sort-rebuild-swap in `catalog_sort`:** [src/engine.c](src/engine.c#L217-L277)
- **Transactional CSV load (`catalog_load_csv`):** [src/engine.c](src/engine.c#L379-L447)
- **Engine & integration tests:** [tests/test_engine.c](tests/test_engine.c), [tests/test_integration.c](tests/test_integration.c)

### Slide 8 — 07 · Takeaways & Live Demo
**Presenter(s):** Kurt Cambonga / Kier Villacura (Wrap-up & Demo) + All Members for Q&A
- **Interactive CLI menu & demos:** [src/main.c](src/main.c#L14-L431)
- **All 6 automated test targets:** [Makefile](Makefile#L99-L100)
- **Demo checklist:** [README.md](README.md#L77-L84)
