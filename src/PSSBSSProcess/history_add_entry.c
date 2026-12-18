/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hist.h"

int history_add_entry(const char *addr, const char *service) __asm__("FUN_081e1010");

int history_add_entry(const char *addr, const char *service)
{
    unsigned i;

    if (addr == 0 || service == 0)
        return 3;
    if (addr[0] == 0 || service[0] == 0)
        return 3;
    if ((unsigned)StarRec_PAL_strlen(addr) >= sizeof(hist_entries[0].addr)
        || (unsigned)StarRec_PAL_strlen(service) >= sizeof(hist_entries[0].service))
        return 3;
    i = 0;
    if (i < hist_entryCount) {
        register unsigned off __asm__("r9") = 0;
        do {
            if (StarRec_PAL_strcmp((char *)hist_entries + off, addr) == 0 && StarRec_PAL_strcmp((char *)hist_entries + 18 + off, service) == 0)
                break;
            i++;
            off += sizeof(struct hist_entry);
        } while (i < hist_entryCount);
    }
    if (i < hist_entryCount) {
        StarRec_PAL_memmove(&hist_entries[i], &hist_entries[i + 1], (hist_entryCount - i) * sizeof(struct hist_entry) - sizeof(struct hist_entry));
        hist_entryCount--;
    } else if (hist_entryCount == 320) {
        StarRec_PAL_memmove(&hist_entries[0], &hist_entries[1], 319 * sizeof(struct hist_entry));
        hist_entryCount--;
    }
    StarRec_PAL_memset(&hist_entries[hist_entryCount], 0, sizeof(hist_entries[0]));
    StarRec_PAL_strcpy(hist_entries[hist_entryCount].addr, addr);
    StarRec_PAL_strcpy(hist_entries[hist_entryCount].service, service);
    hist_entryCount++;
    return 0;
}
