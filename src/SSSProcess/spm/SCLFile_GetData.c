/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLFile_GetData(struct SCLFile *file, char **data, int *size, int section) __asm__("FUN_08083408");

int SCLFile_GetData(struct SCLFile *file, char **data, int *size, int section)
{
    int ret = 1;
    int crc = 0;
    int len = 0;
    int count = 0;
    int err = 0;
    int width = 0;
    int res = 0;
    int type = 1;
    char *buf = 0;

    if (file == 0 || data == 0 || size == 0) {
        ret = 0;
    } else if (file->mode == 1) {
        if ((err = SCL_GetInfo(file->scl, data, size)) != 1)
            ret = 0;
    } else {
        *data = 0;
        *size = 0;
        if ((res = SCLFile_FindTag(file->bstr, 0x53434c20, section)) != 0) {
            ret = 0;
        } else {
            if (file->version > 2) {
                res = StarRec_BStrReadInt32(file->bstr, &crc);
                if (res != 0)
                    ret = 0;
            }
            if (ret == 1) {
                err = StarRec_BStrGetIntArrayInfo(file->bstr, &count, &width, &type);
                if (err == 0) {
                    len = count * width;
                    if ((buf = internStarRec_PAL_malloc(len)) != 0) {
                        if ((err = StarRec_BStrReadInt8Array(file->bstr, buf)) != 0) {
                            ret = 0;
                        } else if (file->version > 2) {
                            if (StarRec_Crc32Calc(buf, len) != crc)
                                ret = 0;
                        }
                        if (ret == 1) {
                            *data = buf;
                            *size = len;
                        } else {
                            internStarRec_PAL_free(buf);
                            buf = 0;
                            *data = 0;
                            *size = 0;
                        }
                    } else {
                        ret = 0;
                    }
                } else {
                    ret = 0;
                }
            }
        }
    }
    return ret;
}
