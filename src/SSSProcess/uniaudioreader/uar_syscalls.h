#include "uar.h"

struct GCFListElem {
    struct GCFListElem *next;
    int f4[4];
    char *string;
};

struct GCFFV {
    int f0[5];
    struct GCFListElem *list;
};

struct GCFStruct {
    unsigned int type;
    unsigned int ctrl;
    int id;
    int f12[3];
    void *fvs;
};

typedef int (*GCFListener)(void *handle, struct GCFStruct *gcfstrct);

int uarSysCallRegisterSystemCalls(struct uar *uar) __asm__("FUN_0809d3d4");
int uarSysCallCtrlReset(void *handle, struct GCFStruct *gcfstrct) __asm__("FUN_0809d750");
int uarSysCallSvcComp_SendIdentFVResp(struct uar *uar, struct GCFStruct *callGCFStruct, const char *respFVName,
                                      const char *respFVValue) __asm__("FUN_0809d99c");
int uarSysCallGetStatusCallback(void *handle, struct GCFStruct *gcfstrct) __asm__("FUN_0809dac8");
int uarSysCallStopCallback(void *handle, struct GCFStruct *gcfstrct) __asm__("FUN_0809dbf8");
int uarSysCallPlayCallback(void *handle, struct GCFStruct *gcfstrct) __asm__("FUN_0809dcf8");
int uarSysCallWaitCallback(void *handle, struct GCFStruct *gcfstrct) __asm__("FUN_0809e0d8");
int uarSysCallWaitResponse(struct uar *uar, struct GCFStruct *gcfRef, const char *result) __asm__("FUN_0809e2e8");
int uarAbortWaitCallback(void *handle, struct GCFStruct *gcfstrct) __asm__("FUN_0809e490");

unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
char *StarRec_PAL_strcat(char *d, const char *s);
int CDispatcher_AddCtrlMsgListener(void *cdispatcher, int instId, int ctrl, GCFListener fn, void *arg);
int CDispatcher_AddAbrtMsgListener(void *cdispatcher, int instId, const char *name, GCFListener fn, void *arg);
int CDispatcher_AddCallMsgListener(void *cdispatcher, int instId, const char *name, const char *in, const char *out,
                                   GCFListener fn, void *arg);
int CDispatcher_SendGCFStruct2Router(void *cdispatcher, struct GCFStruct *gcf);
int GCFStruct_CreateRespHeader(struct GCFStruct *call, struct GCFStruct **resp);
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *name, const char *value);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
int GCFStruct_GetNextFV4Name(void *fvs, const char *name, struct GCFFV **fv);
int GCFStruct_CountListElements(struct GCFFV *fv, int *count);
int StarRec_LL_getFirst(void *list, void *elem);
int StarRec_LL_getNext(void *list, void *elem);
int StarRec_LL_remove(void *list, void *elem);
int StarRec_LL_addFirst(void *list, void *elem);
