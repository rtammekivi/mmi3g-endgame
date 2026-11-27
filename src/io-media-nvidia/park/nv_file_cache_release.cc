/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct hc_Obj;
struct hc_ObjVt {
    void (*f0)(hc_Obj *o);
    void (*f1)(hc_Obj *o);
    void (*f2)(hc_Obj *o);
    void (*destroy)(hc_Obj *o);
};
struct hc_Obj {
    hc_ObjVt *vt;
};

struct hc_RefBase {
    void *vt;
    int refs;
};

#define hc_adj(p, off) ((hc_Obj *)((char *)(p) + *(int *)((char *)(p)->vt + (off))))

int hc_release(hc_Obj *p) __asm__("hc_release_aea0");
int hc_release(hc_Obj *p)
{
    hc_RefBase *b = (hc_RefBase *)hc_adj(p, -152);
    int n = --b->refs;
    if (n == 0)
        p->vt->destroy(p);
    return n;
}
