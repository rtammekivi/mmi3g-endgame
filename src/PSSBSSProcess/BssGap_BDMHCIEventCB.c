/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    char pad20[0x5f4 - 0x20];
    void *hciCall;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_he_event[] __asm__("s_0836bd90");
extern const char s_he_ud[] __asm__("s_0836bdb8");
extern const char s_he_initerr[] __asm__("s_0836bddc");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int BssGap_RespSendHCICommand(const char *error, const char *result) __asm__("FUN_081b12ec") __attribute__((nothrow));
int BssGap_EvntHciFatalError(void) __asm__("FUN_081b391c");

void BssGap_BDMHCIEventCB(unsigned int *ev, struct BssGap *g) __asm__("FUN_081b4d6c");

void BssGap_BDMHCIEventCB(unsigned int *ev, struct BssGap *g)
{
    if (ev == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_he_event);
    else if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_he_ud);
    else switch (*ev) {
    case 1:
        if (g->hciCall != 0) {
            BssGap_RespSendHCICommand(s_GAP_ERROR_NONE, 0);
            g->state = 1;
        }
        break;
    case 2:
        CDispatcher_SendInfo2Router(g->owner, s_he_initerr);
        if (g->hciCall != 0)
            BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
        break;
    case 39:
        BssGap_EvntHciFatalError();
        break;
    }
}
