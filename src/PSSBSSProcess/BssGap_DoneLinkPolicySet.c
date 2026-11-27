/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};


struct BssGap {
    void *owner;
    void *cfg;
    void **dispatcher;
    char *devListFile;
    int bdmRefs;
    void *bdm;
    void *sdap;
    int state;
    int f20;
    char pad24[0x40 - 0x24];
    int resetOngoing;
    char pad44[0x1ac - 0x44];
    struct BssMsg accMsg;
    void *accCall;
    void *accTimer;
    int accMode;
    struct BssMsg secMsg;
    void *secCall;
    void *secTimer;
    int secA;
    int secB;
    void *roleCall;
    void *linkCall;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

extern const char s_dl_fail[] __asm__("s_08361368");

struct BdmLinkMsg {
    int type;
    int inMss;
    int inHold;
    int inSniff;
    int inPark;
    int outMss;
    int outHold;
    int outSniff;
    int outPark;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespLinkPolicySet(const char *error) __asm__("FUN_081aa8fc");

int BssGap_DoneLinkPolicySet(void **call, const char *error) __asm__("FUN_081acae0");

int BssGap_DoneLinkPolicySet(void **call, const char *error)
{
    int ok = 0;

    if (BssGap_RespLinkPolicySet(error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_fail);
    else
        ok = 1;
    return ok;
}
