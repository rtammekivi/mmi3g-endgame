/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvRefObj;
struct NvRefObjVt {
    void *v[3];
    void (*destroy)(NvRefObj *o);
};
struct NvRefObj {
    NvRefObjVt *vt;
    int ref;
};

int nv_ref_release(NvRefObj *o) __asm__("FUN_080e40e0");
int nv_ref_release(NvRefObj *o)
{
    int r = --o->ref;
    if (r == 0) {
        if (o)
            o->vt->destroy(o);
    }
    return r;
}
