/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct A2dpAccept_resp {
    void *owner;
    int handle;
    int type;
    char feature[0x40];
    int output;
    int result;
    int reason;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08048c40");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int MCtrl_GetBssA2dpResultID(const char *s, int *out) __asm__("FUN_081fb850");
int MCtrl_GetBssA2dpReasonID(const char *s, int *out) __asm__("FUN_081fb86c");
int MCtrl_GetOutputTypeID(const char *s, int *out) __asm__("FUN_081fba58");
int sMCtrl_BssA2dpAccept_respDataDecompFunc(void *gcf, struct A2dpAccept_resp *resp) __asm__("FUN_0822bcd8");

extern const char msg_badGcf[] __asm__("s_08393a0c");
extern const char id_result[] __asm__("s_08392d70");
extern const char msg_resultFailed[] __asm__("s_08393a5c");
extern const char msg_resultIdFailed[] __asm__("s_08393ac0");
extern const char id_reason[] __asm__("s_08392e3c");
extern const char msg_reasonFailed[] __asm__("s_08393b1c");
extern const char msg_reasonIdFailed[] __asm__("s_08393b7c");
extern const char id_handle[] __asm__("s_08392f04");
extern const char msg_handleFailed[] __asm__("s_08393bd8");
extern const char id_type[] __asm__("s_08393c38");
extern const char msg_typeFailed[] __asm__("s_08393c40");
extern const char id_feature[] __asm__("s_08393420");
extern const char msg_featureFailed[] __asm__("s_08393c9c");
extern const char msg_featureLong[] __asm__("s_08393cfc");
extern const char id_output[] __asm__("s_08393118");
extern const char msg_outputFailed[] __asm__("s_08393d50");
extern const char msg_outputIdFailed[] __asm__("s_08393db4");

int sMCtrl_BssA2dpAccept_respDataDecompFunc(void *gcf, struct A2dpAccept_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    const char *reason;
    int *handle = 0;
    int *type = 0;
    const char *feature = 0;

    reason = 0;

    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_badGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultFailed);
    } else if (MCtrl_GetBssA2dpResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    } else if (GCFStruct_GetString(gcf, id_reason, &reason) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_reasonFailed);
    } else if (MCtrl_GetBssA2dpReasonID(reason, &resp->reason) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_reasonIdFailed);
    } else if (resp->result == 0) {
        if (GCFStruct_GetInteger(gcf, id_handle, &handle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_handleFailed);
        } else if (GCFStruct_GetInteger(gcf, id_type, &type) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_typeFailed);
        } else if (GCFStruct_GetString(gcf, id_feature, &feature) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_featureFailed);
        } else if (StarRec_PAL_strlen(feature) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_featureLong);
        } else if (GCFStruct_GetIdentifier(gcf, id_output, &ident) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_outputFailed);
        } else if (MCtrl_GetOutputTypeID(ident, &resp->output) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_outputIdFailed);
        } else {
            resp->handle = *handle;
            resp->type = *type;
            StarRec_PAL_memcpy(resp->feature, feature, 0x40);
        }
    }
    return ret;
}
