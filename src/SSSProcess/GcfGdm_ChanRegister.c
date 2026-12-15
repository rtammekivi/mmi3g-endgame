/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
typedef struct {
    char *str;
} dynstring_t;

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    void *ctx;
};

struct GdmEntry {
    const char *name;
    const char *params;
};

int GcfGdm_GetEntries(void *ctx, struct GdmEntry **e) __asm__("FUN_0804e07c");
int GcfGdm_GetName(void *ctx, char ***name) __asm__("FUN_0804efa0");
int GcfGdm_ReadConfig(void *ctx) __asm__("FUN_0804edb8");
int GcfGdm_Error(struct GdmChan *c, const char *msg) __asm__("FUN_0804e50c");
int GcfGdm_Send(struct GdmChan *c, char *msg) __asm__("FUN_0804e340");
int GcfGdm_SetState(void *ctx, int state) __asm__("FUN_0804e120");
int GcfGdm_SendError(struct GdmChan *c, int src, int code, int arg) __asm__("FUN_0804e3a0");
int dynstring_init(dynstring_t **ds);
int dynstring_reset(dynstring_t *ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_deInit(dynstring_t **ds);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);

extern const char msg_configError[] __asm__("s_0811bc80");
extern const char fmt_regs[] __asm__("s_0811bca0");
extern const char fmt_regc[] __asm__("s_0811bcb0");
extern const char fmt_regf[] __asm__("s_0811bcc8");
extern const char str_svcName[] __asm__("s_0811b9a0");
extern const char str_regf[] __asm__("s_0811bc74");

int GcfGdm_ChanRegister(struct GdmChan *c) __asm__("FUN_0804b894");

int GcfGdm_ChanRegister(struct GdmChan *c)
{
    int ret = 0;
    char **name = 0;
    struct GdmEntry *e = 0;
    dynstring_t *ds = 0;
    void *ctx;

    if (c == 0 || c->ctx == 0) {
        ret = 1;
    } else if (GcfGdm_GetEntries(ctx = c->ctx, &e) != 0 || GcfGdm_GetName(ctx, &name) != 0 || dynstring_init(&ds) != 0) {
        ret = 4;
    } else {
    if (GcfGdm_ReadConfig(ctx) != 0) {
        ret = 4;
        GcfGdm_Error(c, msg_configError);
    } else if (dynstring_append(ds, fmt_regs, *name, e->params) != 0) {
        ret = 4;
    } else if (GcfGdm_Send(c, ds->str) != 0) {
        GcfGdm_SetState(ctx, 1);
        GcfGdm_SendError(c, 7, 24, 0);
        ret = 4;
    } else {
        e++;
        GcfGdm_SetState(ctx, 2);
        while (StarRec_PAL_strncmp(str_regf, e->name, 4) != 0 && ret == 0) {
            if (dynstring_reset(ds) != 0) {
                ret = 4;
            } else {
                int r;
                if (StarRec_PAL_strncmp(str_svcName, e->name, StarRec_PAL_strlen(*name)) == 0)
                    r = dynstring_append(ds, fmt_regc, *name, *name, e->params);
                else
                    r = dynstring_append(ds, fmt_regc, *name, e->name, e->params);
                if (r != 0) {
                    ret = 4;
                } else if (GcfGdm_Send(c, ds->str) != 0) {
                    GcfGdm_SetState(ctx, 1);
                    GcfGdm_SendError(c, 7, 24, 0);
                    ret = 4;
                } else {
                    e++;
                }
            }
        }
        if (ret == 0) {
            if (dynstring_reset(ds) != 0 || dynstring_append(ds, fmt_regf, *name, e->params) != 0) {
                ret = 4;
            } else if (GcfGdm_Send(c, ds->str) != 0) {
                GcfGdm_SetState(ctx, 1);
                GcfGdm_SendError(c, 7, 24, 0);
                ret = 4;
            }
        }
    }
    if (dynstring_deInit(&ds) != 0)
        ret = 4;
    }
    return ret;
}
