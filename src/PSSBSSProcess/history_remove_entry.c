/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hist.h"

unsigned bt_devFind(const char *addr) __asm__("FUN_081e08f4");
void a2dp_dbg_hist(const char *addr, const char *service, int exact, unsigned removed);
unsigned history_remove_device(const char *addr);

int history_remove_entry(const char *addr, const char *service) __asm__("FUN_081e10fc");

static const char *const hist_alias[4][3] = {
    { "SPPDUN", "DUN", "DUNGW" },
    { "SPP", "SPPCRD", 0 },
    { "IrMC_SERVER", "IrMC", 0 },
    { "SAP", "SIMAP", 0 },
};

static int hist_group(const char *service)
{
    int g, i;

    for (g = 0; g < 4; g++)
        for (i = 0; i < 3; i++)
            if (hist_alias[g][i] != 0 && StarRec_PAL_strcmp(hist_alias[g][i], service) == 0)
                return g;
    return -1;
}

static unsigned hist_drop(const char *addr, const char *service, int group)
{
    unsigned i = 0;
    unsigned n = 0;

    while (i < hist_entryCount) {
        struct hist_entry *e = &hist_entries[i];

        if (StarRec_PAL_strcmp(e->addr, addr) == 0 &&
            (service == 0 || (group < 0 ? StarRec_PAL_strcmp(e->service, service) == 0 : hist_group(e->service) == group))) {
            StarRec_PAL_memmove(e, e + 1, (hist_entryCount - i - 1) * sizeof(struct hist_entry));
            hist_entryCount--;
            n++;
        } else
            i++;
    }
    return n;
}

unsigned history_remove_device(const char *addr)
{
    return hist_drop(addr, 0, -1);
}

int history_remove_entry(const char *addr, const char *service)
{
    unsigned n = hist_drop(addr, service, -1);
    int exact = n != 0;
    int group;

    if (!exact) {
        group = hist_group(service);
        if (group >= 0)
            n = hist_drop(addr, service, group);
        if (n == 0 && (service[0] == 0 || bt_devFind(addr) == 40))
            n = hist_drop(addr, 0, -1);
    }
    a2dp_dbg_hist(addr, service, exact, n);
    return n != 0 ? 0 : 5;
}
