/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLFile_GetWordCount(struct SCLFile *file, int *count, int section) __asm__("FUN_08083898");

int SCLFile_GetWordCount(struct SCLFile *file, int *count, int section)
{
    int ret = 1;
    int err = 0;
    int crc = 0;

    if (file == 0 || count == 0) {
        ret = 0;
    } else if (file->mode == 1) {
        if (SCL_GetF28(file->scl, count) != 1)
            ret = 0;
    } else if (file->version > 2) {
        if ((err = SCLFile_FindTag(file->bstr, 0x57434e54, section)) != 0)
            ret = 0;
        else if ((err = StarRec_BStrReadInt32(file->bstr, &crc)) != 0)
            ret = 0;
        else if ((err = StarRec_BStrReadInt32(file->bstr, count)) != 0)
            ret = 0;
        else if (StarRec_Crc32Calc(count, 4) != crc)
            ret = 0;
    } else {
        ret = 0;
    }
    return ret;
}
