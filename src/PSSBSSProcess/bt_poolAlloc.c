/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_poolAlloc(struct bt_pbuf **out, int a, unsigned short len, unsigned char type) __asm__("FUN_082277bc");

int bt_poolAlloc(struct bt_pbuf **out, int a, unsigned short len, unsigned char type)
{
    int ret = 12;
    struct bt_pbuf *b = 0;
    struct dl *q;

    switch (type) {
    case 4:
        if (len > 0x324) {
            ret = 18;
            break;
        }
        q = &bt_glob.bufq[1];
        if (q->next == q)
            break;
        b = (struct bt_pbuf *)dl_removeHead(q);
        b->flags |= 4;
        ret = 0;
        break;
    case 8:
        if (len > 0x103) {
            ret = 18;
            break;
        }
        q = &bt_glob.bufq[0];
        if (q->next == q)
            break;
        b = (struct bt_pbuf *)dl_removeHead(q);
        b->flags |= 8;
        ret = 0;
        break;
    case 2:
        if (len > 0x101) {
            ret = 18;
            break;
        }
        q = &bt_glob.bufq[2];
        if (q->next == q)
            break;
        b = (struct bt_pbuf *)dl_removeHead(q);
        b->flags |= 2;
        ret = 0;
        break;
    default:
        ret = 18;
        break;
    }
    if (ret == 0) {
        b->len = len;
        *out = b;
    }
    return ret;
}
