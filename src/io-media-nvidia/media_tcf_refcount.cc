/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");

extern "C" void _ZdaPv(void *p);

struct NvRefObj;
struct NvRefObjVt {
    void *v[3];
    void (*del)(NvRefObj *o);
};
struct NvRefObj {
    NvRefObjVt *vt;
    unsigned long count;
};

void media_trace_tcf(void) __asm__("FUN_080d1000");
void media_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

unsigned long media_addref(NvRefObj *o) __asm__("FUN_080d1040");
unsigned long media_addref(NvRefObj *o)
{
    return ++o->count;
}

unsigned long th_080d1060(char *p) __asm__("FUN_080d1060");
unsigned long th_080d1060(char *p)
{
    return media_addref((NvRefObj *)(p + *(int *)(*(char **)p - 12)));
}

unsigned long media_release2(NvRefObj *o) __asm__("FUN_080d1080");
unsigned long media_release2(NvRefObj *o)
{
    unsigned long r = --o->count;
    if (r == 0)
        if (o)
            o->vt->del(o);
    return r;
}

unsigned long th_080d10c0(char *p) __asm__("FUN_080d10c0");
unsigned long th_080d10c0(char *p)
{
    return media_release2((NvRefObj *)(p + *(int *)(*(char **)p - 16)));
}
