#include "dcg.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/*
 * Greedy by demand/price ratio.
 * Best/average/worst: sorting Θ(n log n); selection Θ(n) to scan.
 * Ω(n) for n<=1 or counting the scan.
 * Space: Θ(n) for copied sortable items.
 * No recursion: no recurrence.
 */
static int greedy_compare(const void *left, const void *right)
{
    const AcquisitionItem *a = (const AcquisitionItem *)left;
    const AcquisitionItem *b = (const AcquisitionItem *)right;

    if (a->price == 0 && b->price == 0) {
        return (b->demand > a->demand) - (b->demand < a->demand);
    }
    if (a->price == 0) {
        return -1;
    }
    if (b->price == 0) {
        return 1;
    }

    {
        long long left_ratio = (long long)a->demand * b->price;
        long long right_ratio = (long long)b->demand * a->price;
        if (left_ratio != right_ratio) {
            return left_ratio > right_ratio ? -1 : 1;
        }
    }
    return (b->demand > a->demand) - (b->demand < a->demand);
}

AcquisitionResult greedy_acquisition(const AcquisitionItem *items,
                                     size_t count,
                                     int budget)
{
    AcquisitionResult result;
    AcquisitionItem *copy;
    size_t i;
    clock_t start;
    int remaining;

    memset(&result, 0, sizeof(result));
    if (budget <= 0 || count == 0 || items == NULL) {
        return result;
    }

    copy = (AcquisitionItem *)malloc(count * sizeof(*copy));
    if (copy == NULL) {
        return result;
    }
    memcpy(copy, items, count * sizeof(*copy));

    start = clock();
    qsort(copy, count, sizeof(*copy), greedy_compare);

    remaining = budget;
    for (i = 0; i < count; ++i) {
        if (copy[i].price >= 0 && copy[i].price <= remaining
            && copy[i].demand >= 0) {
            remaining -= copy[i].price;
            result.value += copy[i].demand;
            ++result.selected_count;
        }
    }

    result.elapsed_seconds = (double)(clock() - start)
                           / (double)CLOCKS_PER_SEC;
    free(copy);
    return result;
}

/*
 * 0/1 knapsack DP for a half of the item list.
 * Time: Θ(mB), space: Θ(B), recurrence T(n,B)=T(n/2,B)+Θ(B) for split+DP.
 * Best/average/worst for the whole divide-and-conquer solution: Θ(nB).
 */
static int *knapsack_half(const AcquisitionItem *items,
                          size_t count,
                          int budget)
{
    int *dp;
    size_t i;
    int b;

    dp = (int *)malloc(((size_t)budget + 1) * sizeof(*dp));
    if (dp == NULL) {
        return NULL;
    }
    for (b = 0; b <= budget; ++b) {
        dp[b] = 0;
    }

    for (i = 0; i < count; ++i) {
        if (items[i].price < 0 || items[i].demand < 0) {
            continue;
        }
        for (b = budget; b >= items[i].price; --b) {
            int candidate = dp[b - items[i].price] + items[i].demand;
            if (candidate > dp[b]) {
                dp[b] = candidate;
            }
        }
    }
    return dp;
}

/*
 * Divide-and-conquer knapsack:
 * T(n,B)=T(n/2,B)+T(n-n/2,B)+Θ(B)+Θ(B) = Θ(nB).
 * Best/average/worst: Θ(nB), space: Θ(n+B) for both halves plus working arrays.
 */
AcquisitionResult dc_acquisition(const AcquisitionItem *items,
                                 size_t count,
                                 int budget)
{
    AcquisitionResult result;
    int *left_dp;
    int *right_dp;
    size_t middle;
    int split;
    clock_t start;

    memset(&result, 0, sizeof(result));
    if (budget <= 0 || count == 0 || items == NULL) {
        return result;
    }

    start = clock();
    middle = count / 2;

    left_dp = knapsack_half(items, middle, budget);
    right_dp = knapsack_half(items + middle, count - middle, budget);
    if (left_dp == NULL || right_dp == NULL) {
        free(left_dp);
        free(right_dp);
        result.elapsed_seconds = (double)(clock() - start)
                               / (double)CLOCKS_PER_SEC;
        return result;
    }

    result.value = 0;
    for (split = 0; split <= budget; ++split) {
        int candidate = left_dp[split] + right_dp[budget - split];
        if (candidate > result.value) {
            result.value = candidate;
        }
    }

    /* selected_count is not recoverable from value-only half DP arrays. */
    result.selected_count = 0;
    result.elapsed_seconds = (double)(clock() - start)
                           / (double)CLOCKS_PER_SEC;

    free(left_dp);
    free(right_dp);
    return result;
}
