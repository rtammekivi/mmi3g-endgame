#include "bthsdev.h"

struct opp_conn {
    int state;
    int handle;
    char addr[20];
    int f28;
};

extern int opp_active __asm__("d_083b6dec");
extern void *opp_config __asm__("d_083b8c94");
extern struct bths_slot opp_slot[1] __asm__("d_083b8c98");
extern struct opp_conn opp_conns[1] __asm__("d_083b8ca8");
extern struct bt_handler oppctrl_handler __asm__("d_083b6de4");

void opp_slotReset(struct bths_slot *s) __asm__("FUN_081de570");
