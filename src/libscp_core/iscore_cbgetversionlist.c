#include "scp.h"

typedef struct VerStrNode {
    const char *name;
    const char *value;
    int a8;
    struct VerStrNode *next;
} VerStrNode;

typedef struct VerNumNode {
    const char *name;
    int set;
    unsigned char v[3];
    int a12;
    struct VerNumNode *next;
} VerNumNode;

typedef struct VerString {
    char *text;
} VerString;

typedef struct ISCoreVl {
    void *disp;
    int a4;
    int a8;
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[9];
    VerStrNode *defStrings;
    VerNumNode *defNumbers;
} ISCoreVl;

typedef struct ISCall {
    int messageType;
} ISCall;

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_CreateRespHeader(ISCall *call, void **hdr);
int GCFStruct_FreeGCFStruct(void *hdr);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_AppendStringListFV(void *fv, const char *value);
int GCFStruct_AppendListFV(void *fv, void *list);
int dynstring_init(VerString **ds);
int dynstring_deInit(VerString **ds);
int dynstring_reset(VerString *ds);
int dynstring_sprintf(VerString *ds, const char *format, ...);
int sISCore_SendNestedListFVResp(ISCoreVl *c, void *hdr, const char *name, void *list, const char *resp, int code)
    __asm__("FUN_0002da90");
int sISCore_CBGetVersionList(ISCoreVl *c, ISCall *call) __asm__("FUN_0002e7b0");

static const char invalidParameter[] __attribute__((aligned(4))) = "sISCore_CBGetVersionList(): invalid parameter.";
static const char createRespHeaderFailed[] __attribute__((aligned(4))) =
    "sISCore_CBGetVersionList(): GCFStruct_CreateRespHeader() failed.";
static const char mutexWaitFailed[] __attribute__((aligned(4))) =
    "sISCore_CBGetVersionList(): StarRec_PAL_MutexWait() failed.";
static const char invalidState[] __attribute__((aligned(4))) = "sISCore_CBGetVersionList(): invalid state.";
static const char versionListName[] __attribute__((aligned(4))) = "version_list";
static const char systemId[] __attribute__((aligned(4))) = "ID_SYS";
static const char systemVersion[] __attribute__((aligned(4))) = "SCP__Rel_P001_Trunk__08451A";
const char versionFormat[] __asm__("d_00050e14") __attribute__((visibility("hidden"), aligned(4))) = "%d.%d.%d";
static const char getVersionListFailed[] __attribute__((aligned(4))) =
    "sISCore_GetVersionListFV(): sISCore_GetVersionListFV() failed.";
static const char errorName[] __attribute__((aligned(4))) = "getversionlist_error";
static const char sendRespFailed[] __attribute__((aligned(4))) =
    "sISCore_CBGetVersionList(): sISCore_SendListListFVResp() failed.";
static const char mutexSignalFailed[] __attribute__((aligned(4))) =
    "sISCore_CBGetVersionList(): StarRec_PAL_MutexSignal() failed.";

static __inline__ int sISCore_GetVersionListFV(ISCoreVl *s, const char *name, void **out)
{
    int ret = 0;
    void *list = NULL;
    void *item = NULL;
    VerString *ds = NULL;
    unsigned int i;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (GCFStruct_InitListFV(&list, name) != 0) {
        ret = 7;
    } else {
        VerStrNode sys;
        VerStrNode *node;
        VerNumNode *num;

        sys.name = systemId;
        sys.value = systemVersion;
        sys.a8 = 0;
        sys.next = NULL;
        for (i = 0; i < 2; i++) {
            if (i == 0) {
                node = &sys;
            } else {
                node = s->defStrings;
            }
            while (node != NULL && ret == 0) {
                if (node->value != NULL && *node->value != 0) {
                    if (GCFStruct_InitListFV(&item, NULL) != 0) {
                        ret = 7;
                    } else if (GCFStruct_AppendStringListFV(item, node->name) != 0) {
                        ret = 7;
                    } else if (GCFStruct_AppendStringListFV(item, node->value) != 0) {
                        ret = 7;
                    } else if (GCFStruct_AppendListFV(list, item) != 0) {
                        ret = 7;
                    } else {
                        item = NULL;
                    }
                }
                if (ret == 0) {
                    node = node->next;
                }
            }
        }
        if (ret == 0) {
            if (dynstring_init(&ds) != 0) {
                ret = 7;
            } else {
                num = s->defNumbers;
                while (num != NULL && ret == 0) {
                    if (num->set == 1) {
                        if (GCFStruct_InitListFV(&item, NULL) != 0) {
                            ret = 7;
                        } else if (GCFStruct_AppendStringListFV(item, num->name) != 0) {
                            ret = 7;
                        } else if (dynstring_sprintf(ds, versionFormat, num->v[0], num->v[1], num->v[2]) != 0) {
                            ret = 7;
                        } else if (GCFStruct_AppendStringListFV(item, ds->text) != 0) {
                            ret = 7;
                        } else if (dynstring_reset(ds) != 0) {
                            ret = 7;
                        } else if (GCFStruct_AppendListFV(list, item) != 0) {
                            ret = 7;
                        } else {
                            item = NULL;
                        }
                    }
                    if (ret == 0) {
                        num = num->next;
                    }
                }
                if (dynstring_deInit(&ds) != 0) {
                    ret = 7;
                }
            }
        }
        if (ret == 0) {
            *out = list;
        } else {
            if (item != NULL) {
                GCFStruct_FreeFV(item);
            }
            if (list != NULL) {
                GCFStruct_FreeFV(list);
            }
        }
    }
    return ret;
}

int sISCore_CBGetVersionList(ISCoreVl *c, ISCall *call)
{
    int ret = 0;
    ISCoreVl *p = c;
    void *hdr = NULL;
    void *list = NULL;
    int code = 0;

    if (p == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(p->disp, invalidParameter);
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(p->disp, invalidParameter);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &hdr) != 0) {
        CDispatcher_SendError2Router(p->disp, createRespHeaderFailed);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(p->mutex) != 0) {
        CDispatcher_SendError2Router(p->disp, mutexWaitFailed);
        ret = 1;
    } else {
        if (p->state != 0 && p->state != 4) {
            CDispatcher_SendError2Router(p->disp, invalidState);
            ret = 1;
            code = 2;
        } else if (sISCore_GetVersionListFV(p, versionListName, &list) != 0) {
            CDispatcher_SendError2Router(p->disp, getVersionListFailed);
            ret = 1;
            code = 7;
        }
        if (hdr != NULL) {
            if (sISCore_SendNestedListFVResp(p, hdr, versionListName, list, errorName, code) != 0) {
                CDispatcher_SendError2Router(p->disp, sendRespFailed);
                ret = 1;
            } else {
                hdr = NULL;
                list = NULL;
            }
        }
        if (StarRec_PAL_MutexSignal(p->mutex) != 0) {
            CDispatcher_SendError2Router(p->disp, mutexSignalFailed);
            ret = 1;
        }
    }
    if (ret != 0) {
        if (hdr != NULL) {
            GCFStruct_FreeGCFStruct(hdr);
        }
        if (list != NULL) {
            GCFStruct_FreeFV(list);
        }
    }
    return ret;
}
