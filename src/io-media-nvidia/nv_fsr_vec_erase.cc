/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memmove=0x080450d8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 */
#include <vector>
typedef std::vector<long long> ft_vec8;
typedef std::vector<unsigned int> ft_vec4;
typedef __gnu_cxx::__normal_iterator<const unsigned int *, ft_vec4> ft_cit4;

template ft_vec8::iterator ft_vec8::erase(iterator, iterator);
template ft_vec4::iterator ft_vec4::erase(iterator, iterator);
template unsigned int *ft_vec4::_M_allocate_and_copy<ft_cit4>(size_type, ft_cit4, ft_cit4);

template <int N> struct ft_ts_packet {
    void clear();
    int v[10];
    long long t40;
    int x48;
    int x52;
};

template <int N> void ft_ts_packet<N>::clear()
{
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    v[3] = 0;
    v[4] = 0;
    v[5] = 0;
    v[6] = 0;
    v[7] = 0;
    v[8] = 0;
    v[9] = 0;
    t40 = 0;
    x48 = 0;
    x52 = 0;
}

template void ft_ts_packet<0>::clear();

__asm__(".global FUN_081a5960\n.set FUN_081a5960, _ZNSt6vectorIxSaIxEE5eraseEN9__gnu_cxx17__normal_iteratorIPxS1_EES5_\n"
        ".global FUN_081a59a0\n.set FUN_081a59a0, _ZNSt6vectorIjSaIjEE5eraseEN9__gnu_cxx17__normal_iteratorIPjS1_EES5_\n"
        ".global FUN_081a59e0\n.set FUN_081a59e0, _ZNSt6vectorIjSaIjEE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKjS1_EEEEPjjT_S9_");
