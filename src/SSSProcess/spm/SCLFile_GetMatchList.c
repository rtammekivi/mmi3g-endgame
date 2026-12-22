/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SPMGetPath(void *cdispatcher, const char *key, const char *name, char **path) __asm__("FUN_08078a0c");
int SCLFile_GetMatchList(void *cdispatcher, struct SCLFile *file, char **path, char **language) __asm__("FUN_08082d4c");

extern char s_0814a4c8[];

int SCLFile_GetMatchList(void *cdispatcher, struct SCLFile *file, char **path, char **language)
{
    int ret = 1;
    char *name = 0;
    char *file2 = 0;
    int err = 0;
    int crc = 0;
    int len = 0;
    int res = 0;

    if (cdispatcher == 0 || file == 0 || path == 0 || language == 0) {
        ret = 0;
    } else if (file->mode == 1) {
        err = SCL_GetLanguage(file->scl, language);
        if (err != 1)
            ret = 0;
        else if (SCL_GetTitle(file->scl, &name) != 1)
            ret = 0;
    } else if ((res = StarRec_BStrFindBlock(file->bstr, 0x534d4c20, &len)) != 0) {
        ret = 0;
    } else {
        if (file->version > 2 && StarRec_BStrReadInt32(file->bstr, &crc) != 0)
            ret = 0;
        if (ret == 1) {
            if (StarRec_BStrStrLen(file->bstr, &len) != 0)
                ret = 0;
            else if ((name = internStarRec_PAL_calloc(len + 1, 1)) == 0 || (err = StarRec_BStrReadString8(file->bstr,
                                                                                                          name)) != 0)
                ret = 0;
            else if (file->version > 2)
                ret = StarRec_Crc32Calc(name, len) == crc;
        }
        if (ret == 1) {
            if (file->version > 2 && StarRec_BStrReadInt32(file->bstr, &crc) != 0)
                ret = 0;
            if (ret == 1) {
                if (StarRec_BStrStrLen(file->bstr, &len) != 0) {
                    ret = 0;
                } else if ((*language = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                    ret = 0;
                } else if (StarRec_BStrReadString8(file->bstr, *language) != 0) {
                    internStarRec_PAL_free(*path);
                    *path = 0;
                    ret = 0;
                } else if (file->version > 2) {
                    ret = StarRec_Crc32Calc(*language, len) == crc;
                }
            }
        }
    }
    if (path != 0 && ret == 1 && cdispatcher != 0) {
        if ((err = SPMGetPath(cdispatcher, s_0814a4c8, name, &file2)) != 1)
            ret = 0;
        else
            *path = file2;
    }
    if (name != 0 && file != 0 && file->mode == 0) {
        internStarRec_PAL_free(name);
        name = 0;
    }
    return ret;
}
