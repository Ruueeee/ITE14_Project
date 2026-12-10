#ifndef DCG_H
#define DCG_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int price;
    int demand;
} AcquisitionItem;

typedef struct {
    int value;
    size_t selected_count;
    double elapsed_seconds;
} AcquisitionResult;

/* Greedy: highest demand/price ratio, one copy each. */
AcquisitionResult greedy_acquisition(const AcquisitionItem *items,
                                     size_t count,
                                     int budget);

/* Divide-and-conquer: half-DP arrays combined over every budget split. */
AcquisitionResult dc_acquisition(const AcquisitionItem *items,
                                 size_t count,
                                 int budget);

#ifdef __cplusplus
}
#endif

#endif
