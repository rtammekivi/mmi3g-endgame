/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ub_nav;
struct ub_regs;
struct ub_sprm;
struct ub_gprm;

struct ub_title {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ub_nav *nav();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual ub_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int v16(int a, int b);
};

ub_sprm *ub_sprm_of(ub_regs *r) __asm__("FUN_08205ae0");
ub_gprm *ub_gprm_of(ub_regs *r) __asm__("FUN_08205b20");
unsigned short ub_sprm_get(ub_sprm *s, int i) __asm__("FUN_082607e0");
unsigned short ub_gprm_get(ub_gprm *g, int i) __asm__("FUN_08266fe0");
void ub_gprm_set(ub_gprm *g, int i, unsigned short v) __asm__("FUN_08267000");
int ub_sprm_b00(ub_sprm *s) __asm__("FUN_08260b00");
int ub_sprm_ac0(ub_sprm *s) __asm__("FUN_08260ac0");
int ub_regs_bc0(ub_regs *r, unsigned short a) __asm__("FUN_08205bc0");
int ub_regs_be0(ub_regs *r, unsigned short a, int b) __asm__("FUN_08205be0");
int ub_regs_c00(ub_regs *r, unsigned short a, int b) __asm__("FUN_08205c00");
int ub_nav_c8e0(ub_nav *n, int a, int b) __asm__("FUN_0820c8e0");
int ub_nav_reset(ub_nav *n) __asm__("FUN_0820c9a0");
int ub_nav_e9c0(ub_nav *n, int a, int b, int c, int d) __asm__("FUN_0820e9c0");
int ub_nav_ea80(ub_nav *n, int a, int b, int c, int d) __asm__("FUN_0820ea80");
int ub_nav_caa0(ub_nav *n, int a) __asm__("FUN_0820caa0");
int ub_nav_cf00(ub_nav *n, int a) __asm__("FUN_0820cf00");
int ub_nav_d1e0(ub_nav *n) __asm__("FUN_0820d1e0");
int ub_nav_d2a0(ub_nav *n) __asm__("FUN_0820d2a0");
int ub_nav_d2c0(ub_nav *n) __asm__("FUN_0820d2c0");
int ub_nav_d2e0(ub_nav *n) __asm__("FUN_0820d2e0");
int ub_nav_d300(ub_nav *n) __asm__("FUN_0820d300");
int ub_nav_d320(ub_nav *n, int a) __asm__("FUN_0820d320");
int ub_nav_d620(ub_nav *n) __asm__("FUN_0820d620");
int ub_nav_d720(ub_nav *n) __asm__("FUN_0820d720");
int ub_nav_d820(ub_nav *n) __asm__("FUN_0820d820");
int ub_nav_d860(ub_nav *n) __asm__("FUN_0820d860");
int ub_nav_d920(ub_nav *n) __asm__("FUN_0820d920");
int ub_nav_d9e0(ub_nav *n) __asm__("FUN_0820d9e0");
int ub_nav_daa0(ub_nav *n) __asm__("FUN_0820daa0");
int ub_nav_db60(ub_nav *n) __asm__("FUN_0820db60");
int ub_nav_dbe0(ub_nav *n, int a) __asm__("FUN_0820dbe0");
int ub_nav_dca0(ub_nav *n) __asm__("FUN_0820dca0");
int ub_nav_dd60(ub_nav *n) __asm__("FUN_0820dd60");
int ub_nav_dea0(ub_nav *n) __asm__("FUN_0820dea0");
int ub_nav_e120(ub_nav *n, int a) __asm__("FUN_0820e120");
int ub_nav_e280(ub_nav *n, int a, int b) __asm__("FUN_0820e280");
int ub_nav_e540(ub_nav *n, int a) __asm__("FUN_0820e540");
int ub_nav_e780(ub_nav *n, int a) __asm__("FUN_0820e780");
int ub_nav_e960(ub_nav *n, int a) __asm__("FUN_0820e960");
int ub_nav_e940(ub_nav *n, int a) __asm__("FUN_0820e940");

struct CBase {
    ub_title *const owner;
    CBase(ub_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual ub_title *title();
    virtual void o3();
};

namespace NvmDvd {
struct IUop {
    virtual int u0(int a, int b) = 0;
    virtual int u1() = 0;
    virtual int u2(int a) = 0;
    virtual int u3(int a) = 0;
    virtual int u4(unsigned short *buf) = 0;
    virtual int u5(unsigned short *buf) = 0;
    virtual int u6(int i, unsigned short v) = 0;
    virtual int u7() = 0;
    virtual int u8() = 0;
    virtual int u9() = 0;
    virtual int u10() = 0;
    virtual int u11() = 0;
    virtual int u12(int a) = 0;
    virtual int u13() = 0;
    virtual int u14() = 0;
    virtual int u15() = 0;
    virtual int u16() = 0;
    virtual int u17() = 0;
    virtual int u18() = 0;
    virtual int u19() = 0;
    virtual int u20() = 0;
    virtual int u21(int a) = 0;
    virtual int u22() = 0;
    virtual int u23() = 0;
    virtual int u24() = 0;
    virtual int u25(unsigned short a) = 0;
    virtual int u26(int a) = 0;
    virtual int u27(int a, int b, int c) = 0;
    virtual int u28(int a) = 0;
    virtual int u29(int a) = 0;
    virtual int u30(int a) = 0;
    virtual int u31(int a, int b, int c, int d) = 0;
    virtual int u32(int a, int b, int c, int d) = 0;
    virtual int u33(int a, int b) = 0;
    virtual int u34(int a, int b) = 0;
    virtual int u35(unsigned short a, int b) = 0;
    virtual int u36(unsigned short a, int b) = 0;
    virtual int u37(int a) = 0;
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

__asm__(".set _ZTV8CUopBase, 0x082c2b28");
__asm__(".global FUN_0828d7e0\n.set FUN_0828d7e0, _ZN8CUopBaseC2EP8ub_title");
__asm__(".global FUN_0828d800\n.set FUN_0828d800, _ZN8CUopBaseC1EP8ub_title");

struct CUopBase : CUopDecoder, CBase {
    virtual ~CUopBase();
    CUopBase(ub_title *o);
    int u0(int a, int b) __asm__("FUN_0828d820");
    int u1() __asm__("FUN_0828d880");
    int u2(int a) __asm__("FUN_0828d900");
    int u3(int a) __asm__("FUN_0828d940");
    int u4(unsigned short *buf) __asm__("FUN_0828d980");
    int u5(unsigned short *buf) __asm__("FUN_0828da00");
    int u6(int i, unsigned short v) __asm__("FUN_0828da80");
    int u7() __asm__("FUN_0828dae0");
    int u8() __asm__("FUN_0828db20");
    int u9() __asm__("FUN_0828db60");
    int u10() __asm__("FUN_0828dba0");
    int u11() __asm__("FUN_0828dbe0");
    int u12(int a) __asm__("FUN_0828dc20");
    int u13() __asm__("FUN_0828dc60");
    int u14() __asm__("FUN_0828dca0");
    int u15() __asm__("FUN_0828dce0");
    int u16() __asm__("FUN_0828dd20");
    int u17() __asm__("FUN_0828dd60");
    int u18() __asm__("FUN_0828dda0");
    int u19() __asm__("FUN_0828dde0");
    int u20() __asm__("FUN_0828de20");
    int u21(int a) __asm__("FUN_0828de60");
    int u22() __asm__("FUN_0828dea0");
    int u23() __asm__("FUN_0828dee0");
    int u24() __asm__("FUN_0828df20");
    int u25(unsigned short a) __asm__("FUN_0828df60");
    int u26(int a) __asm__("FUN_0828dfa0");
    int u27(int a, int b, int c) __asm__("FUN_0828dfe0");
    int u28(int a) __asm__("FUN_0828e020");
    int u29(int a) __asm__("FUN_0828e060");
    int u30(int a) __asm__("FUN_0828e0a0");
    int u31(int a, int b, int c, int d) __asm__("FUN_0828e0e0");
    int u32(int a, int b, int c, int d) __asm__("FUN_0828e140");
    int u33(int a, int b) __asm__("FUN_0828e1a0");
    int u34(int a, int b) __asm__("FUN_0828e200");
    int u35(unsigned short a, int b) __asm__("FUN_0828e260");
    int u36(unsigned short a, int b) __asm__("FUN_0828e2a0");
    int u37(int a) __asm__("FUN_0828e2e0");
    int u38() __asm__("FUN_0828e320");
    int u39() __asm__("FUN_0828e340");
    int u40() __asm__("FUN_0828e360");
    int u41() __asm__("FUN_0828e380");
    int u42() __asm__("FUN_0828e3a0");
    int u43() __asm__("FUN_0828e3c0");
    int u44() __asm__("FUN_0828e3e0");
    int u45() __asm__("FUN_0828e400");
    int u46() __asm__("FUN_0828e420");
    int u47() __asm__("FUN_0828e440");
    int u48() __asm__("FUN_0828e460");
    int u49() __asm__("FUN_0828e480");
    int u50() __asm__("FUN_0828e4a0");
    int u51() __asm__("FUN_0828e4c0");
    int u52() __asm__("FUN_0828e4e0");
    int u53() __asm__("FUN_0828e500");
    int u54() __asm__("FUN_0828e520");
    int u55() __asm__("FUN_0828e540");
    int u56() __asm__("FUN_0828e560");
    int u57() __asm__("FUN_0828e580");
    int u58() __asm__("FUN_0828e5a0");
    int u59() __asm__("FUN_0828e5c0");
    int u60() __asm__("FUN_0828e5e0");
    int u61() __asm__("FUN_0828e600");
    int u62() __asm__("FUN_0828e620");
    int u63() __asm__("FUN_0828e640");
    int u64() __asm__("FUN_0828e660");
    int u65() __asm__("FUN_0828e680");
};

CUopBase::CUopBase(ub_title *o) : CBase(o)
{
}

int CUopBase::u0(int a, int b)
{
    int r = ub_nav_c8e0(title()->nav(), a, b);
    if (r)
        return r;
    return 0;
}

int CUopBase::u1()
{
    int r = ub_nav_reset(title()->nav());
    if (r)
        return r;
    return title()->v16(0, 0);
}

int CUopBase::u2(int a)
{
    return ub_nav_caa0(title()->nav(), a);
}

int CUopBase::u3(int a)
{
    return ub_nav_cf00(title()->nav(), a);
}

int CUopBase::u4(unsigned short *buf)
{
    for (unsigned i = 0; i < 24; i++)
        buf[i] = ub_sprm_get(ub_sprm_of(title()->regs()), i);
    return 0;
}

int CUopBase::u5(unsigned short *buf)
{
    for (unsigned i = 0; i < 16; i++)
        buf[i] = ub_gprm_get(ub_gprm_of(title()->regs()), i);
    return 0;
}

int CUopBase::u6(int i, unsigned short v)
{
    ub_gprm_set(ub_gprm_of(title()->regs()), i, v);
    return 0;
}

int CUopBase::u7()
{
    return ub_nav_d1e0(title()->nav());
}

int CUopBase::u8()
{
    return ub_nav_d2a0(title()->nav());
}

int CUopBase::u9()
{
    return ub_nav_d2c0(title()->nav());
}

int CUopBase::u10()
{
    return ub_nav_d2e0(title()->nav());
}

int CUopBase::u11()
{
    return ub_nav_d300(title()->nav());
}

int CUopBase::u12(int a)
{
    return ub_nav_d320(title()->nav(), a);
}

int CUopBase::u13()
{
    return ub_nav_d620(title()->nav());
}

int CUopBase::u14()
{
    return ub_nav_d720(title()->nav());
}

int CUopBase::u15()
{
    return ub_nav_d820(title()->nav());
}

int CUopBase::u16()
{
    return ub_nav_d860(title()->nav());
}

int CUopBase::u17()
{
    return ub_nav_d920(title()->nav());
}

int CUopBase::u18()
{
    return ub_nav_d9e0(title()->nav());
}

int CUopBase::u19()
{
    return ub_nav_daa0(title()->nav());
}

int CUopBase::u20()
{
    return ub_nav_db60(title()->nav());
}

int CUopBase::u21(int a)
{
    return ub_nav_dbe0(title()->nav(), a);
}

int CUopBase::u22()
{
    return ub_nav_dca0(title()->nav());
}

int CUopBase::u23()
{
    return ub_nav_dd60(title()->nav());
}

int CUopBase::u24()
{
    return ub_nav_dea0(title()->nav());
}

int CUopBase::u25(unsigned short a)
{
    return ub_regs_bc0(title()->regs(), a);
}

int CUopBase::u26(int a)
{
    return ub_nav_e120(title()->nav(), a);
}

int CUopBase::u27(int a, int b, int c)
{
    return ub_nav_e280(title()->nav(), a, b);
}

int CUopBase::u28(int a)
{
    return ub_nav_e540(title()->nav(), a);
}

int CUopBase::u29(int a)
{
    return ub_nav_e780(title()->nav(), a);
}

int CUopBase::u30(int a)
{
    return ub_nav_e960(title()->nav(), a);
}

int CUopBase::u31(int a, int b, int c, int d)
{
    return ub_nav_e9c0(title()->nav(), a, b, c, d);
}

int CUopBase::u32(int a, int b, int c, int d)
{
    return ub_nav_ea80(title()->nav(), a, b, c, d);
}

int CUopBase::u33(int a, int b)
{
    int x = ub_sprm_b00(ub_sprm_of(title()->regs()));
    return u27(a, x, b);
}

int CUopBase::u34(int a, int b)
{
    int x = ub_sprm_ac0(ub_sprm_of(title()->regs()));
    return u27(x, a, b);
}

int CUopBase::u35(unsigned short a, int b)
{
    return ub_regs_be0(title()->regs(), a, b);
}

int CUopBase::u36(unsigned short a, int b)
{
    return ub_regs_c00(title()->regs(), a, b);
}

int CUopBase::u37(int a)
{
    return ub_nav_e940(title()->nav(), a);
}

int CUopBase::u38()
{
    return 0x80000028;
}

int CUopBase::u39()
{
    return 0x80000028;
}

int CUopBase::u40()
{
    return 0x80000028;
}

int CUopBase::u41()
{
    return 0x80000028;
}

int CUopBase::u42()
{
    return 0x80000028;
}

int CUopBase::u43()
{
    return 0x80000028;
}

int CUopBase::u44()
{
    return 0x80000028;
}

int CUopBase::u45()
{
    return 0x80000028;
}

int CUopBase::u46()
{
    return 0x80000028;
}

int CUopBase::u47()
{
    return 0x80000028;
}

int CUopBase::u48()
{
    return 0x80000028;
}

int CUopBase::u49()
{
    return 0x80000028;
}

int CUopBase::u50()
{
    return 0x80000028;
}

int CUopBase::u51()
{
    return 0x80000028;
}

int CUopBase::u52()
{
    return 0x80000028;
}

int CUopBase::u53()
{
    return 0x80000028;
}

int CUopBase::u54()
{
    return 0x80000028;
}

int CUopBase::u55()
{
    return 0x80000028;
}

int CUopBase::u56()
{
    return 0x80000028;
}

int CUopBase::u57()
{
    return 0x80000028;
}

int CUopBase::u58()
{
    return 0x80000028;
}

int CUopBase::u59()
{
    return 0x80000028;
}

int CUopBase::u60()
{
    return 0x80000028;
}

int CUopBase::u61()
{
    return 0x80000028;
}

int CUopBase::u62()
{
    return 0x80000028;
}

int CUopBase::u63()
{
    return 0x80000028;
}

int CUopBase::u64()
{
    return 0x80000028;
}

int CUopBase::u65()
{
    return 0x80000028;
}
