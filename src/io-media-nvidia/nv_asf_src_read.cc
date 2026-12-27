/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CDemuxAsf4ReadILi0EEEbv=FUN_080fddc0 -lsda=FUN_080fddc0=d_0837c05b -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c __fpscr_values=0x0837a6b4 __fixsfdi=0x08045804 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdaPv=0x08045984 __movstr_i4_even=0x0804506c __gxx_personality_sj0=0x08045c24 __udivsi3_i4=0x0804548c __divdi3_i4=0x08045630 __fixsfdi=0x08045804 __fpscr_values=0x0837a6b4 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>
#include <list>

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvVReq {
    int x[0x468 / 4];
};

struct CMediaAudioConf {
    int x0;
    int x4;
    unsigned bitrate;
    short x[41];
};

struct NvByteArray {
    unsigned char *p;
    ~NvByteArray()
    {
        if (p)
            delete[] p;
        p = 0;
    }
};

struct NvAvItem {
    int d[5];
};

struct NvAvConf {
    int x0;
    int x4;
    int x8[4];
    NvVReq video;
    CMediaAudioConf audio;
    NvByteArray data;
    int size;
    int used;
    int pos;
    std::list<NvAvItem> list;
    char pad[0x51c - 0x4f4];
    NvAvConf();
    NvAvConf(const NvAvConf &);
};

typedef std::map<unsigned, NvAvConf> NvAvMap;
typedef std::_Rb_tree<unsigned, NvAvMap::value_type, std::_Select1st<NvAvMap::value_type>, std::less<unsigned>, std::allocator<NvAvMap::value_type> > NvAvTree;

__asm__(".set _ZN8NvAvConfC1Ev, FUN_08101b20\n"
        ".set _ZN8NvAvConfC1ERKS_, FUN_08103a80\n"
        ".set _ZNSt10_List_baseI8NvAvItemSaIS0_EE7__clearEv, FUN_081037a0\n"
        ".set _ZNSt8_Rb_treeIjSt4pairIKj8NvAvConfESt10_Select1stIS3_ESt4lessIjESaIS3_EE11lower_boundERS1_, FUN_08103d00\n"
        ".set _ZNSt8_Rb_treeIjSt4pairIKj8NvAvConfESt10_Select1stIS3_ESt4lessIjESaIS3_EE13insert_uniqueESt17_Rb_tree_iteratorIS3_RS3_PS3_ERKS3_, FUN_081037e0");
extern template void std::_List_base<NvAvItem, std::allocator<NvAvItem> >::__clear();
extern template NvAvTree::iterator NvAvTree::insert_unique(NvAvTree::iterator, const NvAvMap::value_type &);

struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
    unsigned char *x4;
    unsigned x8;
    unsigned char *data;
    unsigned len;
    long long t0;
};

extern "C" int fprintf(void *f, const char *fmt, ...);
extern const char s_assert[] __asm__("s_082b0534");
extern const char s_m_pt[] __asm__("s_082b0578");
extern const char s_nvptr_h[] __asm__("s_082b0580");
template <class T> struct NvPtr {
    T *m_pT;
    T *get() { return m_pT; }
    T *operator->()
    {
        (m_pT) || (fprintf((void *)0x08380678, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

struct NvAsfCtl;
struct NvAsfCtlVt {
    void *v[2];
    int (*deliver)(NvAsfCtl *c, NvBuf *b);
    int (*deliver_audio)(NvAsfCtl *c, NvBuf *b);
    void *v4;
    void (*done)(NvAsfCtl *c);
    void (*fail)(NvAsfCtl *c, int err);
};
struct NvAsfCtl {
    NvAsfCtlVt *vt;
};

struct CNvAsfParser {
    int Process() __asm__("FUN_08117580");
};

extern const long long nv_time_invalid __asm__("d_082a6a18");

static inline float nv_abs(float f) { return f < 0.0 ? -f : f; }

struct NvAsfTrick {
    void *cb;
    void *ctx;
    long long step;
    unsigned skip;
    long long pos;
    int x28;
    int mode;
    int done;
};

struct INvVBase {
    virtual void v0();
};

struct CDemuxAsf : virtual INvVBase {
    virtual void v1();
    virtual void v2();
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
    virtual int Seek(long long from, long long to, long long *pos);
    char pad4[0x44];
    float m_speed;
    char pad4c[0x8c - 0x4c];
    NvAsfCtl *m_ctl;
    CNvAsfParser m_parser;
    char pad91[0x27c - 0x91];
    NvAsfTrick m_trick;
    char pad2a4[0x314 - 0x2a4];
    NvPtr<NvBuf> m_vb;
    NvPtr<NvBuf> m_ab;
    NvAvMap m_map;
    long long m_x328;
    long long m_x330;
    int m_x338[2];
    unsigned m_video;
    unsigned m_audio;
    template <int N> bool Read();
};

void nv_src_notify(CDemuxAsf *s, int x) __asm__("FUN_080f77a0");

template NvAvTree::iterator NvAvTree::lower_bound(const unsigned &);

template <int N> bool CDemuxAsf::Read()
{
    int r;
    long long t = nv_time_invalid;
    bool more = false;
    if (m_vb.get()) {
        t = m_vb->t0;
        r = m_ctl->vt->deliver(m_ctl, m_vb.get());
        if (r == (int)0x80000012)
            return false;
        if (NV_FAILED(r)) {
            m_vb.release();
            m_ctl->vt->fail(m_ctl, r);
            nv_src_notify(this, 0);
            return true;
        }
        m_vb.release();
        if (m_trick.mode)
            more = true;
    }
    if (m_ab.get()) {
        t = m_ab->t0;
        if (m_trick.mode)
            m_trick.step = (long long)(m_ab->len * 90 / (m_map[m_audio].audio.bitrate / 8000)) * (long long)(!(m_speed < 0.0) ? m_speed : -m_speed);
        if (!m_trick.mode && m_speed > 1.0) {
            if (--m_trick.skip) {
                m_ab.release();
                return true;
            }
            m_trick.skip = (unsigned)(nv_abs(*(volatile float *)&m_speed) + 0.99);
        }
        r = m_ctl->vt->deliver_audio(m_ctl, m_ab.get());
        if (r == (int)0x80000012)
            return false;
        if (NV_FAILED(r)) {
            m_ab.release();
            m_ctl->vt->fail(m_ctl, r);
            nv_src_notify(this, 0);
            return true;
        }
        m_ab.release();
        if (m_trick.mode && !m_video)
            more = true;
    }
    if (more) {
        float f = m_speed;
        if (f < 0.0) {
            for (;;) {
                if (m_trick.pos - m_trick.step <= 0) {
                    m_ctl->vt->done(m_ctl);
                    nv_src_notify(this, 0);
                    return true;
                }
                long long pos;
                r = Seek(m_trick.pos - m_trick.step, m_trick.pos, &pos);
                m_trick.pos -= m_trick.step;
                if (NV_FAILED(r)) {
                    m_ctl->vt->fail(m_ctl, r);
                    nv_src_notify(this, 0);
                    return true;
                }
                if (pos < t)
                    break;
                t -= m_trick.step;
            }
        } else if (f > 0.0) {
            for (;;) {
                if (t + m_trick.step >= m_x330 * 9 / 1000) {
                    m_ctl->vt->done(m_ctl);
                    nv_src_notify(this, 0);
                    return true;
                }
                long long pos;
                r = Seek(t + m_trick.step, t, &pos);
                if (NV_FAILED(r)) {
                    m_ctl->vt->fail(m_ctl, r);
                    nv_src_notify(this, 0);
                    return true;
                }
                if (pos > t)
                    break;
                t += m_trick.step;
            }
        }
    }
    r = m_parser.Process();
    if (r == (int)0x80000012)
        return false;
    if (r == (int)0x8000001c) {
        m_ctl->vt->done(m_ctl);
        nv_src_notify(this, 0);
        return true;
    }
    if (NV_FAILED(r)) {
        m_ctl->vt->fail(m_ctl, r);
        nv_src_notify(this, 0);
        return true;
    }
    return true;
}

template bool CDemuxAsf::Read<0>();
