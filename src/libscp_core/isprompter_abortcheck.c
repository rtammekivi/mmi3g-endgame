#include "scp.h"

typedef struct CheckGcf {
    int type;
    int a4;
    int value;
    void *service;
    void *message;
} CheckGcf;

typedef struct ISPrompter {
    void *core;
    void *disp;
    void *svc;
    void *comp;
    int pending;
    StarRec_PAL_Mutex mutex;
    int a24;
    int a28;
    int active;
    int value;
} ISPrompter;

int GCFStruct_Init(CheckGcf **gcf);
int GCFStruct_AddGCFAddr(void **addr, const char *name);
int GCFStruct_FreeGCFStruct(CheckGcf *gcf);
int CDispatcher_SendGCFStruct2Router(void *d, CheckGcf *gcf);
int sISPrompter_AbortCheck(ISPrompter *s) __asm__("FUN_000335b4");
extern const char prompterName[] __asm__("d_00053924") __attribute__((visibility("hidden")));
extern const char prompterCheckOtd[] __asm__("d_00053914") __attribute__((visibility("hidden")));

int sISPrompter_AbortCheck(ISPrompter *s)
{
    int ret = 0;
    register ISPrompter *c __asm__ ("r8") = s;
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
                if (GCFStruct_Init(&gcf) != 0 || GCFStruct_AddGCFAddr(&gcf->service, prompterName) != 0 ||
                    GCFStruct_AddGCFAddr(&gcf->message, prompterCheckOtd) != 0) {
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
