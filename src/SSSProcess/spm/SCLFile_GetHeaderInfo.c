/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCL_GetSMLSeparator(struct SCL *scl, char *separator) __asm__("FUN_080849da");
int SCLFile_GetHeaderInfo(struct SCLFile *file, char *separator, char **language, char **encoding, char **country,
                          int section) __asm__("FUN_08083a48");

int SCLFile_GetHeaderInfo(struct SCLFile *file, char *separator, char **language, char **encoding, char **country,
                          int section)
{
    int len = 0;
    int res = 0;
    int ret = 1;
    int crc = 0;
    int hasCrc = 0;
    char *name = 0;
    int err = 0;

    if (file == 0 || separator == 0 || language == 0 || encoding == 0 || country == 0) {
        ret = 0;
    } else if (file->mode == 1) {
        if ((res = SCL_GetF52(file->scl, country)) != 1 || SCL_GetF56(file->scl, encoding) != 1)
            ret = 0;
        else if (SCL_GetLanguage(file->scl, language) != 1 || (res = SCL_GetSMLSeparator(file->scl, separator)) != 1)
            ret = 0;
    } else {
        if (SCLFile_FindTag(file->bstr, 0x534d4c20, section) != 0) {
            ret = 0;
        } else {
            *language = 0;
            *encoding = 0;
            *country = 0;
            if ((err = SCLFile_ReadString(file, &name)) != 1 || SCLFile_ReadString(file, language) != 1) {
                ret = 0;
            } else if (file->version > 2) {
                if (SCLFile_ReadString(file, encoding) != 1)
                    ret = 0;
                if (ret == 1) {
                    if (file->version > 2) {
                        if (StarRec_BStrReadInt32(file->bstr, &crc) != 0)
                            ret = 0;
                    }
                    if (ret == 1) {
                        err = StarRec_BStrReadChar(file->bstr, separator);
                        if (err != 0)
                            ret = 0;
                        else if (file->version > 2)
                            ret = StarRec_Crc32Calc(separator, 1) == crc;
                        if (ret == 1) {
                            *country = 0;
                            if (file->version > 2)
                                hasCrc = StarRec_BStrReadInt32(file->bstr, &crc) == 0;
                            if (StarRec_BStrStrLen(file->bstr, &len) != 0 && hasCrc != 0)
                                ret = 0;
                            if (hasCrc && ret == 1) {
                                if ((*country = internStarRec_PAL_calloc(len + 1,
                                                                         1)) == 0 || StarRec_BStrReadString8(file->bstr, *country) != 0) {
                                    ret = 0;
                                } else if (file->version > 2) {
                                    if (StarRec_Crc32Calc(*country, len) != crc)
                                        ret = 0;
                                }
                            }
                        }
                    }
                }
            } else {
                *country = 0;
                *encoding = 0;
                *separator = ';';
            }
        }
        if (ret == 0) {
            if (*country != 0) {
                internStarRec_PAL_free(*country);
                *country = 0;
            }
            if (*language != 0) {
                internStarRec_PAL_free(*language);
                *language = 0;
            }
            if (*encoding != 0) {
                internStarRec_PAL_free(*encoding);
                *encoding = 0;
            }
        }
    }
    if (name != 0) {
        internStarRec_PAL_free(name);
        name = 0;
    }
    return ret;
}
