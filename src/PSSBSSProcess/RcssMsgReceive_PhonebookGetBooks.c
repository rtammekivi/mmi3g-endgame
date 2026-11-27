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

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_PhonebookGetBooks(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810b6e4");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char id_pgList[] __asm__("s_082fa6a4");
extern const char msg_pgInvalid[] __asm__("s_082fa66c");
extern const char msg_pgGet[] __asm__("s_082fa6b4");
extern const char msg_pgCount[] __asm__("s_082fa704");
extern const char msg_pgAlloc[] __asm__("s_082fa758");
extern const char msg_pgResp[] __asm__("s_082fa7a4");

int RcssMsgReceive_PhonebookGetBooks(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    struct RcssNode *pb = 0;
    int count = 0;
    int ok = 1;
    int *list = 0;
    int *p;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_pgInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetNextFV4Name(msg->root, id_pgList, &pb) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pgGet);
            ok = 0;
        } else if (GCFStruct_CountListElements(pb, &count) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_pgCount);
            ok = 0;
        } else if ((list = internStarRec_PAL_calloc(count, sizeof(int))) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_pgAlloc);
            ok = 0;
        } else {
            p = list;
            for (pb = pb->value; pb != 0; pb = pb->next)
                *p++ = RcssEnum_ToValue(Rcss_pbTypeEnum, pb->value);
        }
        if (ok != 0) {
            if (GRemote_onSendResp(s->grc, 126, list, count) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_pgResp);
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
