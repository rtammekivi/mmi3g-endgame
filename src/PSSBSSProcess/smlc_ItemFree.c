/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

struct smlc_itemSrc {
    char pad00[0x0c];
    void *user;
};

struct smlc_link {
    struct smlc_link *next;
};

struct smlc_itemObj {
    char pad00[8];
    struct smlc_link *bufs;
    char pad0c[0x14 - 0x0c];
    unsigned char type;
    unsigned char flags;
    char pad16[0x1c - 0x16];
    struct smlc_itemSrc src;
    char pad2c[0x30 - 0x2c];
    void *slot30;
    char pad34[0x50 - 0x34];
    void *slot50;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int DataAccess_SmlUserCallback3(void *id, void *user) __asm__("FUN_080d7670");

void smlc_ItemFree(struct smlc_itemObj *it) __asm__("FUN_080d91e8");

void smlc_ItemFree(struct smlc_itemObj *it)
{
    struct smlc_itemSrc *src = 0;
    void **slot = 0;
    struct smlc_link *p;
    struct smlc_link *next;

    switch (it->type) {
    case 22:
    case 24:
        src = it->src.user;
        slot = &it->slot30;
        break;
    case 35:
        src = (struct smlc_itemSrc *)it->slot30;
        slot = &it->slot50;
        break;
    case 12:
        src = &it->src;
        slot = &it->slot50;
        break;
    }
    if (src != 0 && src->user != 0) {
        if (it->flags & 16)
            src->user = smlc.user;
        if (smlc.cb->mode <= 3 && slot != 0) {
            if (*slot != 0) {
                DataAccess_SmlUserCallback3(*slot, src->user);
                *slot = 0;
            }
        }
    }
    for (p = it->bufs; p != 0; p = next) {
        next = p->next;
        internStarRec_PAL_free(p);
    }
    if (it->flags & 8)
        internStarRec_PAL_free(it);
    else
        bt_memset(it, 0, 108);
}
