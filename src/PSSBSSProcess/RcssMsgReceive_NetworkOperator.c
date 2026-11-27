/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int RcssMsgReceive_NetworkOperator(struct RcssSrv *s, void *msg) __asm__("FUN_081091e0");

extern const struct RcssEnum Rcss_selectModeEnum[] __asm__("d_083042c8");
extern const char id_opCode[] __asm__("s_082f73d8");
extern const char id_opName[] __asm__("s_082f7434");
extern const char id_opShortName[] __asm__("s_082f7490");
extern const char id_opMode[] __asm__("s_082f74f8");
extern const char msg_opInvalid[] __asm__("s_082f73a4");
extern const char msg_opCode[] __asm__("s_082f73e0");
extern const char msg_opName[] __asm__("s_082f743c");
extern const char msg_opShortName[] __asm__("s_082f749c");
extern const char msg_opMode[] __asm__("s_082f7500");
extern const char msg_opResp[] __asm__("s_082f7558");

int RcssMsgReceive_NetworkOperator(struct RcssSrv *s, void *msg)
{
    const char *code = 0;
    const char *name = 0;
    const char *shortName = 0;
    const char *mode = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_opInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetString(msg, id_opCode, &code) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_opCode);
            ok = 0;
        } else if (GCFStruct_GetString(msg, id_opName, &name) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_opName);
            ok = 0;
        } else if (GCFStruct_GetString(msg, id_opShortName, &shortName) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_opShortName);
            ok = 0;
        } else if (GCFStruct_GetIdentifier(msg, id_opMode, &mode) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_opMode);
            ok = 0;
        }
        if (ok == 0)
            goto out;
        StarRec_PAL_memset(&s->grc->data.oper, 0, sizeof(s->grc->data.oper));
        StarRec_PAL_strncpy(s->grc->data.oper.code, code, 7);
        StarRec_PAL_strncpy(s->grc->data.oper.name, name, 26);
        StarRec_PAL_strncpy(s->grc->data.oper.shortName, shortName, 8);
        s->grc->data.selectMode = RcssEnum_ToValue(Rcss_selectModeEnum, mode);
        if (GRemote_onSendResp(s->grc, 108, 0, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_opResp);
            ok = 0;
        }
    }
out:
    if (ok != 0)
        return 3;
    return 0;
}
