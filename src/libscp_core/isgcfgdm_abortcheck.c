#include "scp.h"

typedef struct CheckGcf {
    int type;
    int a4;
    int value;
    void *service;
    void *message;
} CheckGcf;

typedef struct ISGcfGdm {
    void *core;
    void *disp;
    void *svc;
    void *comp;
    int pending;
    StarRec_PAL_Mutex mutex;
    int a24;
    int active;
    int value;
} ISGcfGdm;

int GCFStruct_Init(CheckGcf **gcf);
int GCFStruct_AddGCFAddr(void **addr, const char *name);
int GCFStruct_FreeGCFStruct(CheckGcf *gcf);
int CDispatcher_SendGCFStruct2Router(void *d, CheckGcf *gcf);
int sISGcfGdm_AbortCheck(ISGcfGdm *s) __asm__("FUN_00032400");
extern const char gdmName[] __asm__("d_00053090") __attribute__((visibility("hidden")));
extern const char gdmGetDlgVerInfo[] __asm__("d_0005307c") __attribute__((visibility("hidden")));

int sISGcfGdm_AbortCheck(ISGcfGdm *s)
{
    int ret = 0;
    register ISGcfGdm *c __asm__ ("r8") = s;
    CheckGcf *gcf;
    void *d;
    int rc;

    if (c == NULL) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 7;
    } else {
        if (c->pending == 1) {
            c->pending = 0;
            if (c->active == 1) {
                gcf = NULL;
                rc = 0;
                if (GCFStruct_Init(&gcf) != 0 || GCFStruct_AddGCFAddr(&gcf->service, gdmName) != 0 ||
                    GCFStruct_AddGCFAddr(&gcf->message, gdmGetDlgVerInfo) != 0) {
                    rc = 7;
                } else {
                    d = c->disp;
                    gcf->value = c->value;
                    gcf->type = 3;
                    if (CDispatcher_SendGCFStruct2Router(d, gcf) != 0) {
                        rc = 7;
                    } else {
                        gcf = NULL;
                    }
                }
                if (rc != 0 && gcf != NULL) {
                    GCFStruct_FreeGCFStruct(gcf);
                }
                ret = rc;
            }
        }
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
