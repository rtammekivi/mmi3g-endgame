/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

extern const char dml_modeRb[] __asm__("d_08240768");

int DmlMgrDeviceList_Load(void *list, const char *path)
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
        fp = StarRec_PAL_fopen(path, dml_modeRb);
        if (fp != 0) {
            if (StarRec_PAL_fread(&crc[0], 4, 1, fp) != 1)
                ret = 1;
            else if (StarRec_PAL_fread(&crc[1], 4, 1, fp) != 1)
                ret = 1;
            else if (crc[1] != StarRec_Crc32Calc(list, 40))
                ret = 1;
            else {
                for (i = 0; i < l->count;) {
                    ret = DmlMgrDeviceList_ReadDevice(&l->devices[i++], fp);
                    if (ret != 0)
                        break;
                }
                if (ret != 1) {
                    if (crc[0] != StarRec_Crc32Calc(l->devices, l->count * sizeof(struct DmlMgrDevice)))
                        ret = 1;
                    else {
                        for (i = 0; i < l->count; i++)
                            l->devices[i].age++;
                    }
                }
            }
            StarRec_PAL_fclose(fp);
        } else
            ret = 1;
        if (ret == 1) {
            if (DmlMgrDeviceList_Clear(list) == 0)
                ret = DmlMgrDeviceList_Save(list, path);
        }
    }
    return ret;
}
