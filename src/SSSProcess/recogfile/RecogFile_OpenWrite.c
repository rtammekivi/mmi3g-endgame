/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recogfile.h"

int RecogFile_OpenWrite(struct RecogFile **file, const char *name, int id)
{
    int ok = 1;
    char *path = 0;

    if (file == 0 || name == 0) {
        ok = 0;
    } else if (id == 0) {
        ok = 0;
    } else if (RecogFile_Create(file) != 1) {
        ok = 0;
    } else if (SS_GetMemoPath(id, s_08171f04, name, &path) != 1) {
        ok = 0;
    } else if (StarRec_IoFileInit(&(*file)->io, path, 5, 0) != 0) {
        ok = 0;
    } else if (StarRec_BStrOpenEx(&(*file)->bs, (*file)->io, 1, RECOGFILE_MAGIC, 1, 1) != 0) {
        ok = 0;
    } else if (StarRec_BStrStartBlock((*file)->bs, RECOGFILE_BLOCK) != 0) {
        ok = 0;
    } else {
        (*file)->writing = 1;
        (*file)->id = id;
    }
    if (path != 0) {
        internStarRec_PAL_free(path);
        path = 0;
    }
    if (ok == 0)
        RecogFile_Close(file);
    return ok;
}
