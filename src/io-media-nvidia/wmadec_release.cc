/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvRefObj;
struct NvRefObjVt {
    void *v[3];
    void (*del)(NvRefObj *o);
};
struct NvRefObj {
    NvRefObjVt *vt;
    unsigned long count;
};

unsigned long wmadec_release(NvRefObj *o) __asm__("FUN_080d6e00");
unsigned long wmadec_release(NvRefObj *o)
{
    unsigned long r = --o->count;
    if (r == 0)
        if (o)
            o->vt->del(o);
    return r;
}

unsigned long th_080d6e40(char *p) __asm__("FUN_080d6e40");
unsigned long th_080d6e40(char *p)
{
    return wmadec_release((NvRefObj *)(p + *(int *)(*(char **)p - 16)));
}
