/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-expensive-optimizations */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 malloc=0x08044fdc free=0x08045984 */
__asm__(".set _ZTIi, d_082a9f28");

void *gs_malloc(unsigned int n) __asm__("malloc");
extern "C" void free(void *p) throw();

struct gs_regs;
const char *gs_play_dir(gs_regs *r) __asm__("FUN_08206a00");

struct gs_name {
    char d[28];
    gs_name(const char *dir, int type, int vts, int part);
    const char *str() throw() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7gs_nameC1EPKciii, FUN_0825aaa0");

struct gs_file {
    virtual void v0();
    virtual void v1();
    virtual int read(char *buf, unsigned n);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void seek(long long pos);
};

struct gs_media {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual gs_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual gs_file *open(const char *name, int mode);
};

struct gs_seg {
    unsigned id;
    char *buf;
};

struct gs_ctx {
    virtual void v0();
    virtual void v1();
    virtual gs_media *media();
    char x4[0xff8];
    gs_seg seg;
    int load(unsigned n) __asm__("FUN_081fe3e0");
};

int gs_entry_get(gs_ctx *p, unsigned n, unsigned *off, unsigned *len) throw() __asm__("FUN_081fdfc0");

int gs_ctx::load(unsigned n)
{
    gs_seg *g = &seg;
    if (g->id == n)
        return 0;
    if (g->buf)
        free(g->buf);
    g->buf = 0;
    g->id = 0;
    unsigned off, len;
    int r = gs_entry_get(this, n, &off, &len);
    if (r)
        return r;
    g->buf = (char *)gs_malloc(len << 11);
    register __typeof__(0x8000000a) k_0x8000000a __asm__("r10") = 0x8000000a;
    if (!g->buf)
        return k_0x8000000a;
    try {
        gs_file *f = media()->open(gs_name(gs_play_dir(media()->regs()), 7, 0, 0).str(), 0);
        { register __typeof__(f) f_h __asm__("r3") = f;
        f_h->seek(off << 11);
        }
        f->read(g->buf, len << 11);
    } catch (int e) {
        return e;
    }
    if (r == 0)
        seg.id = n;
    return r;
}
