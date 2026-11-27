/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssNode {
    struct RcssNode *next;
    int pad[4];
    void *value;
};

struct RcssMsgIn {
    char pad[0x18];
    struct RcssNode *root;
};

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_NetworkOperatorList(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_08109348");

extern const struct RcssEnum Rcss_operStateEnum[] __asm__("d_08304198");
extern const char id_olCount[] __asm__("s_082f75f4");
extern const char id_olState[] __asm__("s_082f7648");
extern const char id_olName[] __asm__("s_082f6c4c");
extern const char id_olShortName[] __asm__("s_082f7850");
extern const char id_olCode[] __asm__("s_082f796c");
extern const char msg_olInvalid[] __asm__("s_082f75bc");
extern const char msg_olCount[] __asm__("s_082f75fc");
extern const char msg_olStateGet[] __asm__("s_082f7654");
extern const char msg_olStateCount[] __asm__("s_082f76a8");
extern const char msg_olStateSize[] __asm__("s_082f7700");
extern const char msg_olNameGet[] __asm__("s_082f7754");
extern const char msg_olNameCount[] __asm__("s_082f77a8");
extern const char msg_olNameSize[] __asm__("s_082f7800");
extern const char msg_olShortGet[] __asm__("s_082f7860");
extern const char msg_olShortCount[] __asm__("s_082f78b8");
extern const char msg_olShortSize[] __asm__("s_082f7914");
extern const char msg_olCodeGet[] __asm__("s_082f7978");
extern const char msg_olCodeCount[] __asm__("s_082f79cc");
extern const char msg_olCodeSize[] __asm__("s_082f7a24");
extern const char msg_olResp[] __asm__("s_082f7a74");

int RcssMsgReceive_NetworkOperatorList(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    struct GRemoteCtrl_Oper list[25];
    int *count = 0;
    struct RcssNode *state = 0;
    int n;
    struct RcssNode *name = 0;
    struct RcssNode *shortName = 0;
    struct RcssNode *code = 0;
    int ok = 1;
    int i;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_olInvalid);
        ok = 0;
    } else {
        StarRec_PAL_memset(list, 0, sizeof(list));
        if (GCFStruct_GetInteger(msg, id_olCount, &count) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_olCount);
        } else if (*count != 0) {
            if (GCFStruct_GetNextFV4Name(msg->root, id_olState, &state) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_olStateGet);
                ok = 0;
            } else if (GCFStruct_CountListElements(state, &n) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_olStateCount);
                ok = 0;
            } else if (n != *count) {
                CDispatcher_SendError2Router(s->owner, msg_olStateSize);
                ok = 0;
            }
            if (GCFStruct_GetNextFV4Name(msg->root, id_olName, &name) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_olNameGet);
                ok = 0;
            } else if (GCFStruct_CountListElements(name, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_olNameCount);
                ok = 0;
            } else if (n != *count) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_olNameSize);
                ok = 0;
            }
            if (GCFStruct_GetNextFV4Name(msg->root, id_olShortName, &shortName) != 0) {
                if (s != 0)
                    CDispatcher_SendInfo2Router(s->owner, msg_olShortGet);
            } else if (GCFStruct_CountListElements(shortName, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_olShortCount);
                ok = 0;
            } else if (n != *count) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_olShortSize);
                ok = 0;
            }
            if (GCFStruct_GetNextFV4Name(msg->root, id_olCode, &code) != 0) {
                if (s != 0)
                    CDispatcher_SendInfo2Router(s->owner, msg_olCodeGet);
            } else if (GCFStruct_CountListElements(code, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_olCodeCount);
                ok = 0;
            } else if (n != *count) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_olCodeSize);
                ok = 0;
            }
            if (ok == 0)
                goto out;
            if (state != 0)
                state = state->value;
            if (name != 0)
                name = name->value;
            if (shortName != 0)
                shortName = shortName->value;
            if (code != 0)
                code = code->value;
            for (i = 0; i < *count; i++) {
                list[i].f0 = RcssEnum_ToValue(Rcss_operStateEnum, state->value);
                if (state != 0)
                    state = state->next;
                StarRec_PAL_strncpy(list[i].name, name->value, 26);
                if (name != 0)
                    name = name->next;
                StarRec_PAL_strncpy(list[i].shortName, shortName->value, 8);
                if (shortName != 0)
                    shortName = shortName->next;
                StarRec_PAL_strncpy(list[i].code, code->value, 7);
                if (code != 0)
                    code = code->next;
            }
        }
        if (ok == 0)
            goto out;
        if (GRemote_onSendResp(s->grc, 0x91, list, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_olResp);
            ok = 0;
        }
    }
out:
    if (ok != 0)
        return 3;
    return 0;
}
