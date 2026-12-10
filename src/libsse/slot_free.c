#include "sse.h"

typedef struct {
    char pad[8];
    void *f8;
} Slot;

static Slot *slots[64];

void slot_free(int i)
{
    Slot **p = &slots[i];

    if (*p != 0) {
        internStarRec_PAL_free((*p)->f8);
        (*p)->f8 = 0;
    }
    internStarRec_PAL_free(*p);
    *p = 0;
}
