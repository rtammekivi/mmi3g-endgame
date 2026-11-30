/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <map>

struct nv_dev;
typedef int (*nv_dev_ctor)(nv_dev **out);
typedef std::map<unsigned, nv_dev_ctor> nv_dev_map;

__asm__(".set _ZNSt8_Rb_treeIjSt4pairIKjPFiPP6nv_devEESt10_Select1stIS7_ESt4lessIjESaIS7_EE8_M_eraseEPSt13_Rb_tree_nodeIS7_E, FUN_0810e1e0");

inline void *operator new(std::size_t, nv_dev_map *p)
{
    return p;
}

extern nv_dev_map nv_dev_types __asm__("d_08381b9c");

void nv_dev_static_init(int init, int prio) __asm__("FUN_0810df20");
void nv_dev_static_init(int init, int prio)
{
    if (prio == 0xffff && init == 1)
        new (&nv_dev_types) nv_dev_map();
    if (prio == 0xffff && init == 0)
        nv_dev_types.~nv_dev_map();
}
