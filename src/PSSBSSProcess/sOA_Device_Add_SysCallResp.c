/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    int f40;
    int f44;
    int f48;
    int f52;
    int f56;
    int f60;
    int f64;
    int f68;
    int f72;
    int f76;
    int f80;
    int f84;
    int f88;
    int f92;
    int f96;
    int f100;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");
int sOA_Device_Add_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0806f4b8");

extern const char str_systemError[] __asm__("s_08277104");
extern const char msg_invalidOA[] __asm__("s_08278484");
extern const char msg_invalidResp[] __asm__("s_082784c4");
extern const char msg_resultStr[] __asm__("s_08278510");
extern const char str_ident[] __asm__("s_08277d48");
extern const char msg_appendIdent[] __asm__("s_08278560");
extern const char str_result[] __asm__("s_082770fc");
extern const char msg_appendResult[] __asm__("s_082785bc");
extern const char msg_send[] __asm__("s_08278610");

int sOA_Device_Add_SysCallResp(struct OA_sysCall *pData)
{
    int ret;
    const char *resultStr = str_systemError;

    if (pData == 0) {
        ret = 1;
    } else if (pData->pOA == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidOA);
    } else if (pData->pRespGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidResp);
    } else {
        if (OAResult_toStr(pData->f100, &resultStr) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_resultStr);
        }
        if (GCFStruct_AppendIntFV(pData->pRespGCFStruct, str_ident, pData->f8) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendIdent);
        }
        if (GCFStruct_AppendIdentFV(pData->pRespGCFStruct, str_result, resultStr) != 0)
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendResult);
        if (CDispatcher_SendGCFStruct2Router(pData->pOA->owner, pData->pRespGCFStruct) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_send);
        } else {
            pData->pRespGCFStruct = 0;
            ret = 0;
        }
    }
    return ret;
}
