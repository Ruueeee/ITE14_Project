#include "dcg.h"

#include <assert.h>
#include <stdio.h>

static int brute_force(const AcquisitionItem *items, size_t count, int budget)
{
    unsigned int combinations;
    unsigned int limit = 1u << count;
    int best = 0;

    for (combinations = 0; combinations < limit; ++combinations) {
        int value = 0;
        int price = 0;
        size_t i;

        for (i = 0; i < count; ++i) {
            if ((combinations & (1u << i)) != 0u) {
                if (items[i].price < 0 || items[i].demand < 0) {
                    price = budget + 1;
                    break;
                }
                price += items[i].price;
                value += items[i].demand;
            }
        }
        if (price <= budget && value > best) {
            best = value;
        }
    }
    return best;
}

int main(void)
{
    AcquisitionItem standard[] = {
        {2, 3}, {3, 4}, {4, 5}
    };
    AcquisitionItem counterexample[] = {
        {10, 60}, {20, 100}, {30, 120}
    };
    AcquisitionResult greedy;
    AcquisitionResult dc;

    greedy = greedy_acquisition(standard, 3, 5);
    dc = dc_acquisition(standard, 3, 5);
    assert(dc.value == brute_force(standard, 3, 5));
    assert(dc.value == 7);

    greedy = greedy_acquisition(counterexample, 3, 50);
    dc = dc_acquisition(counterexample, 3, 50);
    assert(dc.value == brute_force(counterexample, 3, 50));
    assert(dc.value == 220);
    assert(greedy.value == 160);
    assert(greedy.value < dc.value);

    assert(dc_acquisition(NULL, 0, 50).value == 0);
    assert(greedy_acquisition(NULL, 0, 50).value == 0);
    assert(dc_acquisition(counterexample, 3, 0).value == 0);
    assert(greedy_acquisition(counterexample, 3, 0).value == 0);

    puts("test_dcg.c: PASS");
    return 0;
}
