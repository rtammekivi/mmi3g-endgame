/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[16];
    void *db;
    void *idsList;
    char pad28[40];
    int nextTag;
};

struct OA_IDsItem {
    int *ids;
    int count;
    int pos;
    int tag;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int id;
    int id2;
    int maxCount;
    int tag;
    int respTag;
    int result;
    int *pIDs;
    int count;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DA_ItemList_Find(void *list, int id, struct OA_IDsItem **out) __asm__("FUN_080c0cbc");
int DA_ItemList_Add(void *list, int id, int *ids, int count, struct OA_IDsItem **out) __asm__("FUN_080c0d44");
int DA_ItemList_RemoveId(void *list, struct OA_IDsItem *item) __asm__("FUN_080c0c2c");
int ObjectAccessCore_Object_GetIDs(void *db, int id, int id2, int **ids, int *count) __asm__("FUN_08075b54");
int sOA_Object_GetIDs_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_080705fc");
void sOA_Object_GetIDs_GcfMsgMgrCB(void *pCtx, int cmd) __asm__("FUN_080707a0");

extern const char msg_addFailed[] __asm__("s_0827b0b8");
extern const char msg_nullItem[] __asm__("s_0827b104");
extern const char msg_respFailed[] __asm__("s_0827b144");
extern const char msg_abortRespFailed[] __asm__("s_0827b144");
extern const char msg_deleteFailed[] __asm__("s_0827b19c");
extern const char msg_aborted[] __asm__("s_0827b1e8");
extern const char msg_discarded[] __asm__("s_0827b23c");

void sOA_Object_GetIDs_GcfMsgMgrCB(void *pCtx, int cmd)
{
    struct OA_sysCall *pData = pCtx;
    struct OA_IDsItem *item = 0;
    int *ids = 0;
    int count = 0;
    int rest;

    if (pCtx == 0)
        return;
    if (pData->pOA != 0) {
        if (cmd == 1) {
            if (pData->tag != 0) {
                if (DA_ItemList_Find(pData->pOA->idsList, pData->tag, &item) == 1)
                    pData->result = 4;
                else if (item == 0) {
                    pData->result = 7;
                    CDispatcher_SendError2Router(pData->pOA->owner, msg_nullItem);
                } else {
                    rest = item->count - item->pos;
                    if (pData->maxCount >= rest) {
                        pData->pIDs = item->ids + item->pos;
                        pData->count = rest;
                        pData->result = 1;
                    } else {
                        pData->pIDs = item->ids + item->pos;
                        pData->count = pData->maxCount;
                        item->pos += pData->maxCount;
                        pData->respTag = pData->tag;
                        pData->result = 12;
                    }
                }
            } else {
                pData->result = ObjectAccessCore_Object_GetIDs(pData->pOA->db, pData->id, pData->id2, &ids, &count);
                if (pData->result == 1) {
                    if (count <= pData->maxCount) {
                        pData->count = count;
                        pData->pIDs = ids;
                    } else if (DA_ItemList_Add(pData->pOA->idsList, pData->pOA->nextTag, ids, count, &item) == 1) {
                        pData->result = 7;
                        CDispatcher_SendError2Router(pData->pOA->owner, msg_addFailed);
                    } else if (item == 0) {
                        pData->result = 7;
                        CDispatcher_SendError2Router(pData->pOA->owner, msg_nullItem);
                    } else {
                        pData->pIDs = ids;
                        ids = 0;
                        pData->count = pData->maxCount;
                        item->pos = pData->maxCount;
                        pData->respTag = pData->pOA->nextTag++;
                        pData->result = 12;
                    }
                }
            }
            if (sOA_Object_GetIDs_SysCallResp(pData) != 0) {
                pData->result = 7;
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
            }
            if (item != 0 && pData->result != 12)
                if (DA_ItemList_RemoveId(pData->pOA->idsList, item) == 1)
                    CDispatcher_SendError2Router(pData->pOA->owner, msg_deleteFailed);
        } else if (cmd == 2) {
            pData->pIDs = 0;
            pData->count = 0;
            pData->result = 11;
            if (sOA_Object_GetIDs_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_abortRespFailed);
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_discarded);
    }
    if (ids != 0)
        internStarRec_PAL_free(ids);
    if (pData->pRespGCFStruct != 0)
        GCFStruct_FreeGCFStruct(pData->pRespGCFStruct);
    internStarRec_PAL_free(pData);
}
