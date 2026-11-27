/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hist.h"

int history_remove_entry(const char *addr, const char *service) __asm__("FUN_081e10fc");

int history_remove_entry(const char *addr, const char *service)
{
    int ret = 5;
    unsigned i;

    for (i = 0; i < hist_entryCount; i++)
        if (StarRec_PAL_strcmp(hist_entries[i].addr, addr) == 0 && StarRec_PAL_strcmp(hist_entries[i].service, service) == 0) {
            StarRec_PAL_memmove(&hist_entries[i], &hist_entries[i + 1], (hist_entryCount - i) * sizeof(struct hist_entry) - sizeof(struct hist_entry));
            hist_entryCount--;
            ret = 0;
            break;
        }
    return ret;
}
