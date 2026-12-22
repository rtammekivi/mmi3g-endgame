/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"
#include "result.h"

struct SPMMatchEntry {
    int f0;
    int f4;
    int f8;
    int f12;
};

int StarRecSML_GetColumnDataByIndex(void *sml, int column, char **data, int *size);
void *internStarRec_PAL_calloc(unsigned count, unsigned size);
int SPMResult_CreateItem(struct SPMResultItem **item, int columns) __asm__("FUN_08082608");
int SPMResultItem_SetIndex(struct SPMResultItem *item, int index) __asm__("FUN_080826ac");
int SPMResultItem_SetF8(struct SPMResultItem *item, int value) __asm__("FUN_080826e0");
int SPMResultItem_SetFlags(struct SPMResultItem *item, int flags) __asm__("FUN_080826c6");
int SPMResultItem_SetString(struct SPMResultItem *item, unsigned column, char *str) __asm__("FUN_0808267c");
int SPMResult_FreeItem(struct SPMResultItem **item, int columns) __asm__("FUN_08081c2c");
int SPMResult_Append(struct SPMResult *result, struct SPMResultItem *item) __asm__("FUN_08081afc");
int SPMMatch_AppendResult(struct SPMMatcher *matcher, unsigned columns, struct SPMMatchEntry *entries, void *sml,
                          int index, int flags) __asm__("FUN_08079cd8");

int SPMMatch_AppendResult(struct SPMMatcher *matcher, unsigned columns, struct SPMMatchEntry *entries, void *sml,
                          int index, int flags)
{
    struct SPMResultItem *item = 0;
    unsigned i = 0;
    char *data = 0;
    int ret = 1;
    int err = 0;
    int size = 0;

    if (matcher == 0 || entries == 0 || sml == 0) {
        ret = 0;
    } else {
        if (SPMResult_CreateItem(&item, columns) != 1) {
            ret = 0;
        } else if (SPMResultItem_SetIndex(item, entries[index].f0) != 1) {
            ret = 0;
        } else if (SPMResultItem_SetF8(item, entries[index].f4) != 1) {
            ret = 0;
        } else if (SPMResultItem_SetFlags(item, flags) != 1) {
            ret = 0;
        } else {
            while (i < columns && ret == 1) {
                size = 0;
                if (StarRecSML_GetColumnDataByIndex(sml, i + 1, &data, &size) != 0) {
                    ret = 0;
                } else if (data == 0) {
                    data = internStarRec_PAL_calloc(1, 1);
                    if (data == 0)
                        ret = 0;
                }
                if (ret == 1) {
                    if (SPMResultItem_SetString(item, i, data) != 1) {
                        internStarRec_PAL_free(data);
                        data = 0;
                        ret = 0;
                    } else {
                        i++;
                    }
                }
            }
            if (ret == 1)
                ret = SPMResult_Append(matcher->result, item) == 1;
        }
        if (ret != 1 && item != 0)
            SPMResult_FreeItem(&item, i);
    }
    return ret;
}
