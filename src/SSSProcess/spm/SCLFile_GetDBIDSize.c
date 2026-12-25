/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCLFile_GetDBIDSize(struct SCLFile *file, int *value, int section) __asm__("FUN_0808373c");

int SCLFile_GetDBIDSize(struct SCLFile *file, int *value, int section)
{
    int ret = 1;
    int err = 0;
    int crc = 0;
    int res = 0;

    if (file == 0 || value == 0) {
        ret = 0;
    } else if (file->mode == 1) {
        res = SCL_GetF20(file->scl, value);
        if (res != 1)
            ret = 0;
    } else {
        err = SCLFile_FindTag(file->bstr, 0x44424944, section);
        if (err != 0) {
            ret = 0;
        } else if (StarRec_BStrReadInt32(file->bstr, &crc) != 0) {
            ret = 0;
        } else if (StarRec_BStrReadInt32(file->bstr, value) != 0) {
            ret = 0;
        } else {
            ret = StarRec_Crc32Calc(value, 4) == crc;
        }
    }
    return ret;
}
