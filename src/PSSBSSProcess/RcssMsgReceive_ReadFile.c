/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void AT_HexDecode(const char *s) __asm__("FUN_08114c74");
int RcssMsgReceive_ReadFile(struct RcssSrv *s, void *msg) __asm__("FUN_081081e8");

extern const char msg_rfInvalid[] __asm__("s_082f5f0c");
extern const char id_rfData[] __asm__("s_082f5f38");
extern const char msg_rfData[] __asm__("s_082f5f40");
extern const char id_result[] __asm__("s_082f5b0c");
extern const char msg_rfResult[] __asm__("s_082f5f80");
extern const char res_ok[] __asm__("s_082f582c");
extern const char msg_rfSwdl[] __asm__("s_082f5fc8");
extern const char msg_rfResp[] __asm__("s_082f6004");

int RcssMsgReceive_ReadFile(struct RcssSrv *s, void *msg)
{
    unsigned int len = 0;
    const char *result = 0;
    const char *data = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_rfInvalid);
        ok = 0;
    } else if (GCFStruct_GetString(msg, id_rfData, &data) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rfData);
        ok = 0;
    } else if (GCFStruct_GetIdentifier(msg, id_result, &result) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rfResult);
        ok = 0;
    } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rfSwdl);
        ok = 0;
    } else {
        len = StarRec_PAL_strlen(data) >> 1;
        AT_HexDecode(data);
        if (GRemote_onSendResp(s->grc, 0xbf, data, len) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_rfResp);
            ok = 0;
        }
    }
    __asm__ ("" : "+r" (ok));
    if (ok)
        return 1;
    return 0;
}
