/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dsdk_ops {
    int f0;
    int f4;
    const void *f8;
    char *name;
    int f16;
};

struct dsdk_cfg {
    int f0;
    const char *path;
    const void *f8;
    char pad12[20];
    void *arg;
    char pad36[0x11c - 36];
};

struct dsdk_pair {
    int a;
    int b;
};

struct dsdk {
    char hdr0[8];
    struct dsdk_ops *ops;
    char hdr12[12];
    int f24;
    int busy;
    void *cb;
    void *cbArg;
    void *thread;
    char name[18];
    char pad62[2];
    struct dsdk_ops ops64;
    void *sml;
    struct dsdk_cfg cfg;
    struct dsdk_pair pair;
    void *sema;
    int aborted;
    unsigned short sessionId;
};

extern const char dsdk_hdrTmpl[] __asm__("d_082a5cf9+247");
extern const char dsdk_opsTmpl[] __asm__("d_082a5cf9+227");
extern const char dsdk_cfgTmpl[] __asm__("d_082a5cbb+5");
extern const char dsdk_opsData[] __asm__("d_082a5cac");
extern const char dsdk_path[] __asm__("s_082a5cb0");
extern const char dsdk_cfgData[] __asm__("d_082a5cbb+1");
extern const struct dsdk_pair dsdk_pairTmpl __asm__("d_082a5bb9+3");

void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int sml_Init(struct dsdk *d, void **sml) __asm__("FUN_080b29f8");
int sml_Reset(void *sml, int a, int b) __asm__("FUN_080b2b84");
int sml_Configure(void *sml, struct dsdk_cfg *cfg, struct dsdk_pair *pair) __asm__("FUN_080b2df8");
int StarRec_PAL_SemaInit(void *sema, int value) __asm__("FUN_08047120");
int StarRec_PAL_SemaDeInit(void **s) __asm__("FUN_080480a8");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadCreate(void *thread, void *(*func)(struct dsdk *), void *arg) __asm__("FUN_08048984");
void *dsdk_Thread(struct dsdk *d) __asm__("FUN_080908ac");

int dsdk_Start(struct dsdk *d, const char *name, const int *mode) __asm__("FUN_080905f0");

int dsdk_Start(struct dsdk *d, const char *name, const int *mode)
{
    int ret = 1;
    int r;
    int e;

    if (d == 0 || name == 0)
        return 2;
    { register int k __asm__ ("r8"); __asm__ ("" : "=r" (k)); __asm__ ("" : "+r" (e) : "r" (k)); }
    if (d->busy != 0)
        ret = 0;
    else {
        BSS_Lock();
        memcpy(d, dsdk_hdrTmpl, 28);
        d->ops = &d->ops64;
        if (*mode == 2)
            d->f24 = 1;
        memcpy(&d->ops64, dsdk_opsTmpl, 20);
        d->ops64.f8 = dsdk_opsData;
        StarRec_PAL_strncpy(d->name, name, 18);
        *(d->name + 17) = 0;
        d->ops64.name = d->name;
        if (sml_Init(d, &d->sml) != 0)
            ret = 0;
        else if (sml_Reset(d->sml, 0, 0) != 0)
            ret = 0;
        else {
            memcpy(&d->cfg, dsdk_cfgTmpl, sizeof(d->cfg));
            d->cfg.path = dsdk_path;
            switch (*mode) {
            case 2:
                d->cfg.f8 = 0;
                break;
            case 4:
                d->cfg.f8 = dsdk_cfgData;
                break;
            default:
                d->cfg.f8 = 0;
                break;
            }
            d->cfg.arg = d->cbArg;
            d->pair = dsdk_pairTmpl;
            if (sml_Configure(d->sml, &d->cfg, &d->pair) != 0)
                ret = 0;
            else if ((e = StarRec_PAL_SemaInit(&d->sema, 1)) != 0)
                ret = 0;
            else {
                r = StarRec_PAL_ThreadWait(d->thread, 0);
                if (r != 0 && r != 6)
                    ret = 0;
                else {
                    d->aborted = e;
                    d->busy = 1;
                    if (StarRec_PAL_ThreadCreate(d->thread, dsdk_Thread, d) != 0)
                        ret = 0;
                }
            }
        }
        if (ret != 1) {
            if (d->sema != 0)
                StarRec_PAL_SemaDeInit(&d->sema);
            d->busy = 0;
        }
        BSS_Unlock();
    }
    return ret;
}
