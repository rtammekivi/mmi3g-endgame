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
extern char nv_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

void nv_cdda_trace_tcf(void) __asm__("FUN_0810d980");
void nv_cdda_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_cdda_mutex_tcf(void) __asm__("FUN_0810d9c0");
void nv_cdda_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

struct NvCddaRef {
    void *vt;
    int ref;
    int AddRef() { return ++ref; }
};

struct NvCddaPrim {
    void *vt;
};

struct NvCdda : NvCddaPrim, NvCddaRef {
    int add_ref() __asm__("FUN_0810d9e0");
};

int NvCdda:: add_ref()
{
    return NvCddaRef::AddRef();
}

int nv_cdda_add_ref_thunk(char *p) __asm__("FUN_0810da00");
int nv_cdda_add_ref_thunk(char *p)
{
    return ((NvCdda *)(p + *(int *)(*(char **)p - 12)))->add_ref();
}
