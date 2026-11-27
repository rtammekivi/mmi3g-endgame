/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssNode {
    struct RcssNode *next;
    int pad[4];
    void *value;
};

struct RcssMsgIn {
    int type;
    char pad[0x14];
    struct RcssNode *root;
};

struct RcssCallBarring {
    int state;
    int type;
    int cls;
};

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_CallBarring(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810ae78");

extern const struct RcssEnum Rcss_cbStateEnum[] __asm__("d_08304128");
extern const struct RcssEnum Rcss_cbTypeEnum[] __asm__("d_08304148");
extern const char id_cbState[] __asm__("s_082f7648");
extern const char id_cbClass[] __asm__("s_082f9ac0");
extern const char id_cbType[] __asm__("s_082f9b20");
extern const char msg_cbInvalid[] __asm__("s_082f9a38");
extern const char msg_cbStateGet[] __asm__("s_082f9a68");
extern const char msg_cbClassGet[] __asm__("s_082f9acc");
extern const char msg_cbTypeGet[] __asm__("s_082f9b2c");
extern const char msg_cbTypeUnexpected[] __asm__("s_082f9b84");
extern const char msg_cbStateCount[] __asm__("s_082f9bc8");
extern const char msg_cbClassCount[] __asm__("s_082f9c18");
extern const char msg_cbClassSize[] __asm__("s_082f9c68");
extern const char msg_cbTypeCount[] __asm__("s_082f9cb4");
extern const char msg_cbTypeSize[] __asm__("s_082f9d04");
extern const char msg_cbStateResp[] __asm__("s_082f9d50");
extern const char msg_cbResponse[] __asm__("s_082f9da8");

int RcssMsgReceive_CallBarring(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    struct RcssCallBarring e;
    struct RcssNode *typeL = 0;
    struct RcssNode *stateL = 0;
    struct RcssNode *classL = 0;
    int nState = 0;
    int n = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_cbInvalid);
        ok = 0;
    }
    if (ok != 0) {
        if (GCFStruct_GetNextFV4Name(msg->root, id_cbState, &stateL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_cbStateGet);
            ok = 0;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_cbClass, &classL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_cbClassGet);
            ok = 0;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_cbType, &typeL) != 0) {
            if (msg->type == 4) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cbTypeGet);
                ok = 0;
            }
        } else if (msg->type != 4) {
            typeL = 0;
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_cbTypeUnexpected);
        }
    }
    if (ok != 0) {
        if (GCFStruct_CountListElements(stateL, &nState) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_cbStateCount);
            ok = 0;
        }
        if (GCFStruct_CountListElements(classL, &n) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_cbClassCount);
            ok = 0;
        } else if (nState != n) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_cbClassSize);
            ok = 0;
        }
        if (typeL != 0) {
            if (GCFStruct_CountListElements(typeL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cbTypeCount);
                ok = 0;
            } else if (nState != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cbTypeSize);
                ok = 0;
            }
        }
        if (ok == 0)
            return 0;
        stateL = stateL->value;
        classL = classL->value;
        if (typeL != 0)
            typeL = typeL->value;
        while (stateL != 0) {
            e.state = 0;
            e.cls = 0;
            e.type = 0;
            if (stateL != 0) {
                e.state = (unsigned char)RcssEnum_ToValue(Rcss_cbStateEnum, stateL->value);
                stateL = stateL->next;
            }
            if (classL != 0) {
                e.cls = (int)classL->value;
                classL = classL->next;
            }
            if (typeL != 0) {
                e.type = (unsigned char)RcssEnum_ToValue(Rcss_cbTypeEnum, typeL->value);
                typeL = typeL->next;
            }
            if (msg->type == 4) {
                if (GRemote_onSendResp(s->grc, 0x92, &e, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_cbStateResp);
                    ok = 0;
                }
            } else if (GRemote_onSendResp(s->grc, 0x93, &e, 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cbResponse);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
