/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);

int GdmDb_ReadIntBlock(void *bs, int **out, int tag) __asm__("FUN_080e6054");

int GdmDb_ReadIntBlock(void *bs, int **out, int tag)
{
    int *p = 0;
    int ret = 1;
    int size = 0;
    int r;

    if (bs == 0) {
        ret = 0;
    } else if (out == 0) {
        ret = 0;
    } else if (*out != 0) {
        ret = 0;
    } else if (tag <= 0) {
        ret = 0;
    } else {
        r = StarRec_BStrFindBlock(bs, tag, &size);
        if (r != 0) {
            if (r != 8)
                ret = 0;
        } else {
            if (size == 0 || (size & 3) != 0) {
                ret = 0;
            } else {
                size /= 4;
                *out = internStarRec_PAL_calloc(size, 4);
                p = *out;
                if (*out == 0) {
                    ret = 0;
                } else {
                    while (size > 0) {
                        if (StarRec_BStrReadInt32(bs, p) != 0) {
                            ret = 0;
                            p = 0;
                            if (*out != 0) {
                                internStarRec_PAL_free(*out);
                                *out = 0;
                            }
                            size = 0;
                        } else {
                            p++;
                            size--;
                        }
                    }
                }
            }
        }
    }
    return ret;
}
