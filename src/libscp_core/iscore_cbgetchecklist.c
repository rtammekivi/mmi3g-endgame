#include "scp.h"

typedef struct CheckNode {
    const char *name;
    unsigned int result;
    struct CheckNode *next;
} CheckNode;

typedef struct ISCoreCl {
    void *disp;
    int a4;
    int a8;
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[4];
    void *postChecks;
    int a60[2];
    CheckNode *checks;
} ISCoreCl;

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
int sNameList_Find(void *list, const char *name, void **out) __asm__("FUN_00031184");
int sIntegrity_Text(ISCoreCl *c, unsigned int index, const char **out) __asm__("FUN_0002c9c4");
int sISCore_SendNestedListFVResp(ISCoreCl *c, void *hdr, const char *name, void *list, const char *resp, int code)
    __asm__("FUN_0002da90");
int sISCore_CBGetCheckList(ISCoreCl *c, ISCall *call) __asm__("FUN_0002e51c");

static __inline__ int sISCore_GetCheckListFV(ISCoreCl *s, const char *name, void **out)
{
    int ret = 0;
    void *found = NULL;
    const char *text = NULL;
    void *list = NULL;
    void *item = NULL;
    CheckNode *node;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (GCFStruct_InitListFV(&list, name) != 0) {
        ret = 7;
    } else {
        for (node = s->checks; node != NULL && ret == 0; node = node->next) {
            ret = sNameList_Find(s->postChecks, node->name, &found);
            if (ret == 6) {
                if (GCFStruct_InitListFV(&item, NULL) != 0) {
                    ret = 7;
                } else if (GCFStruct_AppendStringListFV(item, node->name) != 0) {
                    ret = 7;
                } else if ((ret = sIntegrity_Text(s, node->result, &text)) != 0) {
                    ret = 7;
                } else if (GCFStruct_AppendStringListFV(item, text) != 0) {
                    ret = 7;
                } else if (GCFStruct_AppendListFV(list, item) != 0) {
                    ret = 7;
                } else {
                    item = NULL;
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

int sISCore_CBGetCheckList(ISCoreCl *c, ISCall *call)
{
    int ret = 0;
    ISCoreCl *p = c;
    void *hdr = NULL;
    void *list = NULL;
    int code = 0;

    if (p == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(p->disp, "sISCore_CBGetCheckList(): invalid parameter.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(p->disp, "sISCore_CBGetCheckList(): invalid parameter.");
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &hdr) != 0) {
        CDispatcher_SendError2Router(p->disp, "sISCore_CBGetCheckList(): GCFStruct_CreateRespHeader() failed.");
        ret = 1;
    } else if (StarRec_PAL_MutexWait(p->mutex) != 0) {
        CDispatcher_SendError2Router(p->disp, "sISCore_CBGetCheckList(): StarRec_PAL_MutexWait() failed.");
        ret = 1;
    } else {
        if (p->state != 4) {
            CDispatcher_SendError2Router(p->disp, "sISCore_CBGetCheckList(): invalid state.");
            ret = 1;
            code = 2;
        } else if (sISCore_GetCheckListFV(p, "check_list", &list) != 0) {
            CDispatcher_SendError2Router(p->disp, "sISCore_CBGetCheckList(): sISCore_GetCheckListFV() failed.");
            ret = 1;
            code = 7;
        }
        if (hdr != NULL) {
            if (sISCore_SendNestedListFVResp(p, hdr, "check_list", list, "getchecklist_error", code) != 0) {
                CDispatcher_SendError2Router(p->disp, "sISCore_CBGetCheckList(): sISCore_SendListListFVResp() failed.");
                ret = 1;
            } else {
                hdr = NULL;
                list = NULL;
            }
        }
        if (StarRec_PAL_MutexSignal(p->mutex) != 0) {
            CDispatcher_SendError2Router(p->disp, "sISCore_CBGetCheckList(): StarRec_PAL_MutexSignal() failed.");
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
