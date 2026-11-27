/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct btvnd_bss {
    int ver;
    void *hook;
    void *kick;
    void *rxQueue;
    void *txDone;
    void *timerStop;
    void *timerStart;
    void *f1c;
    void *dlAppend;
    void *dlPop;
    void *stopHw;
    void *resumeHw;
    void *memcpy;
    void *memset;
    void *cfgGetString;
};

extern struct btvnd_bss btvnd_bss __asm__("d_083d5e40");

int hci_monitorPacket(void *p) __asm__("FUN_081e26bc");
int hci_monitorEnable(void) __asm__("FUN_081e2528");
int hci_monitorNop(void) __asm__("FUN_081e2544");
void bt_coreTxDone(void *p, int err) __asm__("FUN_081eabb8");
int btvnd_hook(void) __asm__("FUN_08213a1c");
void bt_coreKick(void) __asm__("FUN_081eab98");
void bt_coreRxQueue(void) __asm__("FUN_081eac08");
void bt_timerStop(void) __asm__("FUN_081e9984");
void bt_timerStart(void) __asm__("FUN_081e99e8");
void bt_os_stopHw(void) __asm__("FUN_081d5c10");
void bt_os_resumeHw(void) __asm__("FUN_081d5c24");
void bt_memset(void) __asm__("FUN_081d5c7c");
void bt_memcpy(void) __asm__("FUN_081d5c38");
void dl_append(void) __asm__("FUN_081ea116");
void dl_pop(void) __asm__("FUN_081ea14a");
void btvnd_f1c(void) __asm__("FUN_082277bc");
void btvnd_cfgGetString(void) __asm__("FUN_08213974");

int StarRec_PAL_BT_GetStartupCommandList(unsigned char **l);
int StarRec_PAL_BT_GetShutdownCommandList(unsigned char **l);
void StarRec_PAL_BT_RegisterBssFunctions(struct btvnd_bss *b);
void StarRec_PAL_BT_DeregisterBssFunctions(void);
int StarRec_PAL_BT_TransportInit(void *p);
int StarRec_PAL_BT_TransportDeinit(void);

void btvnd_txDone(void *p, int err) __asm__("FUN_08213a44");
struct btvnd_bss *btvnd_bssInit(void) __asm__("FUN_08213a70") __attribute__((noinline));
unsigned char btvnd_startupCmds(unsigned char **l) __asm__("FUN_08213af8");
unsigned char btvnd_shutdownCmds(unsigned char **l) __asm__("FUN_08213b1c");
int btvnd_transportInit(void *p) __asm__("FUN_08213b40");
int btvnd_transportDeinit(void) __asm__("FUN_08213b78");

void btvnd_txDone(void *p, int err)
{
    hci_monitorPacket(p);
    bt_coreTxDone(p, err);
}

struct btvnd_bss *btvnd_bssInit(void)
{
    btvnd_bss.ver = 1;
    btvnd_bss.hook = btvnd_hook;
    btvnd_bss.kick = bt_coreKick;
    btvnd_bss.rxQueue = bt_coreRxQueue;
    btvnd_bss.txDone = btvnd_txDone;
    btvnd_bss.timerStop = bt_timerStop;
    btvnd_bss.timerStart = bt_timerStart;
    btvnd_bss.stopHw = bt_os_stopHw;
    btvnd_bss.resumeHw = bt_os_resumeHw;
    btvnd_bss.memset = bt_memset;
    btvnd_bss.memcpy = bt_memcpy;
    btvnd_bss.dlAppend = dl_append;
    btvnd_bss.dlPop = dl_pop;
    btvnd_bss.f1c = btvnd_f1c;
    btvnd_bss.cfgGetString = btvnd_cfgGetString;
    return &btvnd_bss;
}

unsigned char btvnd_startupCmds(unsigned char **l)
{
    StarRec_PAL_BT_GetStartupCommandList(l);
    return (*l)[4];
}

unsigned char btvnd_shutdownCmds(unsigned char **l)
{
    StarRec_PAL_BT_GetShutdownCommandList(l);
    return (*l)[4];
}

int btvnd_transportInit(void *p)
{
    hci_monitorEnable();
    StarRec_PAL_BT_RegisterBssFunctions(btvnd_bssInit());
    return StarRec_PAL_BT_TransportInit(p);
}

int btvnd_transportDeinit(void)
{
    int ret = StarRec_PAL_BT_TransportDeinit();

    StarRec_PAL_BT_DeregisterBssFunctions();
    hci_monitorNop();
    return ret;
}
