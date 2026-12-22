/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLFile_ReadString(struct SCLFile *file, char **str) __asm__("FUN_08082b74");

int SCLFile_ReadString(struct SCLFile *file, char **str)
{
    int crc = 0;
    int len = 0;
    int ret = 1;

    if (file == 0 || str == 0 || file->bstr == 0) {
        ret = 0;
    } else {
        if (file->version > 2)
            ret = StarRec_BStrReadInt32(file->bstr, &crc) == 0;
        if (ret == 1) {
            if (StarRec_BStrStrLen(file->bstr, &len) != 0)
                ret = 0;
            else if ((*str = internStarRec_PAL_calloc(len + 1, 1)) == 0)
                ret = 0;
            else
                ret = StarRec_BStrReadString8(file->bstr, *str) == 0;
        }
        if (file->version > 2 && ret == 1) {
            if (crc != StarRec_Crc32Calc(*str, len))
                ret = 0;
        }
    }
    return ret;
}
