/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int RcssMsgReceive_GetStates(struct RcssSrv *s, void *msg) __asm__("FUN_08107f58");
int RcssMsgReceive_MainUnitVersion(struct RcssSrv *s, void *msg) __asm__("FUN_08108024");
int RcssMsgReceive_DevicePowerOff(struct RcssSrv *s, void *msg) __asm__("FUN_0810810c");
int RcssMsgReceive_GetFile(struct RcssSrv *s, void *msg) __asm__("FUN_08108160");

extern const struct RcssEnum Rcss_resultEnum[] __asm__("d_08304478");
extern const char id_result[] __asm__("s_082f5b0c");
extern const char id_resultParameterError[] __asm__("s_082f5884");
extern const char id_version[] __asm__("s_082f5c84");
extern const char msg_getStatesInvalid[] __asm__("s_082f5b58");
extern const char msg_getStatesResult[] __asm__("s_082f5b84");
extern const char msg_getStatesReset[] __asm__("s_082f5bc8");
extern const char msg_getStatesError[] __asm__("s_082f5c14");
extern const char msg_versionInvalid[] __asm__("s_082f5c50");
extern const char msg_versionGet[] __asm__("s_082f5c8c");
extern const char msg_versionCalloc[] __asm__("s_082f5cd4");
extern const char msg_versionStrcpy[] __asm__("s_082f5d20");
extern const char msg_versionResp[] __asm__("s_082f5d6c");
extern const char msg_powerOffInvalid[] __asm__("s_082f5dc0");
extern const char msg_powerOffResp[] __asm__("s_082f5df0");
extern const char id_size[] __asm__("s_082f5e74");
extern const char msg_getFileInvalid[] __asm__("s_082f5e48");
extern const char msg_getFileSize[] __asm__("s_082f5e7c");
extern const char msg_getFileResp[] __asm__("s_082f5ebc");

int RcssMsgReceive_GetStates(struct RcssSrv *s, void *msg)
{
    const char *result = 0;
    int ret = 1;

    if (s != 0) {
    if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_getStatesInvalid);
        ret = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_result, &result) != 0) {
            ret = 0;
            CDispatcher_SendError2Router(s->owner, msg_getStatesResult);
            result = id_resultParameterError;
        }
        if (GRemote_onSendResp(s->grc, 0x8d, 0, 0) == 0) {
            CDispatcher_SendInfo2Router(s->owner, msg_getStatesReset);
            if (RcssEnum_ToValue(Rcss_resultEnum, result) != 0xffff)
                CDispatcher_SendInfo2Router(s->owner, msg_getStatesError);
            return 1;
        }
        if (ret != 0)
            return 3;
        return 0;
    }
    } else
        ret = 0;
    return ret;
}

int RcssMsgReceive_MainUnitVersion(struct RcssSrv *s, void *msg)
{
    const char *version = 0;
    int ret;

    if (s != 0) {
        if (msg == 0)
            CDispatcher_SendError2Router(s->owner, msg_versionInvalid);
        else if ((ret = GCFStruct_GetString(msg, id_version, &version)) != 0)
            CDispatcher_SendError2Router(s->owner, msg_versionGet);
        else {
            if (s->version != 0) {
                internStarRec_PAL_free(s->version);
                s->version = 0;
            }
            if (*version != 0) {
                s->version = internStarRec_PAL_calloc(StarRec_PAL_strlen(version) + 1, 1);
                if (s->version == 0)
                    CDispatcher_SendError2Router(s->owner, msg_versionCalloc);
                else if (StarRec_PAL_strcpy(s->version, version) == 0)
                    CDispatcher_SendError2Router(s->owner, msg_versionStrcpy);
            }
            if (GRemote_onSendResp(s->grc, 0x8e, version, 0) == 0 && s != 0)
                CDispatcher_SendError2Router(s->owner, msg_versionResp);
        }
    }
    return 1;
}

int RcssMsgReceive_DevicePowerOff(struct RcssSrv *s, void *msg)
{
    if (s != 0) {
        if (msg == 0)
            CDispatcher_SendError2Router(s->owner, msg_powerOffInvalid);
        else if (GRemote_onSendResp(s->grc, 0x8f, 0, 0) == 0)
            CDispatcher_SendError2Router(s->owner, msg_powerOffResp);
    }
    return 1;
}

int RcssMsgReceive_GetFile(struct RcssSrv *s, void *msg)
{
    int *size = 0;
    int ret = 1;

    if (s == 0)
        ret = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_getFileInvalid);
        ret = 0;
    } else if (GCFStruct_GetInteger(msg, id_size, &size) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_getFileSize);
        ret = 0;
    } else if (GRemote_onSendResp(s->grc, 0xbe, size, 0) == 0) {
        CDispatcher_SendError2Router(s->owner, msg_getFileResp);
        ret = 0;
    }
    return ret;
}
