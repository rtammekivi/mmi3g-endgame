#include "btprof.h"

struct bths_slot {
    int used;
    int (*fn)(void *ev, void *ctx);
    void *ctx;
    int f12;
};

extern int bths_active __asm__("d_083b6d0c");
extern struct bt_handler bthsctrl_handler __asm__("d_083b6d04");
extern struct bths_slot bths_slots[2] __asm__("d_083b8b94");

void bths_slotReset(struct bths_slot *s) __asm__("FUN_081dd0d0");
