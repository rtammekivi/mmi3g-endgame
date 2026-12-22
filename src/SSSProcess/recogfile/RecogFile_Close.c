/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recogfile.h"

int RecogFile_Close(struct RecogFile **file)
{
    int ok = 1;

    if (file == 0 || *file == 0) {
        ok = 0;
    } else {
        if ((*file)->writing == 1)
            ok = StarRec_BStrEndBlock((*file)->bs) == 0;
        if ((*file)->bs != 0) {
            if (StarRec_BStrClose(&(*file)->bs) != 0)
                ok = 0;
        }
        if ((*file)->io != 0) {
            if (StarRec_IoFileClose(&(*file)->io) != 0)
                ok = 0;
        }
        if ((*file)->names != 0) {
            if ((*file)->names[0] != 0) {
                internStarRec_PAL_free((*file)->names[0]);
                (*file)->names[0] = 0;
            }
            internStarRec_PAL_free((*file)->names);
            (*file)->names = 0;
        }
        if ((*file)->buf != 0) {
            internStarRec_PAL_free((*file)->buf);
            (*file)->buf = 0;
        }
        internStarRec_PAL_free(*file);
        *file = 0;
    }
    return ok;
}
