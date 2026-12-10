# Library Book Catalog System — Detailed Project Status Report

**Report date:** December 11, 2026

**Build target:** C11 (GCC)

**Required flags:** `-std=c11 -Wall -Wextra -Wpedantic -O2`

## 1. Executive Summary

The project contains a working command-line catalog, sorting module, linear and binary searching, open-addressed hashing, greedy/divide-and-conquer acquisition logic, benchmarks, and a sample test suite. The organized directory layout and Makefile have been completed.

Two integration issues remain:

1. One catalog integration test found a hash-table mismatch after sorting or removal.
2. A code review also found potentially unsafe hash deletion or resize behavior that needs to be corrected and retested, even though the standalone hash test passes.

The project is therefore not fully verified until the integration mismatch and all test-suite failures are resolved.

---

## 2. Implemented and Working

### 2.1 Project Structure

The project is organized into:

- `src/` — implementation and executable sources
- `include/` — public and internal headers
- `tests/` — test programs
- `build/` — object files and executables
- `data/` — sample CSV data
- `results/` — benchmark CSV output
- `docs/` — project and rubric PDFs

The old scattered source layout has been replaced by this structure.

### 2.2 Build System

`Makefile` supports:

- `make all`
- `make test`
- `make run`
- `make bench`
- `make clean`

Object files are generated in `build/`, and benchmark CSV files are written to `results/`.

Recent builds of the individual implemented targets compile without warning output under `-Wall -Wextra -Wpedantic`.

### 2.3 Catalog Engine

Implemented in `src/engine.c` and declared in `include/engine.h`:

- Opaque `Catalog` type
- Catalog creation and destruction
- Dynamic catalog array
- `catalog_add()`
- `catalog_remove_by_id()`
- `catalog_clear()`
- `catalog_size()`
- `catalog_data()`
- `catalog_get()`
- Duplicate ID/ISBN rejection
- Repeatable seeded random generation
- CSV loading and saving
- Catalog sorted-field tracking
- Catalog sorting API
- ISBN lookup through the hash table

### 2.4 Searching

Implemented in `src/search.c`:

- Linear search
- Iterative binary search
- Recursive binary search
- First-duplicate handling
- Unsorted binary-search refusal
- Optional `CmpCtx` comparison counts
- Runtime search strategy recommendation
- Benchmark field/catalog-size matching
- Sorting-cost exclusion when already sorted

### 2.5 Sorting

Implemented in `src/sort.c`:

- Insertion sort
- Recursive merge sort
- Iterative merge sort
- Heap sort
- Quick sort
- Median-of-three quicksort pivot selection
- Smaller-side quicksort recursion
- Sorting by every declared `BookField`
- `CmpCtx` comparison and move counting
- CPU timing with `clock()`
- Allocation failure handling for merge-sort buffers
- Algorithm complexity comments

### 2.6 Hash Table

Implemented in `src/hash.c` and declared in `include/hash.h`:

- ISBN-to-array-position mapping
- Open addressing
- Linear probing
- Tombstone deletion
- Duplicate-key rejection
- `insert`, `find`, `delete`, and `update_position` operations
- Probe, collision, successful-search, unsuccessful-search, insertion, and deletion counters
- Fixed-size mode for benchmark load-factor testing
- Optional automatic resize
- Prime-sized table capacity

### 2.7 Knapsack / Acquisition Module

Implemented in `src/dcg.c`:

- Greedy highest-demand-to-price acquisition
- Divide-and-conquer 0/1 knapsack result computation
- Half-list dynamic-programming arrays
- Budget-split combination
- Measured counterexample:
  - Budget: 50
  - Items: `{10,60}`, `{20,100}`, `{30,120}`
  - Greedy value: 160
  - Optimal divide-and-conquer value: 220

### 2.8 Benchmarks

`src/bench.c` contains benchmark sections for:

- Sorting random, sorted, and reverse-sorted inputs
- Several input sizes
- Multiple repeated runs
- Hash load factors 0.25, 0.50, 0.75, and 0.90
- Search break-even measurements
- Greedy versus divide-and-conquer knapsack

CSV output files generated in `results/`:

- `sorting_bench.csv`
- `hash_bench.csv`
- `search_break_even.csv`
- `dcg_bench.csv`

These benchmark results are runtime measurements, not fabricated results.

### 2.9 Test Programs

The following test programs exist:

- `tests/test_hash.c`
- `tests/test_sort.c`
- `tests/test_engine.c`
- `tests/test_search.c`
- `tests/test_dcg.c`
- `tests/test_integration.c`

The Makefile runs them through `make test`.

The standalone tests previously reported passing:

- `test_hash.c: PASS`
- `test_sort.c: PASS`
- `test_engine.c: PASS`
- `test_search.c: PASS`
- `test_dcg.c: PASS`

The integration test was not passing at the most recent diagnostic run.

---

## 3. Current Error Details

## Error A — Integration hash-position mismatch

### Location

`tests/test_integration.c`, sorted-catalog hash verification loop.

### Failure

The test sorts a generated catalog by `BOOK_FIELD_YEAR` and then verifies that every ISBN lookup points to the exact array index containing that ISBN:

```c
catalog_find_by_isbn(catalog, book->isbn) == book
```

The diagnostic detected a mismatch at:

- Array index: `30`
- ISBN: `ISBN-000008`

A hash lookup for that ISBN did not return the `Book` at the array index containing `ISBN-000008`.

### Process that triggers it

1. A 40-record catalog is generated.
2. The first record is removed by ID.
3. The catalog is sorted by year using recursive merge sort.
4. `catalog_sort()` creates a new hash table and inserts ISBN plus final array position.
5. The test verifies every final ISBN against the sorted array.

### Test result

The process exits with `Exit 134` / SIGABRT-style failure because the test uses `assert()`.

### Severity

High. A mismatch means ISBN lookup is no longer safe after removal plus sorting, even though separate operations may appear to work.

### Probable affected code

- `src/engine.c: catalog_sort()`
- `src/engine.c: catalog_remove_by_id()`
- `src/hash.c: hash_insert()`
- `src/hash.c: hash_find()`
- `src/hash.c: resize_table()`
- `src/hash.c: hash_delete()`

### Status

Unresolved. It needs a debugger or a direct hash-position trace before the final submission.

---

## 4. Suspected Missing/Unsafe Hash Behavior

The standalone hash test passes, but the implementation needs a focused code audit.

### Potential issue 1 — Deletion probe counting

`hash_delete()` contains explicit linear probing for the target key, and it initializes `slot` before scanning. Ensure the final implementation has no shadowed `slot` variables and no uninitialized branch.

### Potential issue 2 — Tombstone reuse

A tombstone should allow later insertion without blocking the probe chain. The insertion implementation must either:

- remember the first tombstone;
- continue searching past occupied and tombstone slots;
- insert into the first tombstone only if the key is not already present.

The fixed-table test at 0.90 load should verify that no occupied key is accidentally bypassed.

### Potential issue 3 — Table full behavior

A fixed-size table must reject insertion when it reaches the capacity with no empty or reusable tombstone. If an insertion probes all slots, it must not return success for a nonexistent empty slot.

### Potential issue 4 — Resize with tombstones

When resizing or rebuilding, only occupied entries should be copied. Tombstones should not be copied as live entries. String ownership must remain well-defined.

### Potential issue 5 — Remove-by-swap position updates

Catalog removal swaps the final record into the removed index. The ISBN hash entry for that moved record must be updated to the new position. Sorting later rebuilds the table, so a sorting mismatch also requires checking `hash_create()`, `hash_insert()`, and `catalog_sort()` together.

---

## 5. Missing or Incomplete Items

### 5.1 Engine test CSV cleanup

`test_engine.c` creates:

- `build/test_engine_catalog.csv`

`test_integration.c` creates:

- `build/test_integration.csv`

The Makefile `clean` target attempts to remove both files, but its clean rule should be verified after a successful build.

### 5.2 Search tests are not yet perfect

The search test now covers:

- empty catalog
- duplicate values
- missing values
- unsorted binary-search refusal
- sorted iterative binary search
- sorted recursive binary search
- runtime strategy recommendation

However, exact comparison counts may depend on implementation details and should be documented as test implementation expectations rather than complexity guarantees.

### 5.3 Random test data in sort tests

The sort test verifies randomized, sorted, reverse-sorted, and all-equal fields. It also verifies loss/duplication through IDs or ISBNs. This is complete enough for the required sort edge cases.

### 5.4 Hash benchmark completeness

The benchmark harness does not currently expose every operation as a separate repeated averaged table in the clearest submission format. The hash CSV is present, but successful, unsuccessful, insert, and delete operation counts may need more explicit columns and repeated-run averaging for the oral defense.

Required hash benchmark information should be clearly shown for:

- Successful search
- Unsuccessful search
- Insert
- Delete
- Load factors 0.25, 0.50, 0.75, 0.90
- Probe count
- Collision count
- Tombstone count

### 5.5 Search break-even measurement

A measured break-even benchmark is included. It should be documented with:

- machine used
- compiler and optimization level
- number of repeated runs
- average CPU time
- field and catalog size
- why sorting plus binary search beats linear search in the measured range

The benchmark currently uses no guessed threshold, but a stable educational presentation should still record the hardware and methodology.

### 5.6 Memory-leak verification

AddressSanitizer/LeakSanitizer was used successfully for the standalone hash and sort tests in an earlier build run. The complete suite should now be rerun under ASan/LSan after integration fixes.

Valgrind was unavailable on the system, so no Valgrind report can be claimed.

### 5.7 Main menu input handling

The menu demonstrates the major components, but input handling may be brittle after mixing `scanf()` integer, string, and newline input. This should be replaced by a line-oriented input helper for a robust final demo.

### 5.8 README details

The README contains build and structure information, but it should be expanded to include:

- exact test commands
- integration-test failure status
- team roles
- benchmark interpretation
- oral-defense explanation points
- known limitations

Team member names are not present and should be inserted before submission.

### 5.9 Sample and test data

A sample CSV exists in `data/books.csv`. More invalid-CSV test cases would improve coverage:

- Missing header
- Missing fields
- Invalid integers
- Invalid prices
- Duplicate IDs
- Duplicate ISBNs
- Long strings
- Empty strings
- Unterminated quotes
- Trailing commas

### 5.10 Allocation-failure testing

Merge sort allocation failure is implemented in code, but no forced-allocation-failure test exists. Catalog sort also promises allocation-failure rollback. A dedicated test with a custom allocator or an allocation abstraction would be needed to prove that behavior.

### 5.11 Pointer-invalidation testing

The API says pointers become invalid after every modification. The integration test could include explicit pointer retargeting checks after sorting and removal, but it should not attempt to dereference old pointers as that is undefined behavior.

---

## 6. Build/Runtime Status by Area

| Area | Status | Evidence |
|---|---|---|
| Directory organization | Working | Files are grouped by role |
| Makefile build | Working | Clean builds completed earlier |
| Hash standalone test | Passing | `test_hash.c: PASS` |
| Sort standalone test | Passing | `test_sort.c: PASS` |
| Engine test | Passing | `test_engine.c: PASS` |
| Search test | Passing | `test_search.c: PASS` |
| DCG test | Passing | `test_dcg.c: PASS` |
| Integration test | Failing | Hash mismatch at index 30 |
| Full `make test` | Incomplete | Abort before remaining suite verification |
| Benchmarks | Previously working | CSV files were generated |
| Warning-free build | Intended, mostly verified | Final build needs rerun after integration fix |
| Memory leak verification | Partial | Standalone tests previously passed with ASan/LSan |
| Complete application verification | Unresolved | Integration/hash issue must be fixed |

---

## 7. Required Fixes Before Submission

1. Diagnose the mismatch for `ISBN-000008` after generated-record removal and merge sorting.
2. Review `catalog_sort()` hash rebuilding and verify positions are array indices rather than stale pre-sort positions.
3. Review `catalog_remove_by_id()` for every moved ISBN and every hash position update.
4. Audit `resize_table()` and `hash_insert()` to prevent old tombstone or stale ISBN entries.
5. Run `make test` from a clean state.
6. Run every test under AddressSanitizer and LeakSanitizer.
7. Resolve all GCC warnings under `-Wall -Wextra -Wpedantic`.
8. Improve hash benchmark output and repeated-run methodology.
9. Add CSV and invalid-input test cases.
10. Replace brittle menu input handling if input robustness is graded.
11. Finalize team roles and oral-defense notes in the README.

---

## 8. Recommended Immediate Debugging Procedure

1. Set a temporary test breakpoint or print at `catalog_sort()` in `src/engine.c`.
2. Print every ISBN and new index before and after sorting.
3. Print hash slot/position for `ISBN-000008` after rebuild.
4. Inspect `catalog_remove_by_id()` before sorting to verify that the last swapped record is correctly represented in the hash table.
5. Inspect `hash_find()` to confirm it stops correctly at `HASH_EMPTY` and continues through `HASH_TOMBSTONE`.
6. Rebuild the hash table manually after removal and compare incremental versus rebuilt lookup results.
7. Add a hash-position invariant test to `tests/test_integration.c`.
8. Rerun only:

```sh
make build/test_integration
build/test_integration
```

---

## 9. Final Completion Checklist

- [ ] Hash mismatch fixed
- [ ] `make test` passes completely
- [ ] `make all` builds with no warnings
- [ ] Benchmarks run and CSV files regenerate
- [ ] README finalized
- [ ] Team roles filled
- [ ] CSV sample validated
- [ ] ASan/LSan run completed
- [ ] No temporary diagnostic output remains
- [ ] Build and test instructions verified on a clean copy
