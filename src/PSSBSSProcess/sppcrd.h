#include "bthsdev.h"

struct sppcrd_conn {
    int state;
    int handle;
    int pad[5];
    int f28;
};

extern int sppcrd_active __asm__("d_083b6e80");
extern void *sppcrd_config __asm__("d_083b97a0");
extern struct bths_slot sppcrd_slot[1] __asm__("d_083b97a4");
extern struct sppcrd_conn sppcrd_conns[2] __asm__("d_083b97b4");

void sppcrd_slotReset(struct bths_slot *s) __asm__("FUN_081dfe88");
extern int sppcrd_f7c __asm__("d_083b6e7c");
extern struct bt_handler sppcrdctrl_handler __asm__("d_083b6e74");
