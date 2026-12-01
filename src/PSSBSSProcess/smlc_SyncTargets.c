/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

struct smlc_anchor {
    unsigned short n;
    char pad02[2];
    unsigned char *items;
    char pad08[4];
};

struct smlc_target {
    struct dl link;
    char pad08[0x3c - 0x08];
    unsigned short status;
    char pad3e[0x60 - 0x3e];
    struct smlc_anchor last;
    struct smlc_anchor next;
    struct smlc_anchor anchor;
    char pad84[0x8c - 0x84];
    void *data;
};

extern struct dl smlc_targets __asm__("d_083d4b80");
extern void *smlc_out[] __asm__("d_083d46cc");

int smlc_TargetSync(struct smlc_target *t, struct smlc_anchor *a, unsigned short status) __asm__("FUN_080d762c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void smlc_ItemFree(void *item) __asm__("FUN_080d91e8");

int smlc_SyncTargets(unsigned short status) __asm__("FUN_080c4eb8");

int smlc_SyncTargets(unsigned short status)
{
    struct smlc_target *t;
    void *data;
    unsigned short i;
    int ret;

    while (smlc_targets.next != &smlc_targets) {
        t = (struct smlc_target *)smlc_targets.next;
        if (status != 200)
            t->status = status;
        else if (t->status > 600)
            t->status = 512;
        while (smlc.hasItem <= 5) {
            ret = 0;
            switch (smlc.hasItem) {
            case 0:
                if (t->next.n != 0)
                    ret = smlc_TargetSync(t, &t->next, t->status);
                break;
            case 1:
                if (t->last.items == 0)
                    break;
                if (t->last.n == 0) {
                    t->last.n = *(unsigned short *)(t->last.items + 8);
                    for (i = 0; i < t->last.n; i++)
                        *(unsigned short *)(t->last.items + i * 16 + 8) = 200;
                }
                ret = smlc_TargetSync(t, &t->last, t->status);
                break;
            case 2:
                if (t->anchor.n != 0)
                    ret = smlc_TargetSync(t, &t->anchor, t->status);
                break;
            case 5:
                t = (struct smlc_target *)dl_removeHead(&smlc_targets);
                t->link.prev = 0;
                t->link.next = 0;
                data = t->data;
                smlc_out[15] = t;
                smlc_Notify(10, t->status);
                if (data != 0)
                    StarRec_PAL_MemFree(data);
                break;
            }
            smlc.hasItem++;
            if (ret != 0)
                return 2;
        }
        smlc.hasItem = 0;
    }
    if (smlc.mapItem != 0) {
        smlc_ItemFree(smlc.mapItem);
        smlc.mapItem = 0;
    }
    return 0;
}
