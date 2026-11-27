/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gv_Obj;
struct gv_ObjVt {
    void *v[3];
    void (*del)(gv_Obj *o);
};
struct gv_Impl {
    int x0;
    unsigned long count;
};
struct gv_Obj {
    gv_ObjVt *vt;
    gv_Impl impl;
};

unsigned long gv_release(gv_Obj *o) __asm__("FUN_08230f60");
unsigned long gv_release(gv_Obj *o)
{
    gv_Impl *i = &o->impl;
    unsigned long r = --i->count;
    if (r == 0)
        if (o)
            o->vt->del(o);
    return r;
}

unsigned long gv_release_th(char *p) __asm__("FUN_08230fa0");
unsigned long gv_release_th(char *p)
{
    return gv_release((gv_Obj *)(p + *(int *)(*(char **)p - 16)));
}
