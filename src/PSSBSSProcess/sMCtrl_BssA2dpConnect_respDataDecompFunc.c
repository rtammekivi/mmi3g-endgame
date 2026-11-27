/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct A2dpConnect_resp {
    void *owner;
    int handle;
    char remoteFeatures[0x40];
    char contentProtection[0x40];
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
int sMCtrl_BssA2dpConnect_respDataDecompFunc(void *gcf, struct A2dpConnect_resp *resp) __asm__("FUN_0822b61c");

extern const char msg_badGcf[] __asm__("s_08392d20");
extern const char id_result[] __asm__("s_08392d70");
extern const char msg_resultFailed[] __asm__("s_08392d78");
extern const char msg_resultIdFailed[] __asm__("s_08392ddc");
extern const char id_reason[] __asm__("s_08392e3c");
extern const char msg_reasonFailed[] __asm__("s_08392e44");
extern const char msg_reasonIdFailed[] __asm__("s_08392ea4");
extern const char id_handle[] __asm__("s_08392f04");
extern const char msg_handleFailed[] __asm__("s_08392f0c");
extern const char id_remoteFeatures[] __asm__("s_08392f6c");
extern const char msg_remoteFeaturesFailed[] __asm__("s_08392f7c");
extern const char msg_remoteFeaturesLong[] __asm__("s_08392fe4");
extern const char id_contentProtection[] __asm__("s_08393038");
extern const char msg_contentProtectionFailed[] __asm__("s_0839304c");
extern const char msg_contentProtectionLong[] __asm__("s_083930b8");
extern const char id_output[] __asm__("s_08393118");
extern const char msg_outputFailed[] __asm__("s_08393120");
extern const char msg_outputIdFailed[] __asm__("s_08393184");

int sMCtrl_BssA2dpConnect_respDataDecompFunc(void *gcf, struct A2dpConnect_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    const char *reason;
    int *handle = 0;
    const char *features = 0;
    const char *cp = 0;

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
        } else if (GCFStruct_GetString(gcf, id_remoteFeatures, &features) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_remoteFeaturesFailed);
        } else if (StarRec_PAL_strlen(features) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_remoteFeaturesLong);
        } else if (GCFStruct_GetString(gcf, id_contentProtection, &cp) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_contentProtectionFailed);
        } else if (StarRec_PAL_strlen(cp) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_contentProtectionLong);
        } else if (GCFStruct_GetIdentifier(gcf, id_output, &ident) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_outputFailed);
        } else if (MCtrl_GetOutputTypeID(ident, &resp->output) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_outputIdFailed);
        } else {
            resp->handle = *handle;
            StarRec_PAL_memcpy(resp->remoteFeatures, features, 0x40);
            StarRec_PAL_memcpy(resp->contentProtection, cp, 0x40);
        }
    }
    return ret;
}
