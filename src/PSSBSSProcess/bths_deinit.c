/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bthsdev.h"

struct bths_conn {
    int state;
    int handle;
    char addr[20];
    int f28;
};

extern struct bths_conn bths_conns[4] __asm__("d_083b8bb4");

int btser_unlisten(int handle) __asm__("FUN_0820bec4");
int btser_destroy(int *pp) __asm__("FUN_0820c2cc");

int bths_deinit(void) __asm__("FUN_081dd1b4");

int bths_deinit(void)
{
    int ret = 0;
    unsigned i;

    if (bths_active != 0) {
        for (i = 0; i < 4; i++) {
            if (bths_conns[i].state == 1) {
                ret = 5;
                break;
            }
        }
        if (ret == 0) {
            for (i = 0; i < 4; i++)
                if (btser_unlisten(bths_conns[i].handle) != 0)
                    return 2;
            for (i = 0; i < 4; i++)
                if (btser_destroy(&bths_conns[i].handle) != 0)
                    ret = 5;
            bths_active = 0;
        }
    }
    return ret;
}
