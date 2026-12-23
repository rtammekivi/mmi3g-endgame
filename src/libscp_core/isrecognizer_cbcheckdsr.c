#include "scp.h"

typedef struct VerFV {
    struct VerFV *next;
    int a4[4];
    struct VerFV *val;
} VerFV;

typedef struct VerComp {
    void *id;
} VerComp;

typedef struct VerMsg {
    int type;
    int a4;
    int id;
    VerComp *comp;
    int a16;
    int a20;
    void *list;
} VerMsg;

typedef struct ISRecognizer {
    void *core;
    void *disp;
    int a8;
    int a12;
    int state;
    StarRec_PAL_Mutex mutex;
    int a24[5];
    int a44;
    int pending;
} ISRecognizer;

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetIdentifier(VerMsg *msg, const char *name, char **value);
int GCFStruct_GetNextFV4Name(void *list, const char *name, VerFV **fv);
int StarRec_PAL_strcmp(const char *a, const char *b);
int ISCore_SetNeedVerStr(void *core, VerFV *name, VerFV *version) __asm__("FUN_0002ff80");
int ISCore_SetDefVerStr(void *core, VerFV *name, VerFV *version) __asm__("FUN_0002dc10");
int ISCore_SetCheckResult(void *core, void *comp, int result) __asm__("FUN_0002fb78");
int sISRecognizer_CbCheckDsr(ISRecognizer *s, VerMsg *msg) __asm__("FUN_000343a8");

int sISRecognizer_CbCheckDsr(ISRecognizer *s, VerMsg *msg)
{
    int ret = 0;
    int result = 3;
    ISRecognizer *d = s;
    char *text = NULL;
    VerFV *fv = NULL;
    VerFV *item;
    VerFV *name;

    if (s == NULL) {
        ret = 1;
    } else if (msg == NULL) {
        CDispatcher_SendError2Router(d->disp, "sISRecognizer_CbCheckDsr(): invalid parameter.");
        ret = 1;
    } else if (msg->type != 2) {
        CDispatcher_SendError2Router(d->disp, "sISRecognizer_CbCheckDsr(): invalid parameter.");
        ret = 1;
    } else if (StarRec_PAL_MutexWait(d->mutex) != 0) {
        CDispatcher_SendError2Router(d->disp, "sISRecognizer_CbCheckDsr(): StarRec_PAL_MutexWait() failed.");
        ret = 1;
    } else {
        if (d->state == 1 && msg->id == d->pending) {
            d->a44 = 0;
            d->state = 0;
            if (GCFStruct_GetIdentifier(msg, "checkdsr_error", &text) != 0) {
                CDispatcher_SendError2Router(d->disp, "sISRecognizer_CbCheckDsr(): GCFStruct_GetIdentifier() failed.");
                ret = 1;
            } else if (StarRec_PAL_strcmp("SSS_OK", text) == 0) {
                result = 1;
                if (GCFStruct_GetNextFV4Name(msg->list, "need_version_list", &fv) != 0) {
                    CDispatcher_SendError2Router(d->disp,
                                                 "sISRecognizer_CbCheckDsr(): GCFStruct_GetNextFV4Name() failed.");
                    ret = 1;
                } else {
                    fv = fv->val;
                    while ((fv != NULL) & (ret == 0)) {
                        item = fv->val;
                        if (item != NULL) {
                            name = item->val;
                            item = item->next;
                            if (ISCore_SetNeedVerStr(d->core, name, item->val) != 0) {
                                CDispatcher_SendError2Router(
                                    d->disp, "sISSpm_CbGetVersionInfo(): ISCore_SetNeedVerStr() failed.");
                                ret = 1;
                            }
                        }
                        if (ret == 0) {
                            fv = fv->next;
                        }
                    }
                    if (ret == 0) {
                        if (GCFStruct_GetNextFV4Name(msg->list, "def_version_list", &fv) != 0) {
                            CDispatcher_SendError2Router(
                                d->disp, "sISRecognizer_CbCheckDsr(): GCFStruct_GetNextFV4Name() failed.");
                            ret = 1;
                        } else {
                            fv = fv->val;
                            while ((fv != NULL) & (ret == 0)) {
                                item = fv->val;
                                if (item != NULL) {
                                    name = item->val;
                                    item = item->next;
                                    if (ISCore_SetDefVerStr(d->core, name, item->val) != 0) {
                                        CDispatcher_SendError2Router(
                                            d->disp, "sISRecognizer_CbCheckDsr(): ISCore_SetDefVerStr() failed.");
                                        ret = 1;
                                    }
                                }
                                if (ret == 0) {
                                    fv = fv->next;
                                }
                            }
                        }
                    }
                }
            }
            if (ret == 0) {
                if (ISCore_SetCheckResult(d->core, msg->comp->id, result) != 0) {
                    CDispatcher_SendError2Router(d->disp,
                                                 "sISRecognizer_CbCheckDsr(): ISCore_SetCheckResult() failed.");
                    ret = 1;
                }
            }
        }
        if (StarRec_PAL_MutexSignal(d->mutex) != 0) {
            CDispatcher_SendError2Router(d->disp, "sISRecognizer_CbCheckDsr(): StarRec_PAL_MutexSignal() failed.");
            ret = 1;
        }
    }
    return ret;
}
