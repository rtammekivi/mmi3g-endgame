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

struct RcssEmergencyNumber {
    char number[41];
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_EmergenyNumbers(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810e25c");

extern const char id_enNumberList[] __asm__("s_082f6b90");
extern const char msg_enInvalid[] __asm__("s_082fe150");
extern const char msg_enNumberGet[] __asm__("s_082fe184");
extern const char msg_enNumberCount[] __asm__("s_082fe1e0");
extern const char msg_enAlloc[] __asm__("s_082fe234");
extern const char msg_enResp[] __asm__("s_082fe270");

int RcssMsgReceive_EmergenyNumbers(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    struct RcssNode *numberL = 0;
    int n = 0;
    int ok = 1;
    struct RcssEmergencyNumber *list;
    struct RcssEmergencyNumber *p;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_enInvalid);
        ok = 0;
    } else if (GCFStruct_GetNextFV4Name(msg->root, id_enNumberList, &numberL) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_enNumberGet);
        ok = 0;
    } else if (GCFStruct_CountListElements(numberL, &n) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_enNumberCount);
        ok = 0;
    } else if (n != 0) {
        list = internStarRec_PAL_calloc(n, sizeof(*list));
        if (list == 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_enAlloc);
        } else {
            StarRec_PAL_memset(list, 0, n * sizeof(*list));
            numberL = numberL->value;
            if (numberL != 0) {
                p = list;
                do {
                    StarRec_PAL_strncpy(p->number, numberL->value, 40);
                    p++;
                    numberL = numberL->next;
                } while (numberL != 0);
            }
        }
        if (GRemote_onSendResp(s->grc, 119, list, n) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_enResp);
            ok = 0;
        }
        internStarRec_PAL_free(list);
    }
    if (ok != 0)
        return 3;
    return 0;
}
