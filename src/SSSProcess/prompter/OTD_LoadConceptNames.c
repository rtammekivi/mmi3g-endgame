/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "otd.h"

int OTD_LoadConceptNames(void *s, struct OtdText **list, int id)
{
    struct OtdText *p = 0;
    int ret = 1;
    int count = 0;
    int size = 0;
    int rc;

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
        } else if (size == 0 || StarRec_BStrReadInt32(s, &count) != 0) {
            ret = 0;
        } else {
            if (count <= 0) {
                if (count != 0)
                    ret = 0;
            } else if ((p = *list = internStarRec_PAL_calloc(count + 1, 8)) == 0) {
                ret = 0;
            } else {
                while (count > 0) {
                    p->id = -1;
                    if (StarRec_BStrReadInt32(s, &p->id) != 0 || p->id < 0 || (p->text = OTD_ReadString16(s)) == 0) {
                        ret = 0;
                        count = 0;
                    } else {
                        p++;
                        count--;
                    }
                }
                if (ret == 0) {
                    if (*list != 0)
                        OTD_FreeConceptNames(list);
                } else {
                    p->text = 0;
                    p->id = -1;
                }
            }
        }
    }
    return ret;
}
