/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memmove=0x080450d8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>
#include <algorithm>

struct fsr_item {
    int x0;
    int x4;
    int x8;
    int xc;
};

typedef std::vector<fsr_item> fsr_vec16;
typedef std::vector<long long> fsr_vec8;
typedef std::vector<unsigned int> fsr_vec4;

template<> fsr_vec4::pointer fsr_vec4::_M_allocate_and_copy(size_type n, const_iterator first, const_iterator last);
__asm__(".set _ZNSt6vectorIjSaIjEE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKjS1_EEEEPjjT_S9_, FUN_081a59e0");

template fsr_vec16::iterator fsr_vec16::erase(iterator first, iterator last);
template void fsr_vec8::_M_insert_aux(iterator pos, const long long &x);
template void fsr_vec4::_M_insert_aux(iterator pos, const unsigned int &x);
template fsr_vec4 &fsr_vec4::operator=(const fsr_vec4 &x);
template fsr_vec4::iterator std::upper_bound<fsr_vec4::iterator, unsigned int>(fsr_vec4::iterator first, fsr_vec4::iterator last, const unsigned int &val);

__asm__(".global FUN_081a5500\n.set FUN_081a5500, _ZNSt6vectorI8fsr_itemSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_\n"
        ".global FUN_081a5580\n.set FUN_081a5580, _ZNSt6vectorIxSaIxEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPxS1_EERKx\n"
        ".global FUN_081a56e0\n.set FUN_081a56e0, _ZNSt6vectorIjSaIjEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPjS1_EERKj\n"
        ".global FUN_081a5800\n.set FUN_081a5800, _ZNSt6vectorIjSaIjEEaSERKS1_\n"
        ".global FUN_081a5900\n.set FUN_081a5900, _ZSt11upper_boundIN9__gnu_cxx17__normal_iteratorIPjSt6vectorIjSaIjEEEEjET_S7_S7_RKT0_");
