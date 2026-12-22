/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void StarRecRules_ReleaseSlots(struct StarRecRule *rules, int rule)
{
    struct StarRecSlot *slot = rules[rule].slots;
    int n = rules[rule].nslots;
    int i;

    if (slot != 0) {
        for (i = 0; i < n; i++) {
            if (slot[i].used != 0)
                DsrPhase_2619(&slot[i]);
        }
    }
}
