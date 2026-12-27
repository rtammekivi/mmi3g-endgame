/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 memcpy=0x0804524c */
__asm__(".set _ZTIi, d_082a9f28");
extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct vs_bits {
    virtual ~vs_bits() {}
    virtual void key();
    char d[28];
    vs_bits(int o, unsigned char *buf, unsigned start, unsigned size) throw(int);
    unsigned U32() throw(int) __asm__("FUN_08181440");
    void SkipBytes(int n) throw(int) __asm__("FUN_08181b60");
    void Seek(unsigned long long pos) throw(int) __asm__("FUN_081824e0");
};
__asm__(".set _ZN7vs_bitsC1EiPhjj, FUN_08181fe0");
__asm__(".set _ZTV7vs_bits, 0x082b836c - 8");

struct vs_req {
    int type;
    unsigned char *buf;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int sub;
};

struct vs_buf {
    virtual void v0();
    virtual void release();
    unsigned char *data;
};

struct vs_pool {
    int init(int size) __asm__("FUN_08106b80");
    int get(vs_buf **b) __asm__("FUN_08106bc0");
};

struct vs_dec {
    virtual void v0(), v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9();
    virtual void v10(), v11(), v12(), v13(), v14(), v15(), v16(), v17(), v18(), v19();
    virtual void v20(), v21(), v22(), v23(), v24(), v25(), v26(), v27(), v28(), v29();
    virtual void v30();
    virtual int video(unsigned char *d, int a, int b, int c, int e, int f, int g);
    virtual void v32();
    virtual int priv(unsigned char *d, int a, int b, int c, int e);
};

struct vs_dev {
    virtual void v0(), v1(), v2();
    virtual vs_dec *dec();
    virtual void v4(), v5();
    virtual struct vs_src *src();
};

struct vs_src;
struct vs_disc;
struct vs_nav;

struct vs_player {
    virtual void v0(), v1();
    virtual vs_dev *dev();
};

vs_disc *vs_disc_of(vs_src *s) __asm__("FUN_08202c80");
void vs_range(vs_disc *d, int n, unsigned char **base, unsigned *cnt) __asm__("FUN_081fe660");
vs_nav *vs_nav_of(vs_src *s) __asm__("FUN_08202dc0");
void vs_nav_pci(vs_nav *n, vs_bits *b) __asm__("FUN_0826c800");
int vs_nav_set(vs_nav *n, int a, int b) __asm__("FUN_0826ca80");

struct vs_state {
    char pad0[24];
    int flag;
};

struct vs_rx0 {
    virtual void a0();
};

struct vs_rx : vs_rx0, vs_player {
    char pad8[0x37c - 8];
    vs_state st;
    vs_pool pool;
    int pack(vs_req *q, vs_bits *b) throw(int) __asm__("FUN_0820a1c0");
    int pes(vs_req *q, vs_bits *b) throw(int) __asm__("FUN_0820a580");
    int scan(int a, int n) __asm__("FUN_0820b280");
};

int vs_rx::scan(int a, int n)
{
    int ret;
    vs_state *s = &st;
    if (s->flag) {
        ret = pool.init(0x800);
        if (ret)
            return ret;
        s->flag = 0;
    }
    unsigned char *base;
    unsigned cnt;
    vs_buf *buf;
    vs_range(vs_disc_of(dev()->src()), n, &base, &cnt);
    try {
        vs_bits b(0, base, 0, cnt << 11);
        vs_req q;
        q.f24 = 0;
        if (cnt)
            cnt--;
        for (unsigned i = 0; i < cnt; i++) {
            unsigned off = i * 0x800;
            b.Seek(off);
            ret = pack(&q, &b);
            if (ret) {
                b.Seek(off);
                if (b.U32() == 0x1b9)
                    return 0;
                else
                    return ret;
            }
            unsigned code = b.U32();
            if (code == 0x1e0) {
                ret = pool.get(&buf);
                if (ret == 0) {
                    memcpy(buf->data, base + i * 0x800, 0x800);
                    q.buf = buf->data;
                    ret = pes(&q, &b);
                    if (ret == 0)
                        ret = dev()->dec()->video(q.buf, q.f8, q.f12, q.f24, q.f28, ret, 1);
                    if (ret)
                        buf->release();
                }
                if (ret == (int)0x80000012)
                    i--;
            } else if (code == 0x1bb) {
                b.SkipBytes(17);
                if (b.U32() == 0x1bf) {
                    b.SkipBytes(3);
                    vs_nav_pci(vs_nav_of(dev()->src()), &b);
                    vs_nav_set(vs_nav_of(dev()->src()), 0, q.f28);
                }
            } else if (code == 0x1bd) {
                ret = pool.get(&buf);
                if (ret == 0) {
                    memcpy(buf->data, base + i * 0x800, 0x800);
                    q.buf = buf->data;
                    ret = pes(&q, &b);
                    if (ret == 0)
                        ret = dev()->dec()->priv(q.buf, q.f8, q.f12, q.f24, q.f28);
                    if (ret)
                        buf->release();
                }
                if (ret == (int)0x80000012)
                    i--;
            }
        }
    } catch (int e) {
        return e;
    }
    return 0;
}
