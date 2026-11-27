/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");
extern char vt_689c __asm__("d_082a689c");
extern char vt_9b2c __asm__("d_082a9b2c");
extern char vt_9b08 __asm__("d_082a9b08");

extern "C" {
void _ZdaPv(void *p);
void _ZdlPv(void *p);
}
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

struct NvRef {
    void *vt;
    int ref;
};

struct NvObj;
struct NvObjVt {
    void *v[3];
    void (*destroy)(NvObj *o);
};
struct NvObj {
    NvObjVt *vt;
    NvRef r;
};

void nvcap_trace_tcf(void) __asm__("FUN_080cee80");
void nvcap_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nvcap_mutex_tcf(void) __asm__("FUN_080ceec0");
void nvcap_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

int nvobj_addref(NvObj *o) __asm__("FUN_080ceee0");
int nvobj_addref(NvObj *o)
{
    NvRef *r = &o->r;
    return ++r->ref;
}

int nvobj_addref_v(char *p) __asm__("FUN_080cef00");
int nvobj_addref_v(char *p)
{
    return nvobj_addref((NvObj *)(p + ((int *)(*(char **)p - 64))[13]));
}

int nvobj_release(NvObj *o) __asm__("FUN_080cef20");
int nvobj_release(NvObj *o)
{
    NvRef *r = &o->r;
    int n = --r->ref;
    if (n == 0) {
        if (o)
            o->vt->destroy(o);
    }
    return n;
}

int nvobj_release_v(char *p) __asm__("FUN_080cef60");
int nvobj_release_v(char *p)
{
    return nvobj_release((NvObj *)(p + ((int *)(*(char **)p - 64))[12]));
}

int nv_cbec0(char *p) __asm__("FUN_080cbec0");
int nv_cc320(char *p) __asm__("FUN_080cc320");
int nv_ce980(char *p) __asm__("FUN_080ce980");
int nvcap_f3(char *p) __asm__("FUN_080ce9a0");
void nvcap_flush(char *p) __asm__("FUN_080ce9c0");
int nvcap_zero(char *p) __asm__("FUN_080ceae0");
int nvcap_write(char *p, void *b) __asm__("FUN_080ceb00");
void nvcap_nop(char *p) __asm__("FUN_080ceca0");
void nvcap_stop(char *p) __asm__("FUN_080cecc0");
int nvcap_f3b(char *p) __asm__("FUN_080ced00");
int nvcap_f2(char *p) __asm__("FUN_080ced20");

int t_080cef80(char *p) __asm__("FUN_080cef80");
int t_080cef80(char *p)
{
    return nv_cbec0(p + ((int *)(*(char **)p - 64))[11]);
}

int t_080cefa0(char *p) __asm__("FUN_080cefa0");
int t_080cefa0(char *p)
{
    return nv_cbec0(p - 20);
}

int t_080cefc0(char *p) __asm__("FUN_080cefc0");
int t_080cefc0(char *p)
{
    return nv_cbec0(p - 16);
}

int t_080cefe0(char *p) __asm__("FUN_080cefe0");
int t_080cefe0(char *p)
{
    return nv_cbec0(p - 12);
}

int t_080cf000(char *p) __asm__("FUN_080cf000");
int t_080cf000(char *p)
{
    return nv_cbec0(p - 4);
}

int t_080cf020(char *p) __asm__("FUN_080cf020");
int t_080cf020(char *p)
{
    return nv_cc320(p + ((int *)(*(char **)p - 64))[11]);
}

int t_080cf040(char *p) __asm__("FUN_080cf040");
int t_080cf040(char *p)
{
    return nv_cc320(p - 20);
}

int t_080cf060(char *p) __asm__("FUN_080cf060");
int t_080cf060(char *p)
{
    return nv_cc320(p - 16);
}

int t_080cf080(char *p) __asm__("FUN_080cf080");
int t_080cf080(char *p)
{
    return nv_cc320(p - 12);
}

int t_080cf0a0(char *p) __asm__("FUN_080cf0a0");
int t_080cf0a0(char *p)
{
    return nv_cc320(p - 4);
}

int t_080cf0c0(char *p) __asm__("FUN_080cf0c0");
int t_080cf0c0(char *p)
{
    return nv_ce980(p - 12);
}

int t_080cf0e0(char *p) __asm__("FUN_080cf0e0");
int t_080cf0e0(char *p)
{
    return nvcap_f3(p - 12);
}

void t_080cf100(char *p) __asm__("FUN_080cf100");
void t_080cf100(char *p)
{
    nvcap_flush(p - 12);
}

int t_080cf120(char *p) __asm__("FUN_080cf120");
int t_080cf120(char *p)
{
    return nvcap_zero(p - 16);
}

int t_080cf140(char *p, void *b) __asm__("FUN_080cf140");
int t_080cf140(char *p, void *b)
{
    return nvcap_write(p - 16, b);
}

void t_080cf160(char *p) __asm__("FUN_080cf160");
void t_080cf160(char *p)
{
    nvcap_nop(p - 16);
}

void t_080cf180(char *p) __asm__("FUN_080cf180");
void t_080cf180(char *p)
{
    nvcap_stop(p - 16);
}

int t_080cf1a0(char *p) __asm__("FUN_080cf1a0");
int t_080cf1a0(char *p)
{
    return nvcap_f3b(p - 16);
}

int t_080cf1c0(char *p) __asm__("FUN_080cf1c0");
int t_080cf1c0(char *p)
{
    return nvcap_f2(p - 20);
}

void d_080cf1e0(void **p) __asm__("FUN_080cf1e0");
void d_080cf1e0(void **p)
{
    *p = &vt_689c;
}

void d_080cf200(void **p) __asm__("FUN_080cf200");
void d_080cf200(void **p)
{
    *p = &vt_689c;
    _ZdlPv(p);
}

void d_080cf220(void **p) __asm__("FUN_080cf220");
void d_080cf220(void **p)
{
    *p = &vt_9b2c;
}

void d_080cf240(void **p) __asm__("FUN_080cf240");
void d_080cf240(void **p)
{
    *p = &vt_9b2c;
    _ZdlPv(p);
}

void d_080cf260(void **p) __asm__("FUN_080cf260");
void d_080cf260(void **p)
{
    *p = &vt_9b08;
}

void d_080cf280(void **p) __asm__("FUN_080cf280");
void d_080cf280(void **p)
{
    *p = &vt_9b08;
    _ZdlPv(p);
}
