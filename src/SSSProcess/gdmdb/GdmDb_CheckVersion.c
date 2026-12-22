/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_CheckVersion(struct GdmDb *db, void *bs) __asm__("FUN_080e5f54");

int GdmDb_CheckVersion(struct GdmDb *db, void *bs)
{
    int size = -1;
    int i = 0;
    char c = 0;
    char v;

    if (db == 0 || bs == 0)
        return 2;
    if (StarRec_BStrFindBlock(bs, 0x5652534e, &size) != 0 || size < 0)
        return 3;
    if (size == 0)
        return 16;
    for (; i < 5; i++) {
        if (StarRec_BStrReadChar(bs, &c) != 0)
            return 18;
        v = db->version[i];
        if (c != v)
            return 6;
    }
    if (StarRec_BStrReadChar(bs, &c) != 0)
        return 18;
    if (c != db->f162)
        return 6;
    if (StarRec_BStrReadChar(bs, &c) != 0)
        return 18;
    if (c != db->f163)
        return 6;
    if (StarRec_BStrReadChar(bs, &c) != 0)
        return 18;
    if (c != db->f172)
        return 6;
    if (StarRec_BStrReadChar(bs, &c) != 0)
        return 18;
    if (c != db->f173)
        return 6;
    return 0;
}
