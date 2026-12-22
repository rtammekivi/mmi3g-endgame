/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLFile_GetIndex(struct SCLFile *file, int **index, int *count) __asm__("FUN_08083654");

int SCLFile_GetIndex(struct SCLFile *file, int **index, int *count)
{
    int size = 0;
    int n = 0;
    int ret = 1;
    int type = 1;
    int width = 0;

    if (file == 0 || index == 0 || count == 0) {
        ret = 0;
    } else if (file->mode == 1) {
        if (SCL_GetIndex(file->scl, index, count) != 1)
            ret = 0;
    } else {
        *index = 0;
        *count = 0;
        ret = 0;
        if (StarRec_BStrFindBlock(file->bstr, 0x534d4c49, &size) == 0)
            ret = file->version == 2;
        if (ret == 1) {
            if (StarRec_BStrGetIntArrayInfo(file->bstr, &n, &width,
                                            &type) != 0 || (*index = internStarRec_PAL_calloc(n, width)) == 0) {
                ret = 0;
            } else {
                if (StarRec_BStrReadInt32Array(file->bstr, *index) != 0) {
                    internStarRec_PAL_free(*index);
                    ret = 0;
                    *index = 0;
                }
                if (ret == 1)
                    *count = n;
            }
        }
    }
    return ret;
}
