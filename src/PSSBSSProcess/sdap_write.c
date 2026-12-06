/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

struct sdap_iter {
    char *list;
    char *addr;
};

struct sdap_msg {
    unsigned int type;
    char *addr;
    unsigned int list;
};

extern struct sdap_iter sdap_iter __asm__("d_083b9794");

int sdap_cancel(int handle) __asm__("FUN_08210518");
int sdap_poll(int handle, char *buf) __asm__("FUN_082107d4");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");

int sdap_write(struct bt_ioh *h, void *arg) __asm__("FUN_081dedc0");

int sdap_write(struct bt_ioh *h, void *arg)
{
    int ret = 0;
    unsigned int i;
    struct sdap_msg *m;
    int slot;

    if (h == 0)
        return -1;
    if (arg == 0)
        return -1;
    if (sdap_active == 0)
        return -1;
    slot = (int)h->handler;
    m = arg;
    if (sdap_conns[slot].f98 != 0) {
        if (((struct sdap_msg *)arg)->type == 4) {
            switch (sdap_conns[slot].f98) {
            case 1:
                sdap_conns[slot].info = 5;
                sdap_conns[slot].fc0 = sdap_conns[slot].fa0;
                break;
            case 2:
                sdap_conns[slot].info = 6;
                break;
            default:
                ret = -1;
                break;
            }
            if (ret == 0 && sdap_cancel(sdap_conns[slot].handle) != 0)
                goto fail;
        } else
fail:
            ret = -1;
        return ret;
    }
    sdap_conns[slot].f98 = ((struct sdap_msg *)arg)->type;
    sdap_conns[slot].f9c = StarRec_PAL_getCurrentTime();
    switch (((struct sdap_msg *)arg)->type) {
    case 1:
        sdap_conns[slot].f4d0 = 0;
        sdap_conns[slot].f4d4 = 0;
        sdap_conns[slot].f4d8 = 0;
        sdap_conns[slot].f518 = 0;
        StarRec_PAL_strcpy(sdap_conns[slot].fa0, ((struct sdap_msg *)arg)->addr);
        sdap_conns[slot].fb4 = 0;
        sdap_conns[slot].fb8 = 0;
        for (i = 0; i < 15; i++)
            sdap_conns[slot].f4dc[i] = 0;
        for (i = 0; i < 15; i++)
            sdap_conns[slot].f51c[i] = 0;
        if (sdap_poll(sdap_conns[slot].handle, m->addr) != 0)
            ret = -1;
        break;
    case 2:
        if (((struct sdap_msg *)arg)->list == 0 || ((struct sdap_list *)((struct sdap_msg *)arg)->list)->count == 0 || ((struct sdap_list *)((struct sdap_msg *)arg)->list)->items == 0) {
            ret = -1;
            break;
        }
        sdap_conns[slot].idx = 0;
        sdap_conns[slot].list = (struct sdap_list *)((struct sdap_msg *)arg)->list;
        StarRec_PAL_strcpy(sdap_conns[slot].fa0, ((struct sdap_msg *)arg)->addr);
        sdap_conns[slot].fb4 = 0;
        sdap_conns[slot].fb8 = 0;
        for (i = 0; i < sdap_conns[slot].list->count; i++)
            sdap_conns[slot].list->items[i].f20 = 0;
        if (sdap_poll(sdap_conns[slot].handle, m->addr) != 0)
            ret = -1;
        break;
    case 3:
        sdap_iter.addr = ((struct sdap_msg *)arg)->addr;
        sdap_iter.list = (void *)((struct sdap_msg *)arg)->list;
        sdap_conns[slot].f98 = 0;
        sdap_conns[slot].f9c = 0;
        break;
    default:
        ret = -1;
        break;
    }
    if (ret == -1)
        sdap_conns[slot].f98 = 0;
    return ret;
}
