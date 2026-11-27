/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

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

struct RcssCallWaiting {
    int state;
    int cls;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_CallWaiting(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810b514");

extern const char id_cwState[] __asm__("s_082f7648");
extern const char id_cwClass[] __asm__("s_082f9ac0");
extern const char msg_cwInvalid[] __asm__("s_082fa3f4");
extern const char msg_cwStateGet[] __asm__("s_082fa424");
extern const char msg_cwClassGet[] __asm__("s_082fa478");
extern const char msg_cwStateCount[] __asm__("s_082fa4cc");
extern const char msg_cwClassCount[] __asm__("s_082fa51c");
extern const char msg_cwClassSize[] __asm__("s_082fa56c");
extern const char msg_cwResponse[] __asm__("s_082fa5b8");
extern const char msg_cwState[] __asm__("s_082fa614");

int RcssMsgReceive_CallWaiting(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    struct RcssNode *stateL = 0;
    struct RcssNode *classL = 0;
    int nState = 0;
    int n = 0;
    struct RcssCallWaiting e;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_cwInvalid);
        ok = 0;
    }
    if (ok != 0) {
        if (GCFStruct_GetNextFV4Name(msg->root, id_cwState, &stateL) != 0) {
            if (msg->type == 2)
                return 3;
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_cwStateGet);
            ok = 0;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_cwClass, &classL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_cwClassGet);
            ok = 0;
        }
        if (ok == 0)
            return 0;
        if (GCFStruct_CountListElements(stateL, &nState) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_cwStateCount);
            ok = 0;
        }
        if (classL != 0) {
            if (GCFStruct_CountListElements(classL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cwClassCount);
                ok = 0;
            } else if (nState != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cwClassSize);
                ok = 0;
            }
        }
        if (ok == 0)
            return 0;
        stateL = stateL->value;
        classL = classL->value;
        while (stateL != 0) {
            StarRec_PAL_memset(&e, 0, sizeof(e));
            if (stateL != 0) {
                e.state = (int)stateL->value;
                stateL = stateL->next;
            }
            if (classL != 0) {
                e.cls = (int)classL->value;
                classL = classL->next;
            }
            if (msg->type == 2) {
                if (GRemote_onSendResp(s->grc, 0x89, &e, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_cwResponse);
                    ok = 0;
                }
            } else if (GRemote_onSendResp(s->grc, 0x88, &e, 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cwState);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
