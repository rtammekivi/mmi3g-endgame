#include "scp.h"

typedef struct RmCloseAttr {
    char a0[276];
    int msg;
} RmCloseAttr;

typedef struct RmCloseOcb {
    RmCloseAttr *attr;
} RmCloseOcb;

extern const char rmssMainFile[] __asm__("d_00055c2c") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int iofunc_attr_lock(RmCloseAttr *attr);
int iofunc_attr_unlock(RmCloseAttr *attr);
int iofunc_ocb_detach(void *ctp, RmCloseOcb *ocb);
int sRmss_SubDestroy(RmCloseAttr *attr, RmCloseOcb **ocb) __asm__("FUN_0003ad84");
int sRmss_RmClose(void *ctp, void *reserved, RmCloseOcb *ocb) __asm__("FUN_0003af94");

int sRmss_RmClose(void *ctp, void *reserved, RmCloseOcb *arg)
{
    RmCloseOcb *ocb = arg;
    int ret = 0;
    register RmCloseAttr *t __asm__("r4");
    RmCloseAttr *a;
    int *m;

    if (ocb == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_RmClose(): invalid parameter \"pResMgrOcb\".", rmssMainFile, 898, 1, 1);
        ret = 22;
    } else if ((t = ocb->attr) == NULL) {
        CDM_ThrowMsg(t, "sRmss_RmClose(): invalid parameter \"pResMgrOcb->attr\".", rmssMainFile, 904, 1, 1);
        ret = 22;
    } else if (m = &t->msg, a = t, ctp == NULL) {
        CDM_ThrowMsg(m, "sRmss_RmClose(): invalid parameter \"pResMgrContext\".", rmssMainFile, 915, 1, 1);
        ret = 22;
    } else if (iofunc_attr_lock(a) != 0) {
        CDM_ThrowMsg(m, "sRmss_RmClose(): iofunc_attr_lock() failed.", rmssMainFile, 924, 1, 1);
        ret = 14;
    } else {
        iofunc_ocb_detach(ctp, ocb);
        if (iofunc_attr_unlock(a) != 0) {
            CDM_ThrowMsg(m, "sRmss_RmClose(): iofunc_attr_unlock() failed.", rmssMainFile, 940, 1, 1);
            ret = 14;
        }
        if (sRmss_SubDestroy(a, &ocb) != 0) {
            CDM_ThrowMsg(m, "sRmss_RmClose(): sRmss_SubDestroy() failed.", rmssMainFile, 949, 1, 1);
            ret = 14;
        }
    }
    return ret;
}
