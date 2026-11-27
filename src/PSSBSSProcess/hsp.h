#include "bthsdev.h"

struct hsp_conn {
    int state;
    int handle;
    int pad[5];
    int f28;
};

extern int hsp_active __asm__("d_083b6d68");
extern void *hsp_config __asm__("d_083b8c3c");
extern struct bths_slot hsp_slot[1] __asm__("d_083b8c40");
extern struct hsp_conn hsp_conns[2] __asm__("d_083b8c50");

void hsp_slotReset(struct bths_slot *s) __asm__("FUN_081ddb64");
extern struct bt_handler hspctrl_handler __asm__("d_083b6d60");
