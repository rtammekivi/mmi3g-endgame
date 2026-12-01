/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN18CNvTxtParserEventsD1Ev=FUN_082734a0,_ZN18CNvTxtParserEventsD0Ev=FUN_082734c0 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdlPv=0x08045420 */
struct CNvTxtParserEvents {
    virtual ~CNvTxtParserEvents() {}
    virtual int e0() { return 0; }
    virtual int e1() = 0;
    virtual int e2() { return 0; }
};

__asm__(".set _ZTV18CNvTxtParserEvents, 0x082c134c - 8");

extern char tpe_vt[] __asm__("_ZTV18CNvTxtParserEvents");
template <int N> void *tpe_ref() { return tpe_vt; }
template void *tpe_ref<0>();
