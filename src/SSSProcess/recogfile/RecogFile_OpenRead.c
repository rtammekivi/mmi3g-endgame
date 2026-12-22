/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recogfile.h"

int RecogFile_OpenRead(struct RecogFile **file, const char *names, int id)
{
    int ok = 1;
    unsigned int i;
    int n;

    if (file == 0 || names == 0) {
        ok = 0;
    } else if (id == 0) {
        ok = 0;
    } else if (RecogFile_Create(file) != 1) {
        ok = 0;
    } else {
        (*file)->writing = 0;
        (*file)->id = id;
        (*file)->count = 1;
        for (i = 0; i < StarRec_PAL_strlen(names); i++) {
            if (names[i] == '+')
                (*file)->count++;
        }
        if (((*file)->names = internStarRec_PAL_calloc((*file)->count, sizeof(char *))) == 0) {
            ok = 0;
        } else {
            (*file)->names[0] = STRINGS_Store(names);
            for (n = 1; n < (*file)->count; n++) {
                (*file)->names[n] = StarRec_PAL_strchr((*file)->names[n - 1], '+') + 1;
                (*file)->names[n][-1] = 0;
            }
        }
    }
    if (ok == 1 && file != 0) {
        if (RecogFile_OpenPart(*file, (*file)->names[0]) != 1) {
            ok = 0;
        } else {
            if (((*file)->buf = internStarRec_PAL_malloc(64)) == 0)
                ok = 0;
        }
    }
    if (ok == 0)
        RecogFile_Close(file);
    return ok;
}
