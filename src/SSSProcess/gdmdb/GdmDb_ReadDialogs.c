/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_ReadDialogs(struct GdmDb *db, void *bs) __asm__("FUN_080e5d58");

int GdmDb_ReadDialogs(struct GdmDb *db, void *bs)
{
    int size = -1;
    int n = -1;
    int m = -1;
    int err = 0;
    int i;

    if (db == 0 || bs == 0)
        return 2;
    if (StarRec_BStrFindBlock(bs, 0x56444c47, &size) != 0 || size < 0)
        return 3;
    if (size == 0)
        return 14;
    if (StarRec_BStrReadInt32(bs, &n) != 0)
        return 18;
    if (StarRec_BStrReadInt32(bs, &m) != 0)
        return 18;
    if (n > 0) {
        if (GdmDb_Reserve(&db->dialogs, &db->n_dialogs, n, 4) == 0) {
            err = 1;
        } else {
            i = 0;
            while (err == 0 && i < n) {
                if (db->dialogs[i] != 0) {
                    err = 18;
                } else if ((db->dialogs[i] = mempool_calloc(db->mem)) == 0) {
                    err = 1;
                } else {
                    db->dialogs[i]->name = GdmDb_ReadString(db->strings, bs);
                    if (StarRec_BStrReadChar(bs, &db->dialogs[i]->major) != 0)
                        return 18;
                    if (StarRec_BStrReadChar(bs, &db->dialogs[i]->minor) != 0)
                        return 18;
                    if (StarRec_BStrReadChar(bs, &db->dialogs[i]->revision) != 0)
                        return 18;
                    db->dialogs_used++;
                    i++;
                }
            }
        }
    }
    if (m > 0) {
        if (GdmDb_Reserve(&db->grammars, &db->n_grammars, m, 4) == 0) {
            err = 1;
        } else {
            i = 0;
            while (err == 0 && i < m) {
                if (db->grammars[i] != 0) {
                    err = 18;
                } else if ((db->grammars[i] = mempool_calloc(db->mem)) == 0) {
                    err = 1;
                } else {
                    db->grammars[i]->name = GdmDb_ReadString(db->strings, bs);
                    if (StarRec_BStrReadChar(bs, &db->grammars[i]->major) != 0)
                        return 18;
                    if (StarRec_BStrReadChar(bs, &db->grammars[i]->minor) != 0)
                        return 18;
                    if (StarRec_BStrReadChar(bs, &db->grammars[i]->revision) != 0)
                        return 18;
                    db->grammars_used++;
                    i++;
                }
            }
        }
    }
    return err;
}
