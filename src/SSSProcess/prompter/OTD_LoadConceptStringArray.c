/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "otd.h"

int OTD_LoadConceptStringArray(void *s, unsigned short * **list, int id)
{
    unsigned short * *p = 0;
    int ret = 1;
    int count = 0;
    int size = 0;
    int rc;
    int n;

    if (s == 0) {
        ret = 0;
    } else if (list == 0) {
        ret = 0;
    } else if (*list != 0) {
        ret = 0;
    } else if (id <= 0) {
        ret = 0;
    } else {
        rc = StarRec_BStrFindBlock(s, id, &size);
        if (rc != 0) {
            if (rc != 8)
                ret = 0;
        } else if (size == 0 || StarRec_BStrReadInt32(s, &count) != 0 || (((unsigned int)count >> 16) & 0xff) != 13) {
            ret = 0;
        } else {
            n = count & 0xffff;
            if (n <= 0) {
                if (n != 0)
                    ret = 0;
            } else if ((p = *list = internStarRec_PAL_calloc(n + 1, 4)) == 0) {
                ret = 0;
            } else {
                while (n > 0) {
                    *p = OTD_ReadString16(s);
                    if (*p == 0) {
                        ret = 0;
                        n = 0;
                        if (*list != 0)
                            OTD_FreeConceptStringArray(list);
                    } else {
                        p++;
                        n--;
                    }
                }
                if (ret != 0)
                    *p = 0;
            }
        }
    }
    return ret;
}
