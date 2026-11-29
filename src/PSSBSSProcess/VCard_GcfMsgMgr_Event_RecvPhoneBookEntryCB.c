/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0xdc - 0x04];
    char service[1];
};

struct VCardEntryEvt {
    struct VCard *vc;
    char entry[0x2cc - 4];
    int state;
};

extern const char msg_aborted[] __asm__("s_08243104");
extern const char msg_discarded[] __asm__("s_08243170");

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int VCard_NewPhonebookEntry_Event(struct VCard *vc, void *entry) __asm__("FUN_0804f188");
int VCard_ServiceDisconnect_Event(struct VCard *vc, void *service) __asm__("FUN_0804f0cc");

void VCard_GcfMsgMgr_Event_RecvPhoneBookEntryCB(void *pCtx, int cmd) __asm__("FUN_0804d33c");

void VCard_GcfMsgMgr_Event_RecvPhoneBookEntryCB(void *pCtx, int cmd)
{
    struct VCardEntryEvt *d = pCtx;

    if (pCtx == 0)
        return;
    if (d->vc != 0) {
        if (cmd == 1) {
            VCard_NewPhonebookEntry_Event(d->vc, d->entry);
            if (d->state == 2)
                VCard_ServiceDisconnect_Event(d->vc, d->vc->service);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(d->vc->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(d->vc->owner, msg_discarded);
    }
    StarRec_PAL_MemFree(d);
}
