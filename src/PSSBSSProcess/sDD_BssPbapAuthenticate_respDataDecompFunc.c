/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DDResp {
    void *owner;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int DD_GetBssPbapResultID(const char *s, int *out) __asm__("FUN_08089d84");

extern const char key_result[] __asm__("s_08291108");
extern const char msg_ident_failed[] __asm__("s_08297d2c");
extern const char msg_result_failed[] __asm__("s_08297d90");

int sDD_BssPbapAuthenticate_respDataDecompFunc(void *pRespGCFStruct, void *pData) __asm__("FUN_08089620");

int sDD_BssPbapAuthenticate_respDataDecompFunc(void *pRespGCFStruct, void *pData)
{
    struct DDResp *pResp = pData;
    int ret = 0;
    const char *result = 0;

    if (pRespGCFStruct == 0)
        ret = 2;
    else if (pResp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_ident_failed);
    } else if (DD_GetBssPbapResultID(result, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_result_failed);
    }
    return ret;
}
