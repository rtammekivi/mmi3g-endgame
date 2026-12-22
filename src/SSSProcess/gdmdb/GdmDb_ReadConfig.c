/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_ReadConfig(struct GdmDb *db, void *bs) __asm__("FUN_080e51cc");

int GdmDb_ReadConfig(struct GdmDb *db, void *bs)
{
    int size = -1;

    if (db == 0 || bs == 0)
        return 2;
    if (StarRec_BStrFindBlock(bs, 0x43464720, &size) != 0 || size < 0)
        return 3;
    if (size == 0)
        return 8;
    if (StarRec_BStrBlockSetPos(bs, 12) != 0)
        return 18;
    if (StarRec_BStrReadInt32(bs, &db->f20) != 0)
        return 18;
    if (StarRec_BStrReadInt32(bs, &db->f24) != 0)
        return 18;
    if (StarRec_BStrReadInt32(bs, &db->f28) != 0)
        return 18;
    if (size <= 35) {
        db->loaded = -1;
        return 0;
    }
    if (StarRec_BStrBlockSetPos(bs, 32) != 0)
        return 18;
    if (StarRec_BStrReadInt32(bs, &db->loaded) != 0)
        return 18;
    return 0;
}
