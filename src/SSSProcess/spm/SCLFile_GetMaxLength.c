/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLFile_GetMaxLength(struct SCLFile *file, int *length, int section) __asm__("FUN_08083c8c");

int SCLFile_GetMaxLength(struct SCLFile *file, int *length, int section)
{
    int len = 0;
    int ret = 1;
    int err = 0;
    int crc = 0;
    int res = 0;

    if (file == 0 || length == 0) {
        ret = 0;
    } else {
        *length = 0;
        if ((err = SCLFile_FindTag(file->bstr, 0x4d4c454e, section)) != 0) {
            ret = 0;
        } else {
            if (file->version > 2) {
                err = StarRec_BStrReadInt32(file->bstr, &crc);
                if (err != 0)
                    ret = 0;
            }
            if (ret == 1) {
                if (StarRec_BStrReadInt32(file->bstr, &len) != 0) {
                    ret = 0;
                } else {
                    if (file->version > 2)
                        ret = StarRec_Crc32Calc(&len, 4) == crc;
                    if (ret == 1)
                        *length = len;
                    else
                        *length = 0;
                }
            }
        }
    }
    return ret;
}
