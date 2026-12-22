/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int StarRec_BStrClose(void **bs);
int StarRec_IoMemClose(void **io);
int GdmDb_Free(struct GdmDb **pdb) __asm__("FUN_08052d1c");

void GdmDb_CloseAll(struct GdmDb **db, void **dict, void **data, void **dictio, void **dataio) __asm__("FUN_08053098");

void GdmDb_CloseAll(struct GdmDb **db, void **dict, void **data, void **dictio, void **dataio)
{
    if (dict != 0 && *dict != 0)
        StarRec_BStrClose(dict);
    if (data != 0 && *data != 0)
        StarRec_BStrClose(data);
    if (dictio != 0 && *dictio != 0)
        StarRec_IoMemClose(dictio);
    if (dataio != 0 && *dataio != 0)
        StarRec_IoMemClose(dataio);
    if (db != 0 && *db != 0)
        GdmDb_Free(db);
}
