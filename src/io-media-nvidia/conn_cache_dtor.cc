/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN18INvConnectionCacheD1Ev=FUN_08275ca0,_ZN18INvConnectionCacheD0Ev=FUN_08275cc0 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdlPv=0x08045420 */
struct INvConnectionCache {
    virtual void c0() = 0;
    virtual void c1() = 0;
    virtual void c2() = 0;
    virtual void c3() = 0;
    virtual void c4() = 0;
    virtual void c5() = 0;
    virtual void c6() = 0;
    virtual ~INvConnectionCache() {}
};

__asm__(".set _ZTV18INvConnectionCache, 0x082c14b8 - 8");

extern char ncc_vt[] __asm__("_ZTV18INvConnectionCache");
template <int N> void *ncc_ref() { return ncc_vt; }
template void *ncc_ref<0>();
