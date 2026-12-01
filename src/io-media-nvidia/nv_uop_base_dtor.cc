/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN8CUopBaseD1Ev,_ZThn4_N8CUopBaseD1Ev,_ZN8CUopBaseD0Ev,_ZThn4_N8CUopBaseD0Ev */
/* asmtree-syms: _ZdlPv=0x08045420 */
inline void *operator new(unsigned int, void *p) throw() { return p; }

__asm__(".set _ZTVN6NvmDvd4IUopE, 0x082b2d88");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".global FUN_0828e6a0\n.set FUN_0828e6a0, _ZN8CUopBaseD1Ev");
__asm__(".global FUN_0828e6c0\n.set FUN_0828e6c0, _ZThn4_N8CUopBaseD1Ev");
__asm__(".global FUN_0828e6e0\n.set FUN_0828e6e0, _ZN8CUopBaseD0Ev");
__asm__(".global FUN_0828e700\n.set FUN_0828e700, _ZThn4_N8CUopBaseD0Ev");

struct CBase {
    void *const owner;
    CBase(void *o) : owner(o) {}
    virtual ~CBase() {}
    virtual void *title();
    virtual void o3();
};

namespace NvmDvd {
struct IUop {
    virtual int u0() = 0;
    virtual int u1() = 0;
    virtual int u2() = 0;
    virtual int u3() = 0;
    virtual int u4() = 0;
    virtual int u5() = 0;
    virtual int u6() = 0;
    virtual int u7() = 0;
    virtual int u8() = 0;
    virtual int u9() = 0;
    virtual int u10() = 0;
    virtual int u11() = 0;
    virtual int u12() = 0;
    virtual int u13() = 0;
    virtual int u14() = 0;
    virtual int u15() = 0;
    virtual int u16() = 0;
    virtual int u17() = 0;
    virtual int u18() = 0;
    virtual int u19() = 0;
    virtual int u20() = 0;
    virtual int u21() = 0;
    virtual int u22() = 0;
    virtual int u23() = 0;
    virtual int u24() = 0;
    virtual int u25() = 0;
    virtual int u26() = 0;
    virtual int u27() = 0;
    virtual int u28() = 0;
    virtual int u29() = 0;
    virtual int u30() = 0;
    virtual int u31() = 0;
    virtual int u32() = 0;
    virtual int u33() = 0;
    virtual int u34() = 0;
    virtual int u35() = 0;
    virtual int u36() = 0;
    virtual int u37() = 0;
    virtual int u38() = 0;
    virtual int u39() = 0;
    virtual int u40() = 0;
    virtual int u41() = 0;
    virtual int u42() = 0;
    virtual int u43() = 0;
    virtual int u44() = 0;
    virtual int u45() = 0;
    virtual int u46() = 0;
    virtual int u47() = 0;
    virtual int u48() = 0;
    virtual int u49() = 0;
    virtual int u50() = 0;
    virtual int u51() = 0;
    virtual int u52() = 0;
    virtual int u53() = 0;
    virtual int u54() = 0;
    virtual int u55() = 0;
    virtual int u56() = 0;
    virtual int u57() = 0;
    virtual int u58() = 0;
    virtual int u59() = 0;
    virtual int u60() = 0;
    virtual int u61() = 0;
    virtual int u62() = 0;
    virtual int u63() = 0;
    virtual int u64() = 0;
    virtual int u65() = 0;
    virtual ~IUop() {}
};
}

struct CUopDecoder : NvmDvd::IUop {
    virtual int Call(void *m);
};

struct CUopBase : CUopDecoder, CBase {
    CUopBase(void *o) : CBase(o) {}
    int u0() { return 0; }
    int u1() { return 0; }
    int u2() { return 0; }
    int u3() { return 0; }
    int u4() { return 0; }
    int u5() { return 0; }
    int u6() { return 0; }
    int u7() { return 0; }
    int u8() { return 0; }
    int u9() { return 0; }
    int u10() { return 0; }
    int u11() { return 0; }
    int u12() { return 0; }
    int u13() { return 0; }
    int u14() { return 0; }
    int u15() { return 0; }
    int u16() { return 0; }
    int u17() { return 0; }
    int u18() { return 0; }
    int u19() { return 0; }
    int u20() { return 0; }
    int u21() { return 0; }
    int u22() { return 0; }
    int u23() { return 0; }
    int u24() { return 0; }
    int u25() { return 0; }
    int u26() { return 0; }
    int u27() { return 0; }
    int u28() { return 0; }
    int u29() { return 0; }
    int u30() { return 0; }
    int u31() { return 0; }
    int u32() { return 0; }
    int u33() { return 0; }
    int u34() { return 0; }
    int u35() { return 0; }
    int u36() { return 0; }
    int u37() { return 0; }
    int u38() { return 0; }
    int u39() { return 0; }
    int u40() { return 0; }
    int u41() { return 0; }
    int u42() { return 0; }
    int u43() { return 0; }
    int u44() { return 0; }
    int u45() { return 0; }
    int u46() { return 0; }
    int u47() { return 0; }
    int u48() { return 0; }
    int u49() { return 0; }
    int u50() { return 0; }
    int u51() { return 0; }
    int u52() { return 0; }
    int u53() { return 0; }
    int u54() { return 0; }
    int u55() { return 0; }
    int u56() { return 0; }
    int u57() { return 0; }
    int u58() { return 0; }
    int u59() { return 0; }
    int u60() { return 0; }
    int u61() { return 0; }
    int u62() { return 0; }
    int u63() { return 0; }
    int u64() { return 0; }
    int u65() { return 0; }
};

template <int N> void ub_mk(void *p) { new (p) CUopBase(0); }
template void ub_mk<0>(void *);
