/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_AppendStringListFV(void *list, const char *value);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_AppendFV(void *msg, void *fv);
int GCFStruct_FreeFV(void *fv);
int SSDsr_SetCheckDSRStrListsInRespGCFStruct(struct SSDsr *dsr, void *response, const char *spmClass)
    __asm__("FUN_080ee3b8");

extern char s_0816d554[], s_0816d638[], s_0816d64c[], s_0816d708[], s_0816d7fc[], s_0816e050[], s_0816e114[];
extern char s_0816e128[], s_0816e1e4[], s_0816e2b8[], s_0816e394[], s_0816e8ac[], s_0816e904[], s_0816e960[];
extern char s_0816e9d8[], s_0816ea68[], s_0816ea74[], s_0816eae0[], s_0816eb78[], s_0816ebdc[], s_0816ec70[];
extern char s_0816ecd4[], s_0816ed6c[], s_0816ede4[], s_0816ee5c[], s_0816eee0[], s_0816ef68[];

int SSDsr_SetCheckDSRStrListsInRespGCFStruct(struct SSDsr *dsr, void *response, const char *spmClass)
{
    void *def = 0;
    void *defList = 0;
    void *need = 0;
    void *needList = 0;
    int ret = 0;

    if (dsr == 0) {
        ret = 3;
    } else if (dsr->router == 0) {
        ret = 3;
    } else if (response == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816d554, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
        CDispatcher_SendError2Router(dsr->router, s_0816e904);
        ret = 3;
    } else {
        if (GCFStruct_InitListFV(&def, s_0816d638) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816d64c, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
            CDispatcher_SendError2Router(dsr->router, s_0816e960);
            ret = 3;
        } else if (GCFStruct_InitListFV(&defList, 0) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816d708, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
            CDispatcher_SendError2Router(dsr->router, s_0816e9d8);
            ret = 3;
        } else {
            if (spmClass != 0) {
                if (GCFStruct_AppendStringListFV(defList, s_0816ea68) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_0816ea74, s_0816d7fc) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
                    CDispatcher_SendError2Router(dsr->router, s_0816eae0);
                    ret = 3;
                } else if (GCFStruct_AppendStringListFV(defList, spmClass) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_0816eb78, spmClass) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
                    CDispatcher_SendError2Router(dsr->router, s_0816ebdc);
                    ret = 3;
                }
            }
            if (GCFStruct_AppendListFV(def, defList) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816ec70, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
                CDispatcher_SendError2Router(dsr->router, s_0816ecd4);
                ret = 3;
            } else if (GCFStruct_AppendFV(response, def) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816e050, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
                CDispatcher_SendError2Router(dsr->router, s_0816ed6c);
                ret = 3;
            } else if (GCFStruct_InitListFV(&need, s_0816e114) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816e128, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
                CDispatcher_SendError2Router(dsr->router, s_0816ede4);
                ret = 3;
            } else if (GCFStruct_InitListFV(&needList, 0) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816e1e4, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
                CDispatcher_SendError2Router(dsr->router, s_0816ee5c);
                ret = 3;
            } else if (GCFStruct_AppendListFV(need, needList) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816e2b8, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
                CDispatcher_SendError2Router(dsr->router, s_0816eee0);
                ret = 3;
            } else if (GCFStruct_AppendFV(response, need) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816e394, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816e8ac);
                CDispatcher_SendError2Router(dsr->router, s_0816ef68);
                ret = 3;
            }
        }
        if (ret != 0) {
            if (defList != 0) {
                GCFStruct_FreeFV(defList);
                defList = 0;
            }
            if (def != 0) {
                GCFStruct_FreeFV(def);
                def = 0;
            }
            if (needList != 0) {
                GCFStruct_FreeFV(needList);
                needList = 0;
            }
            if (need != 0) {
                GCFStruct_FreeFV(need);
                need = 0;
            }
        }
    }
    return ret;
}
