/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

struct btmgr_sniff {
    unsigned short maxIntv;
    unsigned short minIntv;
    unsigned short attempt;
    unsigned short timeout;
    int start;
    unsigned char policy;
};

extern struct btmgr_sniff btmgr_sniff __asm__("d_083c0cdc");
extern const char str_Bluetooth[] __asm__("s_0838fa0c");
extern const char str_Services[] __asm__("s_0838fa18");
extern const char d_0838fa21[] __asm__("d_0838fa21");
extern const char str_LinkSupervisionTimeout[] __asm__("s_0838fa28");
extern const char str_default[] __asm__("s_0838fa40");
extern const char str_short[] __asm__("s_0838fa48");
extern const char str_long[] __asm__("s_0838fa50");
extern const char d_0838fa55[] __asm__("d_0838fa55");
extern const char str_SNIFF_ATTEMPT[] __asm__("s_0838fa5c");
extern const char d_0838fa6a[] __asm__("d_0838fa6a");
extern const char str_SNIFF_TIMEOUT[] __asm__("s_0838fa70");
extern const char d_0838fa7e[] __asm__("d_0838fa7e");
extern const char str_SNIFF_MAX_INTERVAL[] __asm__("s_0838fa84");
extern const char d_0838fa97[] __asm__("d_0838fa97");
extern const char str_SNIFF_MIN_INTERVAL[] __asm__("s_0838fa9c");
extern const char str_FFFF[] __asm__("s_0838fab0");
extern const char str_SNIFF_START[] __asm__("s_0838fab8");
extern const char str_3[] __asm__("d_0838fac4");
extern const char str_SNIFF_POLICY[] __asm__("s_0838fac8");
extern const char str_DeviceName[] __asm__("s_0838fad8");

int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned int *count) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned i, char **s, unsigned int *len) __asm__("FUN_08048070");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, int n) __asm__("FUN_08046da0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int bt_os_getHandle(void) __asm__("FUN_081d5b58");
void btmgr_onNameEvent(void *ev) __asm__("FUN_082012dc");
void btmgr_cmdDone(void *r) __asm__("FUN_082011d4");
void bt_addrClear(unsigned char *addr) __asm__("FUN_08200f2c");
char *bt_cfgGetString(void *cfg, char *dst, unsigned int size, const char *key, const char *def) __asm__("FUN_08200ebc");
int cvc_parseHex(const char *s) __asm__("FUN_08200e38");
int bt_regAdd(void *r) __asm__("FUN_081efeb8");
int bt_regSetMask(void *r, int mask) __asm__("FUN_081eff24");
int bt_setName(const char *name, unsigned char len) __asm__("FUN_081f0488");
int bt_secRegister(struct btmgr_sec *s) __asm__("FUN_081f0a08");
int bt_setCodService(unsigned int svc) __asm__("FUN_081f1050");
void bt_l2secCb(void *ev) __asm__("FUN_08228778");
unsigned char bt_setF178(unsigned char v) __asm__("FUN_081f0824");
void *bt_setConnCb(void *p) __asm__("FUN_081f080c");
void *bt_setF170(void *p) __asm__("FUN_081f08bc");
void *bt_setF168(void *p) __asm__("FUN_081f08d4");
int obex_linkInit(void) __asm__("FUN_081e7a44");
int obex_init(void) __asm__("FUN_081e5be4");
int obapp_init(void) __asm__("FUN_082230f4");
int obsrv_tabInit(void) __asm__("FUN_082256d4");

int btmgr_start(void *cfg) __asm__("FUN_08201c48");

static inline void btmgr_resetModules(void)
{
    struct btmgr_module *m;

    for (m = btmgr_modules; m->start != 0; m++)
        m->started = m->enabled;
}

static inline void btmgr_loadServices(void *cfg)
{
    unsigned int n;
    char *s;
    unsigned int len;
    struct btmgr_module *m;
    unsigned int i;

    n = 0;
    if (ConfigMgr_GetArrayCount(cfg, str_Bluetooth, str_Services, &n) != 0)
        return;
    for (i = 0; i < n; i++) {
        s = 0;
        len = 0;
        if (ConfigMgr_GetValueStringElem(cfg, str_Bluetooth, str_Services, i, &s, &len) != 0)
            continue;
        for (m = btmgr_modules; m->start != 0; m++)
            if (StarRec_PAL_strlen(m->name) == len && StarRec_PAL_strncmp(m->name, s, len) == 0
                && m->started == -1)
                m->started = 1;
    }
}

static inline void btmgr_resetLocal(struct btmgr *b, void *cfg, char *buf)
{
    StarRec_PAL_memset(b->dev, 0, sizeof(b->dev));
    b->ndevs = 0;
    b->scanMode = 0;
    b->connectable = 0;
    b->discoverable = 0;
    bt_addrClear(b->localAddr);
    b->localF = 0;
    bt_cfgGetString(cfg, buf, 20, str_LinkSupervisionTimeout, d_0838fa21 + 3);
    if (StarRec_PAL_strcmp(buf, str_default) == 0)
        b->supervisionTimeout = -1;
    else if (StarRec_PAL_strcmp(buf, str_short) == 0)
        b->supervisionTimeout = 8000;
    else if (StarRec_PAL_strcmp(buf, str_long) == 0)
        b->supervisionTimeout = 32000;
    else
        b->supervisionTimeout = 24000;
}

int btmgr_start(void *cfg)
{
    char buf[20];
    int ret = 0;
    unsigned int i;
    int j;
    int v;

    btmgr_resetModules();
    if (cfg == 0)
        return 5;
    btmgr_loadServices(cfg);
    if (bt_os_getHandle() != 1) {
        ret = 5;
        goto out;
    }
    btmgr.busy = 0;
    btmgr.reg.prev = 0;
    btmgr.regCb = btmgr_onNameEvent;
    btmgr.reg.next = 0;
    btmgr.cmdCb = btmgr_cmdDone;
    (&btmgr.cmd)->prev = 0;
    btmgr.cmd.next = 0;
    btmgr.modules = btmgr_modules;
    btmgr.nlisteners = 0;
    for (j = 0; j < 5; j++) {
        btmgr.listener[j] = 0;
        btmgr.listenerCtx[j] = 0;
    }
    btmgr_resetLocal(&btmgr, cfg, buf);
    btmgr_sniff.attempt = cvc_parseHex(bt_cfgGetString(cfg, buf, 20, str_SNIFF_ATTEMPT, d_0838fa55 + 3));
    if ((short)btmgr_sniff.attempt < 0)
        btmgr_sniff.attempt = 0x7fff;
    if (btmgr_sniff.attempt == 0)
        btmgr_sniff.attempt = 1;
    btmgr_sniff.timeout = cvc_parseHex(bt_cfgGetString(cfg, buf, 20, str_SNIFF_TIMEOUT, d_0838fa6a + 2));
    if (btmgr_sniff.timeout > 40)
        btmgr_sniff.timeout = 40;
    btmgr_sniff.maxIntv = cvc_parseHex(bt_cfgGetString(cfg, buf, 20, str_SNIFF_MAX_INTERVAL, d_0838fa7e + 2)) & ~1;
    if (btmgr_sniff.maxIntv > 0x540)
        btmgr_sniff.maxIntv = 0x540;
    if (btmgr_sniff.maxIntv < 6)
        btmgr_sniff.maxIntv = 6;
    btmgr_sniff.minIntv = cvc_parseHex(bt_cfgGetString(cfg, buf, 20, str_SNIFF_MIN_INTERVAL, d_0838fa97 + 1)) & ~1;
    if (btmgr_sniff.minIntv > btmgr_sniff.maxIntv)
        btmgr_sniff.minIntv = btmgr_sniff.maxIntv;
    if (btmgr_sniff.minIntv < 2)
        btmgr_sniff.minIntv = 2;
    btmgr_sniff.start = cvc_parseHex(bt_cfgGetString(cfg, buf, 20, str_SNIFF_START, str_FFFF));
    btmgr_sniff.policy = cvc_parseHex(bt_cfgGetString(cfg, buf, 20, str_SNIFF_POLICY, str_3));
    if (btmgr_sniff.policy > 3)
        btmgr_sniff.policy = 3;
    if (bt_regAdd(&btmgr) != 0) {
        ret = 5;
        goto out;
    }
    v = bt_regSetMask(&btmgr, 0xffff);
    if (v != 0) {
        ret = 5;
        goto out;
    }
    bt_setName(str_DeviceName, 33);
    bt_setCodService(0x300408);
    bt_setF178(btmgr.scanMode);
    bt_setConnCb(&btmgr);
    bt_setF170(&btmgr);
    bt_setF168(&btmgr);
    obex_linkInit();
    btmgr.sec[0].cb = bt_l2secCb;
    btmgr.sec[0].f8 = v;
    btmgr.sec[0].flags = v;
    bt_secRegister(&btmgr.sec[0]);
    btmgr.sec[1].f8 = 1;
    btmgr.sec[1].flags = v;
    btmgr.sec[1].cb = bt_l2secCb;
    bt_secRegister(&btmgr.sec[1]);
    btmgr.sec[2].cb = bt_l2secCb;
    btmgr.sec[2].f8 = 3;
    btmgr.sec[2].flags = v;
    bt_secRegister(&btmgr.sec[2]);
    if (obex_init() != 0 && obapp_init() != 0)
        obsrv_tabInit();
    for (i = 0; btmgr.modules[i].start != 0; i++)
        if (btmgr.modules[i].started == 1)
            btmgr.modules[i].start(btmgr.modules[i].name);
    btmgr.state = 1;
out:
    return ret;
}
