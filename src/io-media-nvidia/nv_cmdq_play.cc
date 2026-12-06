/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 fprintf=0x0804557c memset=0x08045954 */
#include <list>
#include <string.h>

extern "C" int fprintf(void *f, const char *fmt, ...);

extern const char s_assert[] __asm__("s_082b98a0");
extern const char s_nvptr_h[] __asm__("s_082b98c0");
extern const char s_m_pt[] __asm__("s_082b98d8");
extern const char s_not_m_pt[] __asm__("s_082b9898");
#define NV_STDERR ((void *)0x08380678)

struct fsq_item {
    char name[256];
    unsigned x100;
    unsigned x104;
};

typedef std::list<fsq_item> fsq_list;

template<> fsq_list::iterator fsq_list::erase(iterator pos);
__asm__(".set _ZNSt4listI8fsq_itemSaIS0_EE5eraseESt14_List_iteratorIS0_RS0_PS0_E, FUN_081a26c0");

struct fsq_notify {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual int Notify(int id, int what);
};

struct fsq_scope {
    fsq_notify *n;
    int what;
    int id;
    fsq_scope(fsq_notify *nn, int i, int w, int start) : n(nn), what(w), id(i)
    {
        if (n && id != -1)
            n->Notify(id, start);
    }
    ~fsq_scope()
    {
        if (n && id != -1)
            n->Notify(id, what);
    }
};

struct fsq_buf {
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    unsigned char *data;
    unsigned size;
    int x12;
    unsigned len;
    int x20;
    int x24;
    unsigned long long pos;
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    T **operator&()
    {
        (!m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x6a, s_not_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
};

struct fsq_reader {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual int Read(const char *name, unsigned long long pos, unsigned long long size, unsigned char *data,
                     unsigned long long *got);
};

struct fsq_ctl {
    int x0;
    void *cb;
    fsq_reader *reader;
    int state;
};

struct fsq_obj {
    virtual void m0();
    char pad[60];
    fsq_ctl ctl;
    fsq_list items;
    char name[256];
    unsigned x154;
    int x158;
    char pad15c[0x18c - 0x15c];
    char bufs[0x1e4 - 0x18c];
    unsigned esize;
    NvPtr<fsq_buf> buf;
    int notify_id;
    fsq_notify *notify;
    int play() __asm__("FUN_081a1980");
};

static inline bool NV_FAILED(int r) { return r < 0; }

int nv_bq_get(void *q, fsq_buf **out) __asm__("FUN_08106bc0");

int fsq_obj::play()
{
    fsq_scope sc(notify, notify_id, 6, 4);
    int r = nv_bq_get(bufs, &buf);
    if (r == (int)0x80000012) {
        ctl.state = 4;
        return 0;
    }
    if (__builtin_expect(NV_FAILED(r), 0))
        return 0x80000042;
    buf->pos = (unsigned long long)x154 * esize;
    unsigned long long got = 0;
    fsq_buf *p = buf.operator->();
    r = ctl.reader->Read(name, p->pos, buf->size, buf->data, &got);
    if (NV_FAILED(r) || got < esize) {
        if (x158 == 0 && items.front().x104 != (unsigned)-1) {
            buf.release();
            items.erase(items.begin());
            return r;
        }
        memset(buf->data + got, 0, esize - got);
        buf->len = got;
        items.erase(items.begin());
    }
    ctl.state = 2;
    return 0;
}
