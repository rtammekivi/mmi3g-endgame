/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recogfile.h"

int RecogFile_OpenPart(struct RecogFile *file, const char *name)
{
    int ok = 1;
    char *path = 0;
    int version;
    int size;

    if (file == 0 || name == 0) {
        ok = 0;
    } else if (SS_GetMemoPath(file->id, s_08171f04, name, &path) != 1) {
        ok = 0;
    } else if (StarRec_IoFileCRCInit(&file->io, path, 0, 0) != 0) {
        ok = 0;
    } else if (StarRec_BStrOpenEx(&file->bs, file->io, 0, RECOGFILE_MAGIC, 1, 1) != 0) {
        ok = 0;
    } else if (StarRec_BStrGetVersion(file->bs, &version) != 0) {
        ok = 0;
    } else if (version != 1) {
        ok = 0;
    } else {
        ok = StarRec_BStrFindBlock(file->bs, RECOGFILE_BLOCK, &size) == 0;
    }
    if (path != 0) {
        internStarRec_PAL_free(path);
        path = 0;
    }
    return ok;
}
