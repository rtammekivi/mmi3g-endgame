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

struct RcssAbNumName {
    char number[41];
    char name[41];
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_AbResolveNumber(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810dca8");

extern const char id_abrnNumberList[] __asm__("s_082f6b90");
extern const char id_abrnNameList[] __asm__("s_082f6c4c");
extern const char msg_abrnInvalid[] __asm__("s_082fd974");
extern const char msg_abrnNumberGet[] __asm__("s_082fd9a8");
extern const char msg_abrnNameGet[] __asm__("s_082fd9f8");
extern const char msg_abrnNumberCount[] __asm__("s_082fda48");
extern const char msg_abrnNameCount[] __asm__("s_082fda9c");
extern const char msg_abrnSize[] __asm__("s_082fdaf0");
extern const char msg_abrnAlloc[] __asm__("s_082fdb3c");
extern const char msg_abrnResp[] __asm__("s_082fdb80");

int RcssMsgReceive_AbResolveNumber(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    struct RcssAbNumName *list = 0;
    struct RcssNode *numberL = 0;
    struct RcssNode *nameL = 0;
    int nNumber = 0;
    int nName = 0;
    int ok = 1;
    struct RcssAbNumName *p;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_abrnInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetNextFV4Name(msg->root, id_abrnNumberList, &numberL) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_abrnNumberGet);
            ok = 0;
        } else if (GCFStruct_GetNextFV4Name(msg->root, id_abrnNameList, &nameL) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_abrnNameGet);
            ok = 0;
        } else if (GCFStruct_CountListElements(numberL, &nNumber) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_abrnNumberCount);
            ok = 0;
        } else if (GCFStruct_CountListElements(nameL, &nName) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_abrnNameCount);
            ok = 0;
        } else if (nNumber != nName) {
            CDispatcher_SendError2Router(s->owner, msg_abrnSize);
            ok = 0;
        } else if (nNumber != 0) {
            list = internStarRec_PAL_calloc(nNumber, sizeof(*list));
            if (list == 0) {
                CDispatcher_SendError2Router(s->owner, msg_abrnAlloc);
                ok = 0;
            } else {
                numberL = numberL->value;
                nameL = nameL->value;
                if (numberL != 0) {
                    p = list;
                    do {
                        StarRec_PAL_strncpy(p->number, numberL->value, 40);
                        numberL = numberL->next;
                        StarRec_PAL_strncpy(p->name, nameL->value, 40);
                        nameL = nameL->next;
                        p++;
                    } while (numberL != 0);
                }
            }
        }
        if (ok != 0) {
            if (GRemote_onSendResp(s->grc, 187, list, nNumber) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_abrnResp);
                ok = 0;
            }
        }
    }
    if (list != 0)
        internStarRec_PAL_free(list);
    if (ok != 0)
        return 3;
    return 0;
}
