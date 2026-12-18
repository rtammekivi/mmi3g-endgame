/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hist.h"

void a2dp_dbg_hist(const char *addr, const char *service, int exact, unsigned removed);
unsigned history_remove_device(const char *addr);

int history_remove_entry(const char *addr, const char *service) __asm__("FUN_081e10fc");

unsigned history_remove_device(const char *addr)
{
    unsigned i = 0;
    unsigned n = 0;

    while (i < hist_entryCount) {
        if (StarRec_PAL_strcmp(hist_entries[i].addr, addr) == 0) {
            StarRec_PAL_memmove(&hist_entries[i], &hist_entries[i + 1],
                                (hist_entryCount - i - 1) * sizeof(struct hist_entry));
            hist_entryCount--;
            n++;
        } else
            i++;
    }
    return n;
}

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
    a2dp_dbg_hist(addr, service, ret == 0, ret == 0 ? 1 : 0);
    return ret;
}
