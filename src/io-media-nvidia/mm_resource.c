/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 strcmp=0x08045a50 AoIterateHoldGet=0x080457f8 MmGetResources=0x08086be0 MmGetResource=0x08086c40 MmGetResourceValue=0x08086d00 MmSetResourceValue=0x08086d40 MmIterateMimeReaders=0x08086e20 MmMimeInfo=0x08086e60 */
struct mm_obj {
    int type;
    char *name;
    int count;
    struct mm_obj **filters;
    int pad;
    void *aoi;
};

struct mm_resource {
    const char *name;
    int pad;
    void *value;
    int pad1[2];
};

struct mm_res_ops {
    struct mm_resource *(*get)(void *o);
    int (*set)(void *o, const char *name, void *value);
};

extern const char str_res_access[] __asm__("s_082a256c");
extern const char str_mime_info[] __asm__("s_082a2580");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
int strcmp(const char *a, const char *b);
int AoIterateHoldGet(const char *name, int ver, void *it, void *x);

struct mm_resource *MmGetResources(struct mm_obj *o)
{
    struct mm_res_ops *ops;

    if (o->type == 2 || o->type == 4) {
        ops = AoGetInterface(o->aoi, str_res_access, 100, 0);
        if (ops)
            return ops->get(o);
    } else if (o->type == 1) {
        return 0;
    }
    return 0;
}

struct mm_resource *MmGetResource(struct mm_obj *o, const char *name)
{
    struct mm_resource *r;
    int i;

    r = MmGetResources(o);
    if (r) {
        for (i = 0; r[i].name; i++)
            if (strcmp(r[i].name, name) == 0)
                return &r[i];
    }
    if (o->type == 1) {
        for (i = o->count - 1; i >= 0; i--) {
            r = MmGetResource(o->filters[i], name);
            if (r)
                return r;
        }
    }
    return 0;
}

void *MmGetResourceValue(struct mm_obj *o, const char *name)
{
    struct mm_resource *r;

    r = MmGetResource(o, name);
    if (r == 0)
        return 0;
    return r->value;
}

int MmSetResourceValue(struct mm_obj *o, const char *name, void *value)
{
    struct mm_res_ops *ops;
    int i;
    int e;

    if (o->type == 2 || o->type == 4) {
        ops = AoGetInterface(o->aoi, str_res_access, 100, 0);
        if (ops == 0)
            return 0xfbf;
        return ops->set(o, name, value);
    }
    if (o->type == 1) {
        for (i = o->count - 1; i >= 0; i--) {
            e = MmSetResourceValue(o->filters[i], name, value);
            if (e == 0 || e == 0xfc1)
                return e;
        }
        return 0xfc0;
    }
    return 0xfb3;
}

int MmIterateMimeReaders(void *it)
{
    int x;

    return AoIterateHoldGet(str_mime_info, 100, it, &x);
}

void *MmMimeInfo(void *aoi)
{
    return AoGetInterface(aoi, str_mime_info, 100, 0);
}
