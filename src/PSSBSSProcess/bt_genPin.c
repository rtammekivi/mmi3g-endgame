/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_pin_event {
    int type;
    char *pin;
    int len;
    int pad[3];
};

int bt_genPin(int id) __asm__("FUN_081d5fdc");

static inline void bt_randomDigits(char *buf, int len)
{
    char tmp[8];
    unsigned n;
    int i;
    register int z __asm__("r1") = 0;

    i = 0;
    if (z < len)
        do {
            bt_itoa(StarRec_PAL_rand(), 10, tmp);
            n = StarRec_PAL_strlen(tmp) - 1;
            buf[i] = tmp[n];
            i++;
        } while (i < len);
    buf[len] = 0;
}

int bt_genPin(int id)
{
    char pin[20];
    struct bt_pin_event ev;

    memset(pin, 0, 17);
    StarRec_PAL_memset(&ev, 0, sizeof ev);
    bt_randomDigits(pin, bt_entries[id].len);
    ev.type = 33;
    ev.pin = pin;
    ev.len = bt_entries[id].len;
    bt_entries[id].callback(&ev, bt_entries[id].ctx);
    bt_resetEntry(id);
    return 2;
}
