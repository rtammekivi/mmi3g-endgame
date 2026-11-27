/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvObj;
struct NvObjVt {
    void *v[3];
    void (*destroy)(NvObj *o);
};
struct NvObj {
    NvObjVt *vt;
    int ref;
};

int media_e_release(NvObj *o) __asm__("FUN_080db820");
int media_e_release(NvObj *o)
{
    int n = --o->ref;
    if (n == 0) {
        if (o)
            o->vt->destroy(o);
    }
    return n;
}

int media_e_release_v(char *p) __asm__("FUN_080db860");
int media_e_release_v(char *p)
{
    return media_e_release((NvObj *)(p + ((int *)(*(char **)p - 64))[12]));
}
