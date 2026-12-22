/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLFile_GetInlineData(struct SCLFile *file, char **data) __asm__("FUN_08083534");

int SCLFile_GetInlineData(struct SCLFile *file, char **data)
{
    int crc = 0;
    int err = 0;
    int kind = 0;
    int version = 0;
    int count = 0;
    int width = 0;
    int ret = 1;
    int type = 1;
    int len;
    char *buf = 0;
    int res = 0;

    if (file == 0 || data == 0) {
        ret = 0;
    } else if (file->mode != 1) {
        *data = 0;
        err = SCLFile_FindTag(file->bstr, 0x43494c6e, 1);
        if (err != 0) {
            ret = 0;
        } else if (SCLFile_ReadInt32(file, &kind) != 1) {
            ret = 0;
        } else if ((err = SCLFile_ReadInt32(file, &version)) != 1) {
            ret = 0;
        } else if (kind != 1) {
            ret = 0;
        } else if (version != 2) {
            ret = 0;
        } else if (StarRec_BStrReadInt32(file->bstr, &crc) != 0) {
            ret = 0;
        } else if (StarRec_BStrGetIntArrayInfo(file->bstr, &count, &width, &type) == 0) {
            len = count * width;
            buf = internStarRec_PAL_malloc(len);
            if (buf == 0) {
                ret = 0;
            } else if (StarRec_BStrReadInt8Array(file->bstr, buf) != 0) {
                ret = 0;
            } else {
                if (StarRec_Crc32Calc(buf, len) != crc)
                    ret = 0;
            }
            if (ret == 1)
                *data = buf;
            else if (buf != 0)
                internStarRec_PAL_free(buf);
        } else {
            ret = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}
