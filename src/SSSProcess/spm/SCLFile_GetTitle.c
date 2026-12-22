/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLFile_GetTitle(struct SCLFile *file, char **title, int section) __asm__("FUN_08082f38");

int SCLFile_GetTitle(struct SCLFile *file, char **title, int section)
{
    int ret = 1;
    int len = 0;
    int err = 0;
    int crc = 0;

    if (file == 0 || title == 0) {
        ret = 0;
    } else if (file->mode == 1) {
        if (SCL_GetTitle(file->scl, title) != 1)
            ret = 0;
    } else {
        if ((err = SCLFile_FindTag(file->bstr, 0x534d4c20, section)) != 0) {
            ret = 0;
        } else {
            if (file->version > 2)
                ret = (err = StarRec_BStrReadInt32(file->bstr, &crc)) == 0;
            if (ret == 1) {
                if ((err = StarRec_BStrStrLen(file->bstr, &len)) != 0)
                    ret = 0;
                else if ((*title = internStarRec_PAL_calloc(len + 1, 1)) == 0)
                    ret = 0;
                else if ((err = StarRec_BStrReadString8(file->bstr, *title)) != 0)
                    ret = 0;
                else if (file->version > 2)
                    ret = StarRec_Crc32Calc(*title, len) == crc;
            }
        }
        if (ret == 0 && *title != 0) {
            internStarRec_PAL_free(*title);
            *title = 0;
        }
    }
    return ret;
}
