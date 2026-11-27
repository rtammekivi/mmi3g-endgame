/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
#include <vector>

typedef std::vector<long long> fsr_vec8;
typedef std::vector<unsigned int> fsr_vec4;

template<> fsr_vec8::iterator fsr_vec8::erase(iterator first, iterator last);
template<> fsr_vec4::iterator fsr_vec4::erase(iterator first, iterator last);
__asm__(".set _ZNSt6vectorIxSaIxEE5eraseEN9__gnu_cxx17__normal_iteratorIPxS1_EES5_, FUN_081a5960\n"
        ".set _ZNSt6vectorIjSaIjEE5eraseEN9__gnu_cxx17__normal_iteratorIPjS1_EES5_, FUN_081a59a0");

struct fsr_state {
    long long x0;
    fsr_vec8 a;
    fsr_vec8 b;
    int x20;
    fsr_vec4 c;
    fsr_vec4 d;
    void reset() __asm__("FUN_081a2840");
};

void fsr_state::reset()
{
    x0 = 0;
    a.clear();
    b.clear();
    x20 = 0;
    c.clear();
    d.clear();
}
