#include "scp.h"

typedef struct RmssDet {
    char a0[0x58];
    void *dispatch;
    void *ctx;
    char a60[0xb0];
    int rid;
    char msg[0x20];
    StarRec_PAL_Thread thread;
    int a138;
    int flag;
} RmssDet;

extern const char rmssFile2[] __asm__("d_00055c2c") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int dispatch_unblock(void *ctp);
void dispatch_context_free(void *ctp);
int resmgr_detach(void *dpp, int id, unsigned flags);
int dispatch_destroy(void *dpp);
int sRmss_Detach(RmssDet *p) __asm__("FUN_0003b474");

int sRmss_Detach(RmssDet *p)
{
    int ret = 0;
    void *tmp = NULL;

    if (p == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_Detach(): invalid parameter \"pRmss\".", rmssFile2, 2115, 1, 1);
        ret = 1;
    } else {
        if (p->ctx != NULL) {
            if (p->thread != NULL) {
                p->flag = 1;
                dispatch_unblock(p->ctx);
                if (StarRec_PAL_ThreadWait(p->thread, (int)&tmp) != 0) {
                    CDM_ThrowMsg(p->msg, "sRmss_Detach(): StarRec_PAL_ThreadWait() failed.", rmssFile2, 2137, 1, 1);
                    ret = 5;
                } else {
                    p->flag = 0;
                    if (StarRec_PAL_ThreadDeInit(&p->thread) != 0) {
                        CDM_ThrowMsg(p->msg, "sRmss_Detach(): StarRec_PAL_ThreadDeInit() failed.", rmssFile2, 2149,
                                     1, 1);
                        ret = 5;
                    }
                }
            }
            dispatch_context_free(p->ctx);
            p->ctx = NULL;
        }
        if (p->dispatch != NULL) {
            if (p->rid != -1) {
                if (resmgr_detach(p->dispatch, p->rid, 0) != 0) {
                    CDM_ThrowMsg(p->msg, "sRmss_Detach(): resmgr_detach() failed.", rmssFile2, 2172, 1, 1);
                    ret = 5;
                } else {
                    p->rid = -1;
                }
            }
            if (dispatch_destroy(p->dispatch) != 0) {
                CDM_ThrowMsg(p->msg, "sRmss_Detach(): dispatch_destroy() failed.", rmssFile2, 2186, 1, 1);
                ret = 5;
            } else {
                p->dispatch = NULL;
            }
        }
    }
    return ret;
}
