/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _ZdaPv=0x08045984 */
extern "C" void _ZdaPv(void *p);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char hc_mutex_obj __asm__("d_08380ee0");

void hc_mutex_destroy(void *m) __asm__("FUN_08165400");

void hc_trace_tcf(void) __asm__("FUN_0824ae00");
void hc_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void hc_mutex_tcf(void)
{
    hc_mutex_destroy(&hc_mutex_obj);
}

struct hc_Obj {
    void *vt;
};

struct hc_RefBase {
    void *vt;
    int refs;
};

#define hc_adj(p, off) ((hc_Obj *)((char *)(p) + *(int *)((char *)(p)->vt + (off))))

int hc_addref(hc_Obj *p)
{
    hc_RefBase *b = (hc_RefBase *)hc_adj(p, -152);
    return ++b->refs;
}

int hc_addref_thunk(hc_Obj *p)
{
    return hc_addref(hc_adj(p, -12));
}
