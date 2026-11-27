/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
};

struct OppWrite_resp {
    struct DataAccess *da;
    int error;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int DataAccess_BssWriteErrorID(const char *ident, int *error) __asm__("FUN_08062900");
int sDA_BssOppWrite_respDataDecompFunc(void *pRespGCFStruct, struct OppWrite_resp *resp) __asm__("FUN_080bbfe4");

extern const char msg_badResp[] __asm__("s_082dc49c");
extern const char id_error[] __asm__("s_082dc4e8");
extern const char msg_identFailed[] __asm__("s_082dc4f0");
extern const char msg_errorIdFailed[] __asm__("s_082dc544");

int sDA_BssOppWrite_respDataDecompFunc(void *pRespGCFStruct, struct OppWrite_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    struct DataAccess *da = 0;

    if (resp == 0 || resp->da == 0)
        ret = 2;
    else
        da = resp->da;
    if (da->owner == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(da->owner, msg_badResp);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, id_error, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_identFailed);
    } else if (DataAccess_BssWriteErrorID(ident, &resp->error) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_errorIdFailed);
    }
    return ret;
}
