/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSs12_M_leak_hardEv=0x08045af8 _ZNSs7replaceEjjPKcj=0x080454ec */
#include <string>
#include <vector>

struct fsr_item {
    int x0;
    int x4;
    int x8;
    int xc;
};

typedef std::vector<fsr_item> fsr_vec16;

template<> fsr_vec16::iterator fsr_vec16::erase(iterator first, iterator last);
__asm__(".set _ZNSt6vectorI8fsr_itemSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081a5500");

struct fsr_unk {
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct fsr_state {
    void reset() __asm__("FUN_081a2840");
};

struct fsr_bufs {
    int x0;
};

int fsr_bufs_destroy(fsr_bufs *b) __asm__("FUN_08106ba0");

struct fsr_obj {
    virtual void m0();
    char pad[0x84 - 4];
    fsr_bufs bufs;
    char pad2[0xd8 - 0x88];
    fsr_unk *xd8;
    int xdc;
    std::string xe0;
    int xe4;
    fsr_vec16 xe8;
    fsr_unk *xf4;
    fsr_state st;
    int close();
};

static inline void fsr_release(fsr_unk *&p)
{
    fsr_unk *t = p;
    if (t) {
        p = 0;
        t->Release();
    }
}

int fsr_obj::close()
{
    fsr_bufs_destroy(&bufs);
    fsr_release(xd8);
    fsr_release(xf4);
    xdc = 0;
    st.reset();
    xe0.erase(xe0.begin(), xe0.end());
    fsr_release(xf4);
    xe8.erase(xe8.begin(), xe8.end());
    xe4 = 0;
    return 0;
}
__asm__(".global FUN_081a2de0\n.set FUN_081a2de0, _ZN7fsr_obj5closeEv");
