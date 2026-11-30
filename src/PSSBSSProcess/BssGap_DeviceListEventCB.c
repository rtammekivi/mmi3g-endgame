/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapEvent {
    int type;
};

struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_handle[] __asm__("s_0836aa94");
extern const char s_userdata[] __asm__("s_0836aac0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void BssGap_EvntDeviceListChanged(struct BssGapEvent *ev, void *ud) __asm__("FUN_081b2160") __attribute__((nothrow));

void BssGap_DeviceListEventCB(struct BssGapEvent *ev, void *ud) __asm__("FUN_081b3c60");

void BssGap_DeviceListEventCB(struct BssGapEvent *ev, void *ud)
{
    if (ev == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_handle);
    else if (ud != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_userdata);
    else if (ev->type == 1)
        BssGap_EvntDeviceListChanged(ev, ud);
}
