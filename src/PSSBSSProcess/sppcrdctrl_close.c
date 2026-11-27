/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppcrd.h"

int sppcrd_disconnect(int handle) __asm__("FUN_08211e98");
int sppcrd_connDestroy(int *handle) __asm__("FUN_082122d8");

int sppcrdctrl_close(struct bt_ioh *h) __asm__("FUN_081e045c");

int sppcrdctrl_close(struct bt_ioh *h)
{
    int ret = 0;
    unsigned i;

    if (h == 0)
        return -1;
    if (sppcrd_active == 0)
        return -1;
    if (h->handler == 0) {
        for (i = 0; i < 2; i++)
            if (sppcrd_disconnect(sppcrd_conns[i].handle) != 0)
                return -1;
        if (sppcrd_conns[0].handle != 0)
            sppcrd_connDestroy(&sppcrd_conns[0].handle);
        h_free(h);
        sppcrd_f7c &= ~2;
    } else {
        if (h->handler != sppcrdctrl_handler.fn)
            ret = -1;
        else {
            sppcrdctrl_handler.fn = 0;
            sppcrdctrl_handler.ctx = 0;
            h_free(h);
            sppcrd_f7c &= ~1;
        }
    }
    return ret;
}
