/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
#include <vector>

typedef std::vector<long long> fsr_vec8;
typedef std::vector<unsigned int> fsr_vec4;

template<> fsr_vec8 &fsr_vec8::operator=(const fsr_vec8 &x);
template<> fsr_vec4 &fsr_vec4::operator=(const fsr_vec4 &x);
__asm__(".set _ZNSt6vectorIxSaIxEEaSERKS1_, FUN_0810dce0\n"
        ".set _ZNSt6vectorIjSaIjEEaSERKS1_, FUN_081a5800");

struct fsr_state {
    long long x0;
    fsr_vec8 a;
    fsr_vec8 b;
    int x20;
    fsr_vec4 c;
    fsr_vec4 d;
};

struct fsr_obj {
    virtual void v0();
    char pad[0xf8 - 4];
    fsr_state st;
    char pad2[0x140 - 0xf8 - sizeof(fsr_state)];
    void *x140;
    int get_state(fsr_state *out) __asm__("FUN_081a37a0");
    int get_idle(int *out) __asm__("FUN_081a3820");
};

int fsr_obj::get_state(fsr_state *out)
{
    if (!out)
        return 0x8000000e;
    *out = st;
    return 0;
}

int fsr_obj::get_idle(int *out)
{
    if (!out)
        return 0x8000000e;
    *out = x140 == 0;
    return 0;
}
