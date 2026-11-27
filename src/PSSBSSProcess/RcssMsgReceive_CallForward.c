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

struct RcssCallForward {
    int state;
    int reason;
    int cls;
    char number[164];
    int type;
    int time;
};

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_CallForward(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810b0f0");

extern const struct RcssEnum Rcss_cfReasonEnum[] __asm__("d_083040f0");
extern const char id_cfState[] __asm__("s_082f7648");
extern const char id_cfClass[] __asm__("s_082f9ac0");
extern const char id_cfNumber[] __asm__("s_082f6b90");
extern const char id_cfType[] __asm__("s_082f9b20");
extern const char id_cfTime[] __asm__("s_082f9fd8");
extern const char msg_cfInvalid[] __asm__("s_082f9e04");
extern const char msg_cfReasonGet[] __asm__("s_082f9e34");
extern const char msg_cfEmpty[] __asm__("s_082f9e90");
extern const char msg_cfClassGet[] __asm__("s_082f9ed0");
extern const char msg_cfNumberGet[] __asm__("s_082f9f24");
extern const char msg_cfTypeGet[] __asm__("s_082f9f80");
extern const char msg_cfTimeGet[] __asm__("s_082f9fe4");
extern const char msg_cfStateCount[] __asm__("s_082fa03c");
extern const char msg_cfReasonCount[] __asm__("s_082fa08c");
extern const char msg_cfReasonSize[] __asm__("s_082fa0dc");
extern const char msg_cfClassCount[] __asm__("s_082fa128");
extern const char msg_cfClassSize[] __asm__("s_082fa178");
extern const char msg_cfNumberCount[] __asm__("s_082fa1c4");
extern const char msg_cfNumberSize[] __asm__("s_082fa214");
extern const char msg_cfTypeCount[] __asm__("s_082fa260");
extern const char msg_cfTypeSize[] __asm__("s_082fa2b0");
extern const char msg_cfTimeCount[] __asm__("s_082fa2fc");
extern const char msg_cfTimeSize[] __asm__("s_082fa34c");
extern const char msg_cfResp[] __asm__("s_082fa398");

int RcssMsgReceive_CallForward(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    struct RcssCallForward e;
    struct RcssNode *stateL = 0;
    struct RcssNode *reasonL = 0;
    struct RcssNode *classL = 0;
    struct RcssNode *numberL = 0;
    struct RcssNode *typeL = 0;
    struct RcssNode *timeL = 0;
    int nState = 0;
    int n = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_cfInvalid);
        ok = 0;
    }
    if (ok != 0) {
        if (GCFStruct_GetNextFV4Name(msg->root, id_cfState, &stateL) != 0) {
            if (msg->type == 4) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfReasonGet);
                ok = 0;
            } else {
                if (s != 0)
                    CDispatcher_SendInfo2Router(s->owner, msg_cfEmpty);
                return 3;
            }
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_cfClass, &classL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_cfClassGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_cfNumber, &numberL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_cfNumberGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_cfType, &typeL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_cfTypeGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_cfTime, &timeL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_cfTimeGet);
        }
    }
    if (ok != 0) {
        if (GCFStruct_CountListElements(stateL, &nState) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_cfStateCount);
            ok = 0;
        }
        if (reasonL != 0) {
            if (GCFStruct_CountListElements(reasonL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfReasonCount);
                ok = 0;
            } else if (nState != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfReasonSize);
                ok = 0;
            }
        }
        if (classL != 0) {
            if (GCFStruct_CountListElements(classL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfClassCount);
                ok = 0;
            } else if (nState != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfClassSize);
                ok = 0;
            }
        }
        if (numberL != 0) {
            if (GCFStruct_CountListElements(numberL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfNumberCount);
                ok = 0;
            } else if (nState != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfNumberSize);
                ok = 0;
            }
        }
        if (typeL != 0) {
            if (GCFStruct_CountListElements(typeL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfTypeCount);
                ok = 0;
            } else if (nState != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfTypeSize);
                ok = 0;
            }
        }
        if (timeL != 0) {
            if (GCFStruct_CountListElements(timeL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfTimeCount);
                ok = 0;
            } else if (nState != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfTimeSize);
                ok = 0;
            }
        }
        if (ok == 0)
            return 0;
        stateL = stateL->value;
        if (reasonL != 0)
            reasonL = reasonL->value;
        if (classL != 0)
            classL = classL->value;
        if (numberL != 0)
            numberL = numberL->value;
        if (typeL != 0)
            typeL = typeL->value;
        if (timeL != 0)
            timeL = timeL->value;
        while (stateL != 0) {
            StarRec_PAL_memset(&e, 0, sizeof(e));
            if (stateL != 0) {
                e.state = (int)stateL->value;
                stateL = stateL->next;
            }
            if (reasonL != 0) {
                e.reason = RcssEnum_ToValue(Rcss_cfReasonEnum, reasonL->value);
                reasonL = reasonL->next;
            }
            if (classL != 0) {
                e.cls = (int)classL->value;
                classL = classL->next;
            }
            if (numberL != 0) {
                StarRec_PAL_strcpy(e.number, numberL->value);
                numberL = numberL->next;
            }
            if (typeL != 0) {
                e.type = (int)typeL->value;
                typeL = typeL->next;
            }
            if (timeL != 0) {
                e.time = (int)timeL->value;
                timeL = timeL->next;
            }
            if (GRemote_onSendResp(s->grc, 0x95, &e, 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
