/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

extern const char dml_modeWb[] __asm__("d_08240764");

int DmlMgrDeviceList_Save(void *list, const char *path)
{
    struct DmlMgrDeviceList *l = list;
    int ret = 0;
    unsigned int crc[2];
    void *fp;
    unsigned int i;

    crc[0] = 0;
    crc[1] = 0;
    if (list == 0)
        ret = 3;
    else if (path == 0)
        ret = 3;
    else {
        fp = StarRec_PAL_fopen(path, dml_modeWb);
        if (fp == 0)
            ret = 1;
        else {
            crc[0] = StarRec_Crc32Calc(l->devices, l->count * sizeof(struct DmlMgrDevice));
            crc[1] = StarRec_Crc32Calc(l, 40);
            if (StarRec_PAL_fwrite(&crc[0], 4, 1, fp) != 1)
                ret = 1;
            else if (StarRec_PAL_fwrite(&crc[1], 4, 1, fp) != 1)
                ret = 1;
            else {
                for (i = 0; i < l->count;) {
                    ret = DmlMgrDeviceList_WriteDevice(&l->devices[i++], fp);
                    if (ret != 0)
                        break;
                }
            }
            StarRec_PAL_fclose(fp);
        }
    }
    return ret;
}
