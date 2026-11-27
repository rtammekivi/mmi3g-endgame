/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

int sdap_cancel(int handle) __asm__("FUN_08210518");
int sdap_poll(int handle, char *buf) __asm__("FUN_082107d4");
void sdap_connNotify(struct sdap_conn *c) __asm__("FUN_081debac");

int sdap_tick(void) __asm__("FUN_081debcc");

int sdap_tick(void)
{
    unsigned i;

    if (sdap_active != 0) {
        for (i = 0; i < 2; i++) {
            if (sdap_conns[i].state == 0 || sdap_conns[i].f98 == 0)
                continue;
            if (StarRec_PAL_getCurrentTime() > sdap_conns[i].f9c + 35000) {
                switch (sdap_conns[i].f98) {
                case 1:
                    sdap_conns[i].info = 2;
                    sdap_conns[i].fc0 = sdap_conns[i].fa0;
                    break;
                case 2:
                    sdap_conns[i].info = 4;
                    break;
                }
                sdap_cancel(sdap_conns[i].handle);
            }
            if (sdap_conns[i].fb4 == 1) {
                sdap_conns[i].fb4 = 0;
                if (sdap_poll(sdap_conns[i].handle, sdap_conns[i].fa0) != 0) {
                    switch (sdap_conns[i].f98) {
                    case 1:
                        sdap_conns[i].info = 2;
                        sdap_conns[i].fc0 = sdap_conns[i].fa0;
                        break;
                    case 2:
                        sdap_conns[i].info = 4;
                        break;
                    }
                    sdap_connNotify(&sdap_conns[i]);
                    sdap_conns[i].f98 = 0;
                }
            }
        }
    }
    return 0;
}
