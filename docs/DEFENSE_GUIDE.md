# Oral Defense Guide — Library Catalog Algorithmic Decision System

A rehearsal document based on the project source, checked-in benchmark results, and [the presentation deck](Library_Catalog_Project_Presentation.pptx). It is meant to help explain design decisions, evidence, limitations, and a live demo—not to replace the team's own wording or course rubric.

## Important presentation update before defending

The deck's verification slide says `test_dcg` fails and the integration result is unresolved. That is stale relative to the repository state checked for this guide: `make test` currently reports **all six suites passing** (`test_hash`, `test_sort`, `test_engine`, `test_search`, `test_dcg`, and `test_integration`). Replace the slide's failure/"partially verified" messaging with the current status, and rerun the suite immediately before the defense.

Also rerun `make bench` before quoting exact performance numbers. The checked-in CSVs are machine/run-specific, and slide figures must be compared using the same denominator and timing setup. For example, the current [hash CSV](../results/hash_bench.csv) reports average unsuccessful-search probes per operation of about 1.48 at 25% actual load and 24.59 at 90%; this is not the same metric presentation wording as a total probe count. Clearly label **probes per operation** versus **total probes**. The [search break-even CSV](../results/search_break_even.csv) includes sort preparation cost; a pure binary-vs-linear query timing excludes that one-time cost. Explain which comparison each slide is showing.

## Suggested 15-minute pacing

| Time | Segment |
|---:|---|
| 0:00–1:00 | Problem, goal, and scope |
| 1:00–3:00 | Data model and architecture |
| 3:00–8:00 | Search, sorting, hashing, and optimization choices |
| 8:00–10:30 | Benchmark design and interpretation |
| 10:30–12:30 | Verification and limitations |
| 12:30–14:00 | Short live demo |
| 14:00–15:00 | Key takeaways and handoff to questions |

## Slide-by-slide speaking notes

### Slide 1 — Project title

**Say:** “Our project is a C11 library catalog that uses algorithmic choices to search, organize, update, and optimize acquisition. We built a working CLI, measured several implementations, and tested both individual modules and their integration.”

**Emphasize:** It is an educational data-structures project, not a production library-management system. The scope is algorithm behavior and trade-offs.

### Slide 2 — Agenda

**Say:** “We will move from the problem and data model to the algorithms, then show what our measurements tell us and how we verified the implementation.”

### Slide 3 — Project context

**Say:** “The course goal is not just to name algorithms but to implement them, make their preconditions explicit, and support trade-off claims with evidence. We used C11 and a command-line interface so the data structures and operations stay visible.”

**Point to:** [the CLI](../src/main.c), [the catalog API](../include/engine.h), and [the build/test rules](../Makefile).

### Slide 4 — Data model

**Say:** “A book is a fixed-size record containing ID, ISBN, title, author, category, year, price, and available copies. The catalog stores records in a dynamic array. This keeps iteration and sorting straightforward, but when the array moves we must keep the ISBN index positions correct.”

**Useful detail:** The engine rejects duplicate IDs and ISBNs and validates text/numeric fields. CSV loading first builds a replacement catalog; it only replaces the current data after the entire file succeeds. See [the record and API definitions](../include/engine.h) and [engine implementation](../src/engine.c).

### Slide 5 — System architecture

**Say:** “The project separates responsibilities: the engine owns catalog state, the search and sort modules operate on records through the public types, the hash module indexes ISBNs, and the acquisition module compares greedy and exact selection. The CLI demonstrates behavior; a separate benchmark program collects measurements.”

**Point to:** [engine](../src/engine.c), [search](../src/search.c), [sort](../src/sort.c), [hash](../src/hash.c), [acquisition](../src/dcg.c), [CLI](../src/main.c), and [benchmark harness](../src/bench.c).

### Slide 6 — Searching

**Say:** “Linear search works regardless of order and costs $O(n)$. Binary search cuts the interval roughly in half per comparison, so it costs $O(\log n)$, but only when the catalog is sorted on the searched field. Our catalog records its sorted field; binary search refuses to run when that precondition is not met. ISBN lookup uses a maintained hash index and is expected $O(1)$ at a healthy load, with $O(n)$ worst-case probing.”

**Explain the graph carefully:** Query-only linear and binary timings presume the binary-search input is already sorted. If we start unsorted, compare $qL$ against $S+qB$ (linear query cost, versus one sort plus binary queries). The selector uses measured costs and reports whether sorting is needed; it does not sort on its own. See [search implementation](../src/search.c) and [search benchmark data](../results/search_break_even.csv).

### Slide 7 — Sorting

**Say:** “We implemented insertion, two merge-sort variants, heap sort, and quicksort. Insertion sort is useful on small or nearly sorted inputs but grows quadratically. Merge sort gives $O(n\log n)$ behavior with a buffer. Heap sort is in-place with a worst-case $O(n\log n)$. Our quicksort uses median-of-three pivot selection and recurses on the smaller side to keep stack use bounded, though its worst-case time remains $O(n^2)$.”

**Interpretation:** A timing winner is not universally best. Input order, size, memory use, and worst-case guarantees all matter. Sorting a catalog also copies records and rebuilds the ISBN index; benchmark results from standalone `sort_books()` do not include that engine overhead. Source: [sort implementation](../src/sort.c); measurements: [sorting CSV](../results/sorting_bench.csv).

### Slide 8 — Hashing

**Say:** “ISBNs are mapped to array positions using a prime-sized open-addressed table with linear probing. When collisions occur, we move to the next slot. Deletion leaves a tombstone: lookup must pass through it because a colliding key might be farther along the probe chain. As load rises, unsuccessful searches usually become more expensive.”

**Mention:** Normal catalog use can resize; the fixed-capacity benchmark disables resizing to isolate load-factor effects. The table collects probes and collisions so we can discuss work, not only time. Source: [hash implementation](../src/hash.c); results: [hash CSV](../results/hash_bench.csv).

### Slide 9 — Constrained optimization

**Say:** “Acquisition is a 0/1 knapsack problem: each item is either selected once or not selected, and total price cannot exceed the budget. A ratio-based greedy choice is fast but can miss a better combination. With prices 10, 20, and 30; demands 60, 100, and 120; and budget 50, greedy reaches 160 while the exact approach reaches 220.”

**Explain exact method:** It splits the item set, calculates best values for each budget in both halves using one-dimensional DP, chooses the best budget allocation, then recurses to recover which items were selected. This costs more as budget and item count grow; exactness has a computational price. Source: [acquisition implementation](../src/dcg.c); experiment data: [acquisition CSV](../results/dcg_bench.csv).

### Slide 10 — Empirical evidence

**Say:** “Our benchmark harness uses generated inputs, repeated runs, and CSV output. Sorting covers several sizes and sorted, reverse, and random arrangements. Hashing measures insert, hit, miss, and delete probes at fixed table capacity. The search experiment estimates when sorting once pays off across many queries. Acquisition experiments compare greedy and exact results.”

**Caveat:** CPU timings use `clock()` and are sensitive to machine, compiler, timer resolution, and run conditions. They are evidence for this setup, not universal constants. State the algorithm, data size/pattern, repetition method, and whether preparation work is included. See [benchmark source](../src/bench.c) and the [results directory](../results/).

### Slide 11 — Verification and lessons

**Replace the current slide's failure state before presenting.** The current repository run reports six passing suites. Say: “We test each module on its own and then test that operations compose correctly. Integration matters because sorting and deletion change array positions, so the ISBN index must still point to the matching book. The integration test exercises seeded data, deletion, sorting, hash lookups, and CSV save/load.”

**Be transparent:** A passing suite is evidence for covered cases, not a formal proof or guarantee against every input. Mention current test outcome and remaining boundaries honestly. Sources: [integration tests](../tests/test_integration.c), [engine tests](../tests/test_engine.c), and all six suites are listed in [the Makefile](../Makefile).

### Slide 12 — Takeaways and next steps

**Say:** “The best algorithm depends on data organization and workload. Instrumentation makes costs visible, and correctness must hold through mutations—not just in isolated algorithm demos. Our immediate next steps are to rerun tests and benchmarks, align slide metrics with the generated CSVs, and improve coverage for edge cases.”

## Live demo plan (about 90 seconds)

Before the defense, build and run `make test`; all six suites should pass. Then:

1. Run `make run` and choose **2** to load `data/books.csv`; list the records with **4**.
2. Try binary search by ID (**9**) before sorting to show the sorted-field precondition; then sort by ID (**7**) and repeat the binary search.
3. Use ISBN lookup (**10**) to show the direct index.
4. If time permits, run the acquisition comparison (**11**) to show the greedy/exact counterexample.

Have a backup screenshot or terminal recording ready in case interactive input, fonts, or build state cause a delay. Do not edit or generate random data during the live presentation unless that is part of the planned demo.

## Likely panel questions and concise answers

**Why use both an array and a hash table?**  
The array makes listing and sorting simple and compact. The hash table adds fast ISBN lookup. The trade-off is that array position changes must be reflected in the index, so mutations and sorting update or rebuild it.

**Why can’t binary search run on an unsorted catalog?**  
It relies on ordering to discard half the remaining range after each comparison. Without sorted order, that inference is invalid. The engine tracks the sorted field and rejects mismatched binary searches.

**What is a tombstone, and why not mark a deleted slot empty?**  
An empty slot ends a probe sequence. If a deleted slot became empty, lookup might stop before finding a colliding key later in that sequence. A tombstone records deletion while allowing lookup to continue.

**Is hash lookup always $O(1)$?**  
No. It is expected $O(1)$ when the table is appropriately sized and keys distribute well. In the worst case, probing can examine $O(n)$ slots. Load factor and clustering affect practical cost.

**Why did greedy lose in the example?**  
A high value-per-cost item can prevent a combination of other items that yields greater total value. Greedy makes locally ranked choices; 0/1 knapsack requires considering combinations.

**Is the divide-and-conquer method still dynamic programming?**  
Yes. It uses DP value arrays for each half and a divide-and-conquer reconstruction strategy to recover a chosen set. “Divide and conquer” describes how the item set and solution recovery are organized; the subproblems use knapsack DP.

**Why have both recursive and iterative binary/merge implementations?**  
They let us compare equivalent algorithmic strategies and their implementation trade-offs. Iterative versions avoid recursion-stack use; recursive versions express the recurrence directly.

**How reliable are the measured times?**  
They are repeated CPU-time measurements for this build and machine. Very short operations are sensitive to timer resolution and system noise, so we use repetitions and report them as empirical, machine-dependent evidence. Operation counts such as comparisons, moves, and probes provide complementary evidence.

**What are the main limitations?**  
This is a CLI teaching prototype with fixed-size record fields, in-memory state, and benchmark conditions that do not represent every workload. The exact acquisition solution scales with budget. Current tests cover selected functional and integration scenarios, not every possible input or a formal proof.

**What would you improve next?**  
Refresh and label benchmark data consistently; broaden property-based and edge-case tests; document input limits and timing methodology; and, if expanding beyond the course scope, consider persistence, richer input handling, and workload-specific indexing.

## Final preparation checklist

- [ ] Replace the stale failure text on slide 11 and revise “partially verified” wording.
- [ ] Run `make test` and report the current result (six suites currently pass).
- [ ] Run `make bench`; ensure charts and claims use matching CSV rows/units.
- [ ] Label total probes versus probes per operation; distinguish pure search from sort-plus-search.
- [ ] Build and rehearse the demo using the exact presentation machine and terminal.
- [ ] Agree who explains each module and who answers integration/test questions.
- [ ] Keep the [codebase guide](CODEBASE_GUIDE.md) open as a source map during Q&A.
