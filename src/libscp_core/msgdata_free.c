#include "scp.h"

typedef struct MsgData {
    int a[1];
    void *second;
    void *first;
} MsgData;

typedef struct MsgOwner {
    int a[18];
    void *cfg;
} MsgOwner;

int ConfigMgr_FreeStringArray(void *c, char ***array);
int sMsgData_Free(MsgOwner *o, MsgData **pp) __asm__("FUN_0001603c");

int sMsgData_Free(MsgOwner *o, MsgData **pp)
{
    int ret = 0;
    MsgData *p;

    if (o == NULL) {
        ret = 1;
    } else if (pp == NULL) {
        ret = 1;
    } else if ((p = *pp) == NULL) {
        ret = 1;
    } else {
        if (p->first != NULL) {
            if (ConfigMgr_FreeStringArray(o->cfg, (char ***)&p->first) != 0) {
                ret = 4;
            }
        }
        p = *pp;
        if (p->second != NULL) {
            if (ConfigMgr_FreeStringArray(o->cfg, (char ***)&p->second) != 0) {
                ret = 4;
            }
        }
        internStarRec_PAL_free(*pp);
        *pp = NULL;
    }
    return ret;
}
