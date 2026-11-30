/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08097af0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char key_error[] __asm__("s_082aa994");
extern const char key_used[] __asm__("s_082aaee0");
extern const char key_total[] __asm__("s_082aaf4c");
extern const char msg_invalid[] __asm__("s_082aadd0");
extern const char msg_getIdentifier[] __asm__("s_082aae24");
extern const char msg_resultId[] __asm__("s_082aae84");
extern const char msg_getUsed[] __asm__("s_082aaee8");
extern const char msg_getTotal[] __asm__("s_082aaf54");

struct SMSReadPropertyResp {
    void *owner;
    int *used;
    int *total;
    int result;
};

int sSMS_PhoneSMSReadProperty_respDataDecompFunc(void *pRespGCFStruct, struct SMSReadPropertyResp *pResp)
    __asm__("FUN_080955d0");

int sSMS_PhoneSMSReadProperty_respDataDecompFunc(void *pRespGCFStruct, struct SMSReadPropertyResp *pResp)
{
    int ret = 0;
    const char *error = 0;
    int *used = 0;
    int *total = 0;

    if (pResp == 0 || pResp->owner == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->owner, msg_invalid);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_error, &error) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_getIdentifier);
    } else if (PhoneResult_fromStr(error, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_resultId);
    } else if (pResp->result == 1) {
        if (GCFStruct_GetInteger(pRespGCFStruct, key_used, &used) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pResp->owner, msg_getUsed);
        } else if (GCFStruct_GetInteger(pRespGCFStruct, key_total, &total) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pResp->owner, msg_getTotal);
        } else {
            *pResp->used = *used;
            *pResp->total = *total;
        }
    }
    if (ret != 0)
        pResp->result = 5;
    return ret;
}
