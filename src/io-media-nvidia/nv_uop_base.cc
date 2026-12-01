/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "nv_uop_base.h"

struct ub_sprm;
struct ub_gprm;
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
int ub_nav_c8e0(ub_media *n, ub_conf *a, int b) __asm__("FUN_0820c8e0");
int ub_nav_reset(ub_media *n) __asm__("FUN_0820c9a0");
int ub_nav_e9c0(ub_media *n, int a, int b, int c, int d) __asm__("FUN_0820e9c0");
int ub_nav_ea80(ub_media *n, int a, int b, int c, int d) __asm__("FUN_0820ea80");
int ub_nav_caa0(ub_media *n, int a) __asm__("FUN_0820caa0");
int ub_nav_cf00(ub_media *n, int a) __asm__("FUN_0820cf00");
int ub_nav_d1e0(ub_media *n) __asm__("FUN_0820d1e0");
int ub_nav_d2a0(ub_media *n) __asm__("FUN_0820d2a0");
int ub_nav_d2c0(ub_media *n) __asm__("FUN_0820d2c0");
int ub_nav_d2e0(ub_media *n) __asm__("FUN_0820d2e0");
int ub_nav_d300(ub_media *n) __asm__("FUN_0820d300");
int ub_nav_d320(ub_media *n, int a) __asm__("FUN_0820d320");
int ub_nav_d620(ub_media *n) __asm__("FUN_0820d620");
int ub_nav_d720(ub_media *n) __asm__("FUN_0820d720");
int ub_nav_d820(ub_media *n) __asm__("FUN_0820d820");
int ub_nav_d860(ub_media *n) __asm__("FUN_0820d860");
int ub_nav_d920(ub_media *n) __asm__("FUN_0820d920");
int ub_nav_d9e0(ub_media *n) __asm__("FUN_0820d9e0");
int ub_nav_daa0(ub_media *n) __asm__("FUN_0820daa0");
int ub_nav_db60(ub_media *n) __asm__("FUN_0820db60");
int ub_nav_dbe0(ub_media *n, int a) __asm__("FUN_0820dbe0");
int ub_nav_dca0(ub_media *n) __asm__("FUN_0820dca0");
int ub_nav_dd60(ub_media *n) __asm__("FUN_0820dd60");
int ub_nav_dea0(ub_media *n) __asm__("FUN_0820dea0");
int ub_nav_e120(ub_media *n, int a) __asm__("FUN_0820e120");
int ub_nav_e280(ub_media *n, int a, int b) __asm__("FUN_0820e280");
int ub_nav_e540(ub_media *n, int a) __asm__("FUN_0820e540");
int ub_nav_e780(ub_media *n, int a) __asm__("FUN_0820e780");
int ub_nav_e960(ub_media *n, int a) __asm__("FUN_0820e960");
int ub_nav_e940(ub_media *n, int a) __asm__("FUN_0820e940");

__asm__(".set _ZTV8CUopBase, 0x082c2b28");
__asm__(".global FUN_0828d7e0\n.set FUN_0828d7e0, _ZN8CUopBaseC2EP8ub_title");
__asm__(".global FUN_0828d800\n.set FUN_0828d800, _ZN8CUopBaseC1EP8ub_title");

CUopBase::CUopBase(ub_title *o) : CBase(o)
{
}

int CUopBase::u0(ub_conf *a, int b)
{
    int r = ub_nav_c8e0(title()->nav(), a, b);
    if (r)
        return r;
    return 0;
}

int CUopBase::u1(int a)
{
    int r = ub_nav_reset(title()->nav());
    if (r)
        return r;
    return title()->v16(0, 0);
}

int CUopBase::u2(int a, int b)
{
    return ub_nav_caa0(title()->nav(), a);
}

int CUopBase::u3(int a, int b)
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

int CUopBase::u7(int a)
{
    return ub_nav_d1e0(title()->nav());
}

int CUopBase::u8(int a)
{
    return ub_nav_d2a0(title()->nav());
}

int CUopBase::u9(int a)
{
    return ub_nav_d2c0(title()->nav());
}

int CUopBase::u10(int a)
{
    return ub_nav_d2e0(title()->nav());
}

int CUopBase::u11(int a)
{
    return ub_nav_d300(title()->nav());
}

int CUopBase::u12(int a, int b)
{
    return ub_nav_d320(title()->nav(), a);
}

int CUopBase::u13(int a)
{
    return ub_nav_d620(title()->nav());
}

int CUopBase::u14(int a)
{
    return ub_nav_d720(title()->nav());
}

int CUopBase::u15(int a)
{
    return ub_nav_d820(title()->nav());
}

int CUopBase::u16(int a)
{
    return ub_nav_d860(title()->nav());
}

int CUopBase::u17(int a)
{
    return ub_nav_d920(title()->nav());
}

int CUopBase::u18(int a)
{
    return ub_nav_d9e0(title()->nav());
}

int CUopBase::u19(int a)
{
    return ub_nav_daa0(title()->nav());
}

int CUopBase::u20(int a)
{
    return ub_nav_db60(title()->nav());
}

int CUopBase::u21(int a, int b)
{
    return ub_nav_dbe0(title()->nav(), a);
}

int CUopBase::u22(int a)
{
    return ub_nav_dca0(title()->nav());
}

int CUopBase::u23(int a)
{
    return ub_nav_dd60(title()->nav());
}

int CUopBase::u24(int a)
{
    return ub_nav_dea0(title()->nav());
}

int CUopBase::u25(unsigned short a, int b)
{
    return ub_regs_bc0(title()->regs(), a);
}

int CUopBase::u26(int a, int b)
{
    return ub_nav_e120(title()->nav(), a);
}

int CUopBase::u27(int a, int b, int c)
{
    return ub_nav_e280(title()->nav(), a, b);
}

int CUopBase::u28(int a, int b)
{
    return ub_nav_e540(title()->nav(), a);
}

int CUopBase::u29(int a, int b)
{
    return ub_nav_e780(title()->nav(), a);
}

int CUopBase::u30(int a, int b)
{
    return ub_nav_e960(title()->nav(), a);
}

int CUopBase::u31(int a, int b, int c, int d, int e)
{
    return ub_nav_e9c0(title()->nav(), a, b, c, d);
}

int CUopBase::u32(int a, int b, int c, int d, int e)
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

int CUopBase::u35(unsigned short a, int b, int c)
{
    return ub_regs_be0(title()->regs(), a, b);
}

int CUopBase::u36(unsigned short a, int b, int c)
{
    return ub_regs_c00(title()->regs(), a, b);
}

int CUopBase::u37(int a)
{
    return ub_nav_e940(title()->nav(), a);
}

int CUopBase::u38(int a)
{
    return 0x80000028;
}

int CUopBase::u39(int a, int b)
{
    return 0x80000028;
}

int CUopBase::u40(int a, int b)
{
    return 0x80000028;
}

int CUopBase::u41(int a)
{
    return 0x80000028;
}

int CUopBase::u42(int a)
{
    return 0x80000028;
}

int CUopBase::u43(int a)
{
    return 0x80000028;
}

int CUopBase::u44(int a)
{
    return 0x80000028;
}

int CUopBase::u45(unsigned short a)
{
    return 0x80000028;
}

int CUopBase::u46(int a)
{
    return 0x80000028;
}

int CUopBase::u47(int a, int b, int c, int d)
{
    return 0x80000028;
}

int CUopBase::u48(int a, int b, int c, int d)
{
    return 0x80000028;
}

int CUopBase::u49()
{
    return 0x80000028;
}

int CUopBase::u50(int a)
{
    return 0x80000028;
}

int CUopBase::u51(int a, int b)
{
    return 0x80000028;
}

int CUopBase::u52(int a, int b)
{
    return 0x80000028;
}

int CUopBase::u53(int a)
{
    return 0x80000028;
}

int CUopBase::u54(int a)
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

int CUopBase::u61(int a)
{
    return 0x80000028;
}

int CUopBase::u62(unsigned short a)
{
    return 0x80000028;
}

int CUopBase::u63(int a)
{
    return 0x80000028;
}

int CUopBase::u64(int a, int b)
{
    return 0x80000028;
}

int CUopBase::u65(int a, int b)
{
    return 0x80000028;
}
