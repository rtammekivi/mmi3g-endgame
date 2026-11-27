/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneIndTab {
    const char *name[17];
    int value[17];
    void (*cb)(void *ctx, unsigned int n, int old, int v);
    void *ctx;
};

struct GPhoneIndDescr {
    int id;
    const char *name;
};

extern const struct GPhoneIndDescr GPhoneInd_descr[19] __asm__("d_0835a421+3");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int GPhoneIndTab_Init(struct GPhoneIndTab *t, void (*cb)(void *, unsigned int, int, int), void *ctx) __asm__("FUN_081a1a2c");
int GPhoneIndTab_DeInit(struct GPhoneIndTab *t) __asm__("FUN_081a1a70");
void GPhoneIndTab_GetValues(struct GPhoneIndTab *t, struct GPhoneIndTab *out) __asm__("FUN_081a1a90");
int GPhoneIndTab_SetValue(struct GPhoneIndTab *t, unsigned int n, int v) __asm__("FUN_081a1ac8");
void GPhoneIndTab_SetValues(struct GPhoneIndTab *t, const struct GPhoneIndTab *in) __asm__("FUN_081a1b04");
int GPhoneIndTab_IsKnown(struct GPhoneIndTab *t, unsigned int n) __asm__("FUN_081a1b54");
unsigned int GPhoneIndTab_FindByName(struct GPhoneIndTab *t, const char *name, unsigned int *out) __asm__("FUN_081a1b78");
int GPhoneIndTab_SetName(struct GPhoneIndTab *t, const char *name, const char *alias) __asm__("FUN_081a1bd8");
int GPhoneIndTab_FindByIndex(struct GPhoneIndTab *t, const char *name, int *out) __asm__("FUN_081a1c14");
int GPhoneIndTab_GetValue(struct GPhoneIndTab *t, unsigned int n, int *out) __asm__("FUN_081a1c46");

int GPhoneIndTab_Init(struct GPhoneIndTab *t, void (*cb)(void *, unsigned int, int, int), void *ctx)
{
    StarRec_PAL_memset(t, 0, sizeof(*t));
    StarRec_PAL_memset(t->value, -1, sizeof(t->value));
    t->cb = cb;
    t->ctx = ctx;
    return 0;
}

int GPhoneIndTab_DeInit(struct GPhoneIndTab *t)
{
    StarRec_PAL_memset(t, 0, sizeof(*t));
    return 0;
}

void GPhoneIndTab_GetValues(struct GPhoneIndTab *t, struct GPhoneIndTab *out)
{
    StarRec_PAL_memcpy(out->name, t->name, sizeof(t->name));
    StarRec_PAL_memcpy(out->value, t->value, sizeof(t->value));
}

int GPhoneIndTab_SetValue(struct GPhoneIndTab *t, unsigned int n, int v)
{
    if (n < 17) {
        int old = t->value[n];

        t->value[n] = v;
        if (old != v && t->cb != 0)
            t->cb(t->ctx, n, old < 0 ? 0 : old, v);
    }
    return 0;
}

void GPhoneIndTab_SetValues(struct GPhoneIndTab *t, const struct GPhoneIndTab *in)
{
    int i;

    for (i = 0; i < 17; i++) {
        if (in->name[i] != 0) {
            t->name[i] = in->name[i];
            t->value[i] = -1;
            GPhoneIndTab_SetValue(t, i, in->value[i]);
        }
    }
}

int GPhoneIndTab_IsKnown(struct GPhoneIndTab *t, unsigned int n)
{
    int ret = 0;

    if (n < 17 && t->name[n] != 0)
        ret = 1;
    return ret;
}

unsigned int GPhoneIndTab_FindByName(struct GPhoneIndTab *t, const char *name, unsigned int *out)
{
    unsigned int i;
    unsigned int ret = 17;

    for (i = 0; i < 19; i++) {
        if (StarRec_PAL_strcmp(name, GPhoneInd_descr[i].name) == 0) {
            ret = GPhoneInd_descr[i].id;
            break;
        }
    }
    if (out != 0)
        *out = ret;
    return ret;
}

int GPhoneIndTab_SetName(struct GPhoneIndTab *t, const char *name, const char *alias)
{
    unsigned int n = GPhoneIndTab_FindByName(t, name, 0);

    if (n < 17) {
        t->name[n] = alias;
        t->value[n] = -1;
    }
    return 0;
}

int GPhoneIndTab_FindByIndex(struct GPhoneIndTab *t, const char *name, int *out)
{
    int ret = 17;
    int i;

    if (name != 0) {
        for (i = 0; i < 17; i++) {
            if (t->name[i] == name) {
                ret = i;
                break;
            }
        }
    }
    if (out != 0)
        *out = ret;
    return ret;
}

int GPhoneIndTab_GetValue(struct GPhoneIndTab *t, unsigned int n, int *out)
{
    int ret = -1;

    if (n < 17 && t->value[n] >= 0)
        ret = t->value[n];
    if (out != 0)
        *out = ret;
    return ret;
}
