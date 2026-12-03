/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-skip-blocks */
struct GPhoneSrv;

struct PscCfg {
    int f0;
    int enabled;
    int len;
};

struct PscTimer {
    unsigned int due;
    int f4;
    unsigned char ids[8];
    unsigned char idsEnd;
    char pad11[0x95 - 0x11];
    unsigned char f95;
    char pad96[0xa4 - 0x96];
};

struct Psc {
    unsigned int open : 1;
    unsigned int f1 : 1;
    unsigned int f2 : 1;
    unsigned int f3 : 1;
    unsigned int f4 : 1;
    unsigned int f5 : 1;
    unsigned int : 26;
    struct GPhoneSrv *srv;
    int len;
    char padc[0x11c - 0xc];
    unsigned char flags[0x120 - 0x11c];
    char indTab[0x1cc - 0x120];
    char task[0x1e8 - 0x1cc];
    char tasks[0x1008 - 0x1e8];
    unsigned char f1008;
    char pad1009[0x100c - 0x1009];
    unsigned int tick;
    unsigned char f1010;
    unsigned char f1011;
    unsigned char f1012;
    char pad1013;
    int f1014;
    char pad1018[0x1034 - 0x1018];
    int f1034;
    char pad1038[0x103c - 0x1038];
    struct PscTimer timer;
};

extern char s_P001_PSC[] __asm__("s_08357d40");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneVal_Set(void **p, void *v) __asm__("FUN_081a19dc");
int GPhoneVal_Get(void **p, void **out) __asm__("FUN_081a19c2");
int GPhoneTask_Init(void *l, void *tasks, int count, int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneIndTab_Init(void *t, void (*cb)(), void *ctx) __asm__("FUN_081a1a2c");
void Psc_IndChanged() __asm__("FUN_08180c34");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int GPhoneSrv_SetNumber(struct GPhoneSrv *d, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");
void Psc_ClearFrame(struct Psc *d) __asm__("FUN_08185c48");
int GPhoneSrv_SetParam6(struct GPhoneSrv *s, int on) __asm__("FUN_0815ae14");

int Psc_Create(struct Psc *d, struct GPhoneSrv *srv, struct PscCfg *cfg) __asm__("FUN_081874d8");

int Psc_Create(struct Psc *h, struct GPhoneSrv *srv, struct PscCfg *cfg)
{
    struct Psc *d = h;
    int ret;
    int zero;

    if (d == 0)
        return -9999;
    if (d->open) {
        ret = -100;
    } else {
        StarRec_PAL_memset(d, 0, 0x1114);
        d->srv = srv;
        if (cfg->enabled > 0)
            d->len = cfg->len;
        GPhoneTask_Init(d->task, d->tasks, 20, GPhoneVal_Get, GPhoneVal_Set);
        GPhoneIndTab_Init(d->indTab, Psc_IndChanged, d);
        ret = GPhoneFlags_Init(d->flags);
        if (ret != 0)
            ret = -503;
        if (GPhoneSrv_SetNumber(d->srv, s_P001_PSC, 3, 2, 6) != 0)
            ret = -525;
        d->open = 1;
        d->f1010 = 0;
        d->f1011 = 0;
        d->f1012 = 0;
        zero = 0;
        d->f1014 = zero;
        d->f1008 = 1;
        d->tick = StarRec_PAL_GetTickCount();
        Psc_ClearFrame(d);
        StarRec_PAL_memset(&d->timer, 0xff, sizeof d->timer);
        d->timer.f4 = zero;
        d->timer.due = StarRec_PAL_GetTickCount() + 50;
        d->f1034 = zero;
        d->timer.ids[0] = 0xff;
        d->timer.ids[1] = 0xff;
        d->timer.ids[2] = 0xff;
        d->timer.ids[3] = 0xff;
        d->timer.ids[4] = 0xff;
        d->timer.ids[5] = 0xff;
        d->timer.ids[6] = 0xff;
        d->timer.ids[7] = 0xff;
        d->timer.idsEnd = zero;
        __asm__ volatile ("" : : "r" (zero));
        d->timer.f95 = zero;
        GPhoneSrv_SetParam6(d->srv, 1);
        d->f2 = 0;
        d->f3 = 0;
        d->f4 = 0;
        d->f5 = 1;
    }
    return ret;
}
