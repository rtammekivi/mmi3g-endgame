/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResultItem_SetDuplicate(struct SPMResultItem *item) __asm__("FUN_080818c4");
int SPMResult_RemoveDuplicates(struct SPMResultItem **items, unsigned *count, int byName) __asm__("FUN_08082918");

static inline int SPMResult_RemoveSameNames(struct SPMResultItem **items, unsigned *count)
{
    unsigned i = 0;
    unsigned removed = 0;
    int ret = 1;
    unsigned best;
    unsigned kept;
    unsigned j;

    while (i < *count && ret == 1) {
        j = i + 1;
        kept = i;
        best = items[kept]->flags;
        while (j < *count && ret == 1 && StarRec_PAL_strcmp(items[i]->strings[1], items[j]->strings[1]) == 0) {
            if (items[j]->flags < best) {
                ret = SPMResultItem_SetDuplicate(items[kept]);
                items[j]->f16 = items[kept];
                best = items[j]->flags;
                kept = j;
            } else {
                ret = SPMResultItem_SetDuplicate(items[j]);
                items[j]->f16 = items[kept]->f16;
                items[kept]->f16 = items[j];
            }
            j++;
            removed++;
        }
        i = j;
    }
    *count = removed;
    return ret;
}

static inline int SPMResult_RemoveSameIds(struct SPMResultItem **items, unsigned *count)
{
    int ret = 1;
    unsigned i = 0;
    unsigned removed = 0;
    unsigned best;
    unsigned kept;
    unsigned j;

    if (*count == 0) {
        ret = 0;
    } else {
        while (i < *count && ret == 1) {
            best = items[i]->flags;
            kept = i;
            j = i + 1;
            while (j < *count && ret == 1 && items[i]->f8 == items[j]->f8) {
                if (items[j]->flags > best) {
                    ret = SPMResultItem_SetDuplicate(items[kept]);
                    best = items[j]->flags;
                    kept = j;
                } else {
                    ret = SPMResultItem_SetDuplicate(items[j]);
                }
                j++;
                removed++;
            }
            i = j;
        }
        *count = removed;
    }
    return ret;
}

int SPMResult_RemoveDuplicates(struct SPMResultItem **items, unsigned *count, int byName)
{
    int ret;

    if (items == 0 || count == 0) {
        ret = 0;
    } else if (byName == 1) {
        ret = SPMResult_RemoveSameNames(items, count);
    } else {
        ret = SPMResult_RemoveSameIds(items, count);
    }
    return ret;
}
