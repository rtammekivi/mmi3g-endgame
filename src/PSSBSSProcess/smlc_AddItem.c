/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

struct smlc_item {
    struct dl link;
    unsigned char cmd;
    char pad09[3];
    void *target;
    void *src;
    unsigned char status;
    char pad15[0x2c - 0x15];
    void *data;
    unsigned short len;
    char pad32[0x3c - 0x32];
    char *devName;
};

unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");

int smlc_AddItem(struct smlc_item *it) __asm__("FUN_080c4a70");

int smlc_AddItem(struct smlc_item *it)
{
    int ret;
    unsigned char st = it->status;
    unsigned short n;

    if (st == 3)
        return 18;
    switch (it->cmd) {
    case 35:
        if (smlc.dev == 0 || smlc.dev->kind != 28) {
            ret = 1;
            goto out;
        }
    case 43:
        if (it->target != 0) {
            ret = 18;
            goto out;
        }
    case 33:
        if (it->status != 0) {
            if (it->data == 0 || it->len == 0) {
                ret = 18;
                goto out;
            }
        }
        break;
    case 28:
        if (st != 0) {
            ret = 18;
            goto out;
        }
        break;
    case 25:
        break;
    default:
        ret = 18;
        goto out;
    }
    it->devName = 0;
    if (it->cmd == 43) {
        if (it->src != 0 || it->status == 0) {
            ret = 18;
            goto out;
        }
    }
    if (it->cmd == 35) {
        n = bt_os_strlen(smlc.dev->name) + 1;
        it->devName = internStarRec_PAL_malloc(n);
        if (it->devName == 0) {
            ret = 12;
            goto out;
        }
        bt_memcpy(it->devName, smlc.dev->name, n);
    }
    dl_insertTail(&smlc.items, &it->link);
    ret = 2;
out:
    return ret;
}
