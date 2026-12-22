/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

struct SCLFile {
    void *bstr;
    void *bin;
    int version;
    int binary;
};

int StarRec_BStrReadInt32(void *bstr, int *value);
unsigned StarRec_Crc32Calc(const void *data, int size);
int SCLFile_FindTag(void *bstr, int tag) __asm__("FUN_08082c38");
int SCLFile_ReadInt32(struct SCLFile *file, int *value) __asm__("FUN_08082adc");

int SCLFile_ReadInt32(struct SCLFile *file, int *value)
{
    int crc = 0;
    int ret = 1;

    if (file == 0 || value == 0 || file->bstr == 0) {
        ret = 0;
    } else {
        if (file->version > 2)
            ret = StarRec_BStrReadInt32(file->bstr, &crc) == 0;
        if (ret == 1)
            ret = StarRec_BStrReadInt32(file->bstr, value) == 0;
        if (file->version > 2 && ret == 1) {
            if (crc != StarRec_Crc32Calc(value, 4))
                ret = 0;
        }
    }
    return ret;
}
