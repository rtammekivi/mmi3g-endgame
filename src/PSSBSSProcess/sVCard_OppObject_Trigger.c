/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x114 - 0x04];
    int msgQueue;
};

extern const char msg_malloc[] __asm__("s_082431dc");
extern const char msg_send[] __asm__("s_08243224");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int MsgQueue_TrySendMsg(int q, void *msg, int prio) __asm__("FUN_08048c78");

int sVCard_OppObject_Trigger(struct VCard *p) __asm__("FUN_0804d3bc");

int sVCard_OppObject_Trigger(struct VCard *p)
{
    int *msg;

    if (p != 0) {
        msg = internStarRec_PAL_malloc(4);
        if (msg == 0)
            CDispatcher_SendError2Router(p->owner, msg_malloc);
        else {
            *msg = 1;
            if (MsgQueue_TrySendMsg(p->msgQueue, msg, 0) != 0) {
                internStarRec_PAL_free(msg);
                CDispatcher_SendError2Router(p->owner, msg_send);
            }
        }
    }
    return 1;
}
