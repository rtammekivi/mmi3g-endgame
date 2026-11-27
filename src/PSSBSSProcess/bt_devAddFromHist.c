/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

struct hist_rec {
    unsigned lap;
    unsigned short nap;
};

extern unsigned char hist_table[20][32] __asm__("d_083bc9f4");
extern unsigned hist_count __asm__("d_083b6e88");

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int bt_addrFormat(unsigned lap, unsigned short nap, char *buf) __asm__("FUN_0820230c");
int hist_find(const void *addr, unsigned *idx) __asm__("FUN_081e179c");

int bt_devAddFromHist(struct hist_rec *e) __asm__("FUN_081e1aa4");

int bt_devAddFromHist(struct hist_rec *e)
{
    int ret = 0;
    char buf[20];
    struct bt_cod cod;
    unsigned idx;
    unsigned lap;

    lap = e->lap;
    bt_addrFormat(lap, e->nap, buf);
    if (hist_find(e, &idx))
        memcpy(hist_table[idx], e, 32);
    else if (hist_count >= 20)
        ret = 1;
    else {
        memcpy(hist_table[hist_count], e, 32);
        hist_count++;
        idx = bt_devFind(buf);
        if (idx == 40) {
            cod.major = 1;
            cod.minor = ret;
            cod.service = ret;
            if (bt_devAdd(buf, 0, bt_emptyName, 1, cod, ret, 1) != 0) {
                idx = bt_devFind(buf);
                if (idx != 40) {
                    bt_devs[idx].f120 = 1;
                    bt_devNotify((void *)idx);
                }
            }
        } else {
            bt_devs[idx].f120 = 1;
            bt_devNotify((void *)idx);
        }
    }
    if (ret == 0)
        db_save();
    return ret;
}
