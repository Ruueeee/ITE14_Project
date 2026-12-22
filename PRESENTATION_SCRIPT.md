# Group Presentation Script & Q&A Guide

Based on the 8-slide presentation (`Library-Catalog-Algorithms-Evidence-Base.pptx`), the team roles in [README.md](README.md), and the C11 codebase.  
For clickable links to every file and line range mentioned below, see [PRESENTATION_FILE_LINKS.md](PRESENTATION_FILE_LINKS.md).

---

## Speaker Assignment & Pacing (~10–12 Minutes + Demo)

| Slide | Topic | Speaker(s) | Role (from README) | Est. Time |
|---|---|---|---|---:|
| **Slide 1** | Title, System Map & Architecture | **Kurt Cambonga / Kier Villacura** | C: Hash & Integration Lead | 1:00 |
| **Slide 2** | 01 · Search Decision | **Rohnahx Sajulga** | A: Search Architect | 1:30 |
| **Slide 3** | 02 · Sorting | **Nina Tayo & Carl Joshua** | B: Sort & Measure Engineer | 1:45 |
| **Slide 4** | 03 · Hashing | **Kurt Cambonga / Kier Villacura** | C: Hash & Integration Lead | 1:30 |
| **Slide 5** | 04 · Optimization | **Joe Vincent Miranda** | D: D&C & Greedy Analyst | 1:45 |
| **Slide 6** | 05 · Theory Check | **Nina Tayo / Carl Joshua** + **Rohnahx Sajulga** | B & A | 1:15 |
| **Slide 7** | 06 · CO2 Argument | **Carl Joshua / Nina Tayo** + **Kurt Cambonga / Kier Villacura** | B & C | 1:30 |
| **Slide 8** | 07 · Takeaways & Live Demo | **Kier Villacura / Kurt Cambonga** | C: Integration Lead | 1:30 |

> [!NOTE]
> **Slide numbers vs. `results/*.csv`:**  
> `clock()` CPU timings depend on the machine and run. The slide deck uses one recorded benchmark run (e.g., break-even $\approx 415$ searches; insertion sorted $0.271\text{ ms}$, reverse $253.081\text{ ms}$; hash $31.5$ miss probes at $\alpha = 0.90$), while the currently checked-in `results/*.csv` files reflect another run (e.g., `search_break_even.csv` flips between $256$ and $512$ queries; `hash_bench.csv` shows $24.59$ avg miss probes at $\alpha = 0.90$). Both show the exact same asymptotic trends. Run `make bench` and `make test` before presenting if you want fresh local numbers.

---

## Slide-by-Slide Script

### Slide 1 — Library Book Catalog System (System Map)
**Speaker:** **Kurt Cambonga** (or **Kier Villacura**) — *Role C: Hash & Integration Lead*

> "Good day everyone. We are presenting our ITE 14 Data Structures project: the **Library Book Catalog System**, built in C11 with `-O2` optimization and zero third-party dependencies.
>
> A catalog is not just a list—it is a set of algorithmic decisions: how to find a book, how to organize records, how to handle hash collisions, and how to choose an optimal set of books under a budget.
>
> Our system is organized into four core modules coordinated by a central catalog engine (`engine.c`):
> 1. **Search** (`search.c`) — linear and binary search, plus a workload-based decision rule.
> 2. **Sort** (`sort.c`, `bench.c`) — four sorting algorithms measured up to $n = 5,000$ books.
> 3. **Hash** (`hash.c`) — an open-addressed ISBN index for fast direct lookups.
> 4. **Optimize** (`dcg.c`) — greedy vs. divide-and-conquer 0/1 knapsack for book acquisition.
>
> All 6 automated test suites—covering hash, sort, engine, search, acquisition, and full integration—currently pass. I'll now hand it over to **Rohnahx** to explain the Search module."

---

### Slide 2 — 01 · Search Decision
**Speaker:** **Rohnahx Sajulga** — *Role A: Search Architect*

> "Thank you, Kurt. In `src/search.c`, we implemented three search functions: `catalog_linear_search`, `catalog_binary_search_iterative`, and `catalog_binary_search_recursive`.
>
> Linear search scans sequentially in $\Theta(n)$ time and $\Theta(1)$ space, requiring no precondition on order. Both binary search variants run in $\Theta(\log n)$ time—iterative using $\Theta(1)$ extra space and recursive using $\Theta(\log n)$ stack space—and they continue scanning left after finding a match so duplicate keys always return the first occurrence. Crucially, both binary searches check `catalog_sorted_field(catalog) != field` and return `NULL` if the catalog is not sorted on that field.
>
> Because sorting is not free, we built `catalog_decide_search()` to model the total cost of $q$ queries:
> - Linear total cost: $q \cdot L$
> - Sort + binary total cost: $S + q \cdot B$ (omitting $S$ if the catalog is already sorted on that field).
>
> In our benchmark at $n = 5,000$ books (`benchmark_search_break_even` in `src/bench.c`), one sort averaged $3,606.425\text{ }\mu\text{s}$, linear search $8.820\text{ }\mu\text{s}$, and binary search $0.136\text{ }\mu\text{s}$. That gives a break-even point of $Q > S / (L - B) \approx 415$ searches. At 256 searches, linear is still cheaper; by 512 searches, sorting once plus binary search is clearly ahead.
>
> Next, **Nina** and **Carl** will cover Sorting."

---

### Slide 3 — 02 · Sorting
**Speakers:** **Nina Tayo & Carl Joshua** — *Role B: Sort & Measure Engineer*

> **Nina Tayo:**  
> "In `src/sort.c`, we implemented five sorting variants behind a single `sort_books()` API: insertion sort, recursive merge sort, iterative (bottom-up) merge sort, heap sort, and quick sort. Every comparator call and every full `Book` record move is counted in `CmpCtx`, and CPU time is measured using `clock()`.
>
> On random inputs at $n = 5,000$, **Quick sort** was the fastest. Our `quick_sort()` uses median-of-three pivot selection (`median_of_three`) to avoid worst-case pivots on sorted/reversed inputs, and recurses only on the smaller partition while looping on the larger one to bound stack depth to $\Theta(\log n)$—though its theoretical worst case remains $\Theta(n^2)$."
>
> **Carl Joshua:**  
> "The measurements also show why input order matters. Look at **Insertion sort** at $n = 5,000$: on already-sorted data it took just $0.271\text{ ms}$ ($\Theta(n)$), but on reverse-sorted data it jumped to $253.081\text{ ms}$ ($\Theta(n^2)$).
>
> Meanwhile, **Merge sort** (both recursive and iterative) and **Heap sort** stayed predictable near $4\text{--}5\text{ ms}$ across input orders, guaranteeing $\Theta(n \log n)$ worst-case time—with merge sort trading $\Theta(n)$ buffer space for stability, and heap sort running in $\Theta(1)$ extra space.
>
> Now **Kier** and **Kurt** will explain Hashing."

---

### Slide 4 — 03 · Hashing
**Speakers:** **Kier Villacura & Kurt Cambonga** — *Role C: Hash & Integration Lead*

> **Kier Villacura:**  
> "To support instant ISBN lookups without scanning or sorting the array, `src/hash.c` implements a prime-sized, open-addressed hash table with linear probing using FNV-1a string hashing (`hash_string`). Each slot maps an ISBN string to its current index in the catalog's `Book` array.
>
> Slots have three states: `HASH_EMPTY`, `HASH_OCCUPIED`, and `HASH_TOMBSTONE`. When a book is deleted via `hash_delete()`, we cannot mark the slot `HASH_EMPTY`—doing so would cut off the probe chain for keys that collided earlier and were placed farther down. Instead, we mark it `HASH_TOMBSTONE` so lookups continue probing past it, while new insertions can reuse tombstone slots."
>
> **Kurt Cambonga:**  
> "In `benchmark_hashing()` (`src/bench.c`), we disabled auto-resizing on a fixed 1,009-slot prime table to measure probes per operation across load factors $\alpha = 0.25, 0.50, 0.75,$ and $0.90$, including deletions that left 126, 252, 378, and 454 tombstones.
>
> Up to $\alpha = 0.75$, probe counts stay low and match theory. At $\alpha = 0.90$, however, unsuccessful lookups spike to $31.5$ probes—about $17\times$ the $1.86$ probes at $\alpha = 0.25$. That is why our production `hash_insert()` auto-resizes whenever $(size + 1) \times 4 > capacity \times 3$ ($\alpha > 0.75$), and `hash_delete()` rebuilds if tombstones exceed half the table capacity.
>
> Next, **Joe Vincent** will present Optimization."

---

### Slide 5 — 04 · Optimization
**Speaker:** **Joe Vincent Miranda** — *Role D: Divide-and-Conquer & Greedy Analyst*

> "In `src/dcg.c`, we modeled library book acquisition as a **0/1 knapsack problem**: each book has a price and a demand value, and we want maximum total demand within a budget $B$.
>
> We implemented two algorithms:
> 1. **Greedy (`greedy_acquisition`):** Sorts items by `demand / price` ratio using `qsort` in $O(n \log n)$ time and picks affordable items. It is very fast, but not guaranteed optimal.
> 2. **Divide-and-Conquer (`dc_acquisition`):** Uses a Hirschberg-style recursive split (`dc_solve`). It splits items into left and right halves, runs a 1D 0/1 knapsack DP (`knapsack_half`) on each half for budgets $0 \dots B$, finds the budget split $s$ that maximizes `left_dp[s] + right_dp[B - s]`, frees the DP arrays, and recurses on both halves to recover the exact selected items in $O(nB + n \log n)$ worst-case time and $O(B + \log n)$ space.
>
> In our benchmark (`results/dcg_bench.csv`), greedy is within $< 2\%$ of optimal on random inputs, but degrades on correlated inputs where value tracks price. And in our budget-50 counterexample (prices 10, 20, 30; demands 60, 100, 120), greedy picks the highest-ratio item (price 10, demand 60) plus price 20 (demand 100) for a total of **160**—missing the optimal pair (20 + 30) worth **220**, a $27.3\%$ gap.
>
> Use greedy for speed on typical catalogs, and divide-and-conquer when exact optimality is required."

---

### Slide 6 — 05 · Theory Check
**Speakers:** **Nina Tayo / Carl Joshua** (Sort) & **Rohnahx Sajulga** (Search)

> **Nina / Carl:**  
> "To verify our Big-O analysis, we tracked exact operation counts alongside CPU time because counts are repeatable across runs:
> - **Insertion sort on sorted input ($n = 5,000$):** Theory predicts $n - 1 = 4,999$ comparisons. Our measured count in `sorting_bench.csv` is **exact: 4,999**.
> - **Insertion sort on random input:** Scaling $5\times$ from $n = 1,000$ to $5,000$ caused comparisons to jump from $248,712$ to $6,241,449$—a $25.1\times$ increase, matching $\Theta(n^2)$.
> - **Merge sort on random input ($n = 5,000$):** Measured $55,248$ comparisons, staying below the $n \log_2 n \approx 61,439$ bound."
>
> **Rohnahx:**  
> "- **Binary vs. Linear Search ($n = 5,000$):** Binary search averaged $0.136\text{ }\mu\text{s}$ versus $8.820\text{ }\mu\text{s}$ for linear—about $65\times$ faster, matching the $\Theta(\log n)$ vs. $\Theta(n)$ gap.
>
> Together, these counts and timings confirm our implementation's growth rates match the theoretical recurrences."

---

### Slide 7 — 06 · CO2 Argument (Trade-offs & Information Hiding)
**Speakers:** **Carl Joshua / Nina Tayo** (Merge variants) & **Kurt Cambonga / Kier Villacura** (Engine & Information Hiding)

> **Carl / Nina:**  
> "For CO2, we argue that engineering choices are trade-offs, not single winners. Comparing our two $\Theta(n \log n)$ merge sorts at $n = 5,000$ random books:
> - **Recursive merge sort** (`recursive_merge`) mirrors the $T(n) = 2T(n/2) + \Theta(n)$ recurrence directly, making it clearer to read and prove correct ($55,248$ comparisons, $123,616$ moves, $4.956\text{ ms}$).
> - **Iterative merge sort** (`iterative_merge_sort`) avoids recursion and stack frames completely, at the cost of trickier bottom-up index math ($56,864$ comparisons, $130,000$ moves, $4.979\text{ ms}$).
>
> Both run at essentially the same speed—choose recursive for clarity, iterative when stack space is tight."
>
> **Kurt / Kier:**  
> "The second half of our CO2 design is **information hiding** in `include/engine.h` and `src/engine.c`. Outside `engine.c`, `Catalog` is an opaque incomplete type (`typedef struct Catalog Catalog;`). Callers like `main.c` and `bench.c` cannot mutate the `books` array, `sorted_field`, or `isbn_table` directly.
>
> Every mutation goes through `engine.c`:
> - `catalog_add()` and `catalog_remove_by_id()` update the hash table and reset `sorted_field = BOOK_FIELD_NONE` so binary search can never run on unsorted data.
> - `catalog_sort()` sorts a copy, builds a fresh hash table for the new indices, and only swaps them in once everything succeeds.
> - `catalog_load_csv()` parses into a temporary catalog and commits only if every row is valid, keeping the existing catalog safe on I/O or format errors."

---

### Slide 8 — 07 · Takeaways & Live Demo
**Speaker:** **Kier Villacura** (or **Kurt Cambonga**) — *Role C: Integration Lead*

> "To wrap up, four practical rules emerge from our measurements:
> 1. **Search:** Stay linear for a few lookups; sort once and use binary search above $\sim 415$ queries.
> 2. **Sort:** Use insertion for nearly sorted data, quick sort for strong random speed, and merge or heap sort when $\Theta(n \log n)$ guarantees matter.
> 3. **Hash:** Keep linear probing at or below $\alpha = 0.75$ and preserve tombstones during deletion.
> 4. **Optimize:** Use greedy as the fast default, and divide-and-conquer when provable optimality is required.
>
> All 6 test suites pass (`make test`). Let's quickly run a live demo of `make run` to show the sorted-field guard, ISBN hash lookup, and the greedy-vs-exact counterexample."

*(Quick 60–90s live demo from [README.md](README.md#L77-L84): `make run` → `2` load `data/books.csv` → `9` binary search refused before sort → `7` sort by ID → `9` binary search succeeds → `10` ISBN lookup → `11` acquisition counterexample.)*

---

## Likely Panel Questions & Concise Answers

### Search (Role A — Rohnahx)
1. **Why do both binary searches keep searching left after finding a match?**  
   In `src/search.c`, when `comparison == 0`, we record `first = middle` and continue into the left half (`high = middle`). This guarantees we return the *first* occurrence when duplicate keys exist, matching linear search's first-match behavior.
2. **Why does `catalog_decide_search()` take a `SearchBenchmark` struct instead of running a benchmark on the fly?**  
   Running a sort or thousands of queries on every decision would defeat the purpose of fast selection. `catalog_decide_search()` is $\Theta(1)$—it uses pre-measured per-query and sort costs for the current field and catalog size.

### Sorting & Benchmarking (Role B — Nina & Carl)
3. **Why did Quick sort beat Merge and Heap sort on random data, and why didn't it hit $\Theta(n^2)$ on sorted/reverse data?**  
   Quick sort has low constant factors and good cache locality (in-place partitioning, fewer moves than merge sort's buffer copies). Our `median_of_three` pivot avoids the classic sorted/reverse $\Theta(n^2)$ trap, and recursing only on the smaller partition bounds stack depth to $\Theta(\log n)$.
4. **Does `catalog_sort()` use $O(1)$ space when calling Heap sort?**  
   No. Standalone `sort_books(..., SORT_HEAP, ...)` in `src/sort.c` is $\Theta(1)$ auxiliary space, but `catalog_sort()` in `src/engine.c` copies the `Book` array and rebuilds the `HashTable` for strong exception/failure safety, so catalog-level sorting uses $O(n + m)$ extra space.
5. **Why are `clock()` timings slightly different between the slides and `results/*.csv`?**  
   `clock()` measures CPU time on a specific machine and run. The slides capture one benchmark run, while `results/*.csv` holds another run. That's why Slide 6 pairs timings with deterministic operation counts (comparisons, moves, probes), which are hardware-independent.

### Hashing & Integration (Role C — Kurt & Kier)
6. **What happens if `catalog_remove_by_id()` removes a book from the middle of the array?**  
   `engine.c` deletes the removed book's ISBN from the hash table (leaving a `HASH_TOMBSTONE`), swaps the *last* `Book` in the array into the removed slot in $O(1)$ time, and calls `hash_update_position()` so the moved book's ISBN points to its new index.
7. **Why use prime capacities in `hash.c` (`next_prime`)?**  
   Prime table sizes reduce clustering and periodic collisions when taking `hash_string(isbn) % capacity` with linear probing.
8. **Why not just mark deleted hash slots as `HASH_EMPTY`?**  
   `hash_find()` stops probing when it hits `HASH_EMPTY`. If a deleted slot became `HASH_EMPTY`, any key that collided with it and was stored later in the probe chain would become unreachable.

### Optimization (Role D — Joe Vincent)
9. **Is `dc_acquisition()` divide-and-conquer or dynamic programming?**  
   Both (Hirschberg-style). It uses 1D 0/1 knapsack DP (`knapsack_half`) to compute optimal values for each half across budgets $0 \dots B$, and uses divide-and-conquer (`dc_solve`) to find the optimal budget split and recurse to recover *which* items were selected using only $O(B + \log n)$ space.
10. **When would `dc_acquisition()` become impractical?**  
    Because its runtime is $O(nB + n \log n)$, it scales linearly with the integer budget $B$. If $B$ is very large (or prices are non-integers without scaling), the DP table size and loop over $0 \dots B$ become slow, whereas greedy remains $O(n \log n)$ independent of $B$.
