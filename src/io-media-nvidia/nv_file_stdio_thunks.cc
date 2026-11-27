/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 */
extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);

struct NvStdFile;

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

int nv_sf_m_21e0(char *p, int a, int b, int c) __asm__("FUN_081721e0");
int nv_sf_m_23e0(char *p, int a, int b, int c) __asm__("FUN_081723e0");
int nv_sf_flush(NvStdFile *f) __asm__("FUN_081725e0");
int nv_sf_seek(NvStdFile *f, long long off, int whence) __asm__("FUN_08172620");
int nv_sf_tell(NvStdFile *f, long long *pos) __asm__("FUN_081726c0");
int nv_sf_size(NvStdFile *f, long long *size) __asm__("FUN_08172700");
int nv_sf_read(NvStdFile *f, long long n, char *buf, long long *got) __asm__("FUN_08172780");
int nv_sf_write(NvStdFile *f, long long n, const char *buf, long long *written) __asm__("FUN_08172880");

void nv_sf_trace_tcf(void) __asm__("FUN_08172960");
void nv_sf_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_sf_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

void nv_sf_unk_dtor(void **p)
{
    *p = (void *)0x082b6b24;
}

void nv_sf_unk_ddtor(void **p)
{
    *p = (void *)0x082b6b24;
    _ZdlPv(p);
}

int th_08172a00(char *p, int a, int b, int c)
{
    return nv_sf_m_21e0(p + *(int *)(*(char **)p - 20), a, b, c);
}

int th_08172a20(char *p, int a, int b, int c)
{
    return nv_sf_m_23e0(p + *(int *)(*(char **)p - 20), a, b, c);
}

int th_08172a40(char *p)
{
    return nv_sf_flush((NvStdFile *)(p + *(int *)(*(char **)p - 24)));
}

int th_08172a60(char *p, long long off, int whence)
{
    return nv_sf_seek((NvStdFile *)(p + *(int *)(*(char **)p - 28)), off, whence);
}

int th_08172a80(char *p, long long *pos)
{
    return nv_sf_tell((NvStdFile *)(p + *(int *)(*(char **)p - 32)), pos);
}

int th_08172aa0(char *p, long long *size)
{
    return nv_sf_size((NvStdFile *)(p + *(int *)(*(char **)p - 36)), size);
}

int th_08172ac0(char *p, long long n, char *buf, long long *got) __asm__("FUN_08172ac0");
int th_08172ac0(char *p, long long n, char *buf, long long *got)
{
    return nv_sf_read((NvStdFile *)(p + *(int *)(*(char **)p - 44)), n, buf, got);
}

int th_08172b00(char *p, long long n, const char *buf, long long *written) __asm__("FUN_08172b00");
int th_08172b00(char *p, long long n, const char *buf, long long *written)
{
    return nv_sf_write((NvStdFile *)(p + *(int *)(*(char **)p - 100)), n, buf, written);
}
