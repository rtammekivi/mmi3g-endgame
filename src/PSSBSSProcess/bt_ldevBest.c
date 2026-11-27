/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_ldevCrit {
    unsigned char flags;
    char pad1[3];
    unsigned int cod;
    unsigned int major;
    unsigned short modes;
    unsigned short svc;
};

int bt_ldevNext(struct bt_ldev **it) __asm__("FUN_081ef708");

int bt_ldevBest(struct bt_ldev **res, struct bt_ldevCrit *c) __asm__("FUN_081ef978");

int bt_ldevBest(struct bt_ldev **res, struct bt_ldevCrit *c)
{
    struct dl seen;
    struct bt_ldev *best;
    unsigned char score;
    struct bt_ldev *it;
    unsigned char bestScore;
    unsigned char i;

    if (res == 0 || c == 0)
        return 18;
    if (*res && !dl_contains(&bt_ldevs, &(*res)->dl))
        return 1;
    seen.prev = &seen;
    seen.next = &seen;
    for (;;) {
        best = it = bestScore = 0;
        while (bt_ldevNext(&it) == 0) {
            score = 6;
            if (c->flags & 1) {
                if (it->cod & c->cod)
                    score = 8;
                else
                    score = 5;
            }
            if (c->flags & 2) {
                if ((it->cod & 0x1f00) == (c->major & 0x1f00))
                    score++;
                else
                    score--;
            }
            if (c->flags & 4) {
                score--;
                for (i = 0; i <= 3; i++)
                    if (it->svc[i] == c->svc) {
                        score += 5;
                        break;
                    }
            }
            if (c->flags & 8) {
                for (i = 0; i <= 2; i++)
                    if ((c->modes >> i) & 1) {
                        if ((it->flags >> i) & 1)
                            score++;
                        else
                            score--;
                    }
            }
            if (score > bestScore && !dl_contains(&seen, &it->rank)) {
                best = it;
                bestScore = score;
            }
        }
        if (best == 0) {
            *res = best;
            return 13;
        }
        if (*res == 0 || seen.prev == &(*res)->rank) {
            *res = best;
            return 0;
        }
        dl_insertTail(&seen, &best->rank);
    }
}
