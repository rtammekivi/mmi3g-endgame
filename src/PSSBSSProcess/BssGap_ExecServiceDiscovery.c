/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    void *cfg;
    void **dispatcher;
    char *devListFile;
    int bdmRefs;
    void *bdm;
    void *sdap;
};

struct SdapMsg {
    int type;
    void *addr;
    int pad;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

extern const char s_sd_inval_addr[] __asm__("s_0835d1b0");
extern const char s_sd_inval_sdap[] __asm__("s_0835d1dc");
extern const char s_sd_start[] __asm__("s_0835d21c");
extern const char s_sd_write[] __asm__("s_0835d238");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");

int BssGap_ExecServiceDiscovery(void *addr) __asm__("FUN_081a9a38");

int BssGap_ExecServiceDiscovery(void *addr)
{
    int ret = 0;
    struct SdapMsg m;
    if (addr == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_sd_inval_addr);
    else if (bssgap.sdap == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_sd_inval_sdap);
    else {
        CDispatcher_SendInfo2Router(bssgap.owner, s_sd_start);
        m.type = 1;
        m.addr = addr;
        if (io_write(bssgap.sdap, &m, 0) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_sd_write);
        else
            ret = 1;
    }
    return ret;
}

