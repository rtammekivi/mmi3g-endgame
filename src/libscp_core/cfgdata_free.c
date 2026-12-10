#include "scp.h"

typedef struct CfgData {
    int a[2];
    void *cfg;
    void *hook;
    int b[5];
    char **first;
    char **second;
    char **third;
} CfgData;

typedef struct CfgOwner {
    int a[16];
    CfgData d;
} CfgOwner;

int ConfigMgr_FreeStringArray(void *c, char ***array);
int sCfgOwner_Drain(CfgOwner *o) __asm__("FUN_000160c4");
int sCfgOwner_Free(CfgOwner *o) __asm__("FUN_00016138");

int sCfgOwner_Free(CfgOwner *o)
{
    int ret = 0;
    CfgData *d;

    if (o == NULL) {
        ret = 1;
    } else {
        d = &o->d;
        if (d->cfg == NULL) {
            ret = 1;
        } else {
            if (d->hook != NULL) {
                ret = sCfgOwner_Drain(o);
            }
            if (ret == 0) {
                if (d->third != NULL) {
                    if (ConfigMgr_FreeStringArray(d->cfg, &d->third) != 0) {
                        ret = 4;
                    }
                }
                if (ret == 0) {
                    if (o->d.first != NULL) {
                        if (ConfigMgr_FreeStringArray(o->d.cfg, &o->d.first) != 0) {
                            ret = 4;
                        }
                    }
                    if (ret == 0) {
                        if (o->d.second != NULL) {
                            if (ConfigMgr_FreeStringArray(o->d.cfg, &o->d.second) != 0) {
                                ret = 4;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
