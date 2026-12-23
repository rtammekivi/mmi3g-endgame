#include "sse.h"

typedef struct {
    char pad[8];
    void *f8;
} Slot;

Slot *g_slots[64] __attribute__((visibility("hidden"), nocommon));

void slot_free(int i)
{
    Slot **p = &g_slots[i];

    if (*p != 0) {
        internStarRec_PAL_free((*p)->f8);
        (*p)->f8 = 0;
    }
    internStarRec_PAL_free(*p);
    *p = 0;
}
