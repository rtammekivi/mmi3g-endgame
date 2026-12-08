/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse --param max-cse-path-length=7 */
struct GPhoneLoaderIo {
    void *h;
    int count;
    void *arg;
    char pad0c[0x30 - 0x0c];
    int (*read)(void *h, char *buf, int len, void *arg);
};

struct GPhoneLoaderRev {
    unsigned int version;
    int agFeatures;
};

struct GPhoneLoaderType {
    char pad0[0x10];
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
};

struct GPhoneLoader {
    unsigned int started : 1;
    unsigned int : 31;
    struct GPhoneLoaderIo *io;
    struct GPhoneLoaderRev *rev;
    struct GPhoneLoaderType *type;
    char pad10[0x1c - 0x10];
    char task[0x38 - 0x1c];
    char tasks[0x60 - 0x38];
    unsigned char flags[4];
    char ind[0x188 - 0x64];
    char slc[0x1ec - 0x188];
    char job[0x214 - 0x1ec];
    char line[0x418 - 0x214];
    int f418;
    int f41c;
    unsigned int len;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_SetState() __asm__("FUN_08167426");
int GPhoneJob_QueryState() __asm__("FUN_0816740c");
int GPhoneTask_Init(void *l, void *tasks, int count, int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int GPhoneInd_Init(void *ind, void *list, void (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
int GPhoneSlc_Init(void *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx, unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void GPhoneLoader_Begin() __asm__("FUN_08162978");

int GPhoneLoader_Start(struct GPhoneLoader *l, struct GPhoneLoaderIo *io, struct GPhoneLoaderRev *rev, struct GPhoneLoaderType *type) __asm__("FUN_0816265c");

static inline void GPhoneLoader_Flush(struct GPhoneLoader *l)
{
    int i = 0x400;
    int full = 0;
    int n;
    char buf[100];

    l->f41c = full == 1;
    l->f418 = full == 1;
    if (l->len != 0) {
        l->line[l->len > 0x80 ? 0x80 : l->len] = 0;
        l->len = 0;
    }
    while ((n = l->io->read(l->io->h, buf, 99, l->io->arg)) > 0) {
        buf[n] = 0;
        if (--i == 0)
            break;
    }
}

int GPhoneLoader_Start(struct GPhoneLoader *l, struct GPhoneLoaderIo *io, struct GPhoneLoaderRev *rev, struct GPhoneLoaderType *type)
{
    int ret = 0;
    int mask;
    int hf;

    if (l == 0)
        return -9999;
    if (io == 0) {
        ret = -1001;
    } else if (rev == 0) {
        ret = -1002;
    } else if (l->started) {
        ret = -100;
    } else {
        StarRec_PAL_memset(l, 0, sizeof *l);
        l->io = io;
        l->rev = rev;
        l->type = type;
        if (io->count <= 0)
            ret = -500;
        if (GPhoneTask_Init(l->task, l->tasks, 2, GPhoneJob_QueryState, GPhoneJob_SetState) != 0)
            ret = -501;
        GPhoneJob_Init(l->job, l->task);
        if (GPhoneFlags_Init(l->flags) != 0)
            ret = -503;
        if (GPhoneInd_Init(l->ind, l->task, 0, l, l->flags) != 0)
            ret = -520;
        if (GPhoneSlc_Init(l->slc, l->task, l->flags, l->ind) != 0)
            ret = -520;
        l->started = 1;
        GPhoneLoader_Flush(l);
        mask = type->f10 + (type->f14 << 1) + (type->f18 << 2) + (type->f1c << 3)
            + (type->f20 << 4) + (type->f24 << 5) + (type->f28 << 6);
        if (rev->version > 0x104)
            hf = ~mask & 103;
        else
            hf = ~mask & 7;
        if (GPhoneSlc_Start(l->slc, hf, rev->agFeatures, GPhoneLoader_Begin, l, 1000, 3000, 0) != 0)
            ret = -530;
    }
    return ret;
}
