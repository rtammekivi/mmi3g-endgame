/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "nv_uop_base.h"

int uv_mode(void *p) __asm__("FUN_08205e00");
int uv_flags(void *p) __asm__("FUN_082010c0");
int uv_flags2(void *p, int a) __asm__("FUN_08201100");
struct uv_name {
    char d[28];
    uv_name(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7uv_nameC1EPKci, FUN_0825a900");
int uv_set_vts(ub_regs *r, const char *dir) __asm__("FUN_082069a0");
int uv_disc_ede0(void *d) __asm__("FUN_081fede0");
int uv_824b720(int x, int n) __asm__("FUN_0824b720");
int uv_disc_ee40(void *d) __asm__("FUN_081fee40");
int uv_disc_ee00(void *d) __asm__("FUN_081fee00");
int uv_nav_d1e0(ub_media *n) __asm__("FUN_0820d1e0");
int uv_regs_6140(ub_regs *r) __asm__("FUN_08206140");
int uv_regs_5c20(ub_regs *r, int a) __asm__("FUN_08205c20");
int uv_regs_5c60(ub_regs *r, unsigned short a) __asm__("FUN_08205c60");
int uv_nav_eb60(ub_media *n, int a) __asm__("FUN_0820eb60");
int uv_nav_ec00(ub_media *n, int a, int b) __asm__("FUN_0820ec00");
int uv_nav_ece0(ub_media *n, int a, int b) __asm__("FUN_0820ece0");
int uv_nav_ede0(ub_media *n, int a) __asm__("FUN_0820ede0");
int uv_nav_ee60(ub_media *n, int a) __asm__("FUN_0820ee60");
int uv_nav_ee80(ub_media *n, int a) __asm__("FUN_0820ee80");
int uv_nav_efa0(ub_media *n, int a) __asm__("FUN_0820efa0");
extern const char uv_video_ts[] __asm__("s_082c2aec");
extern const char uv_empty[] __asm__("s_082c2af8");

static inline bool NV_FAILED(int r) { return r < 0; }

struct ub_conf {
    char x0[100];
    int f100;
};

__asm__(".set _ZTV9CUopVideo, 0x082c27c8");
__asm__(".set _ZTT9CUopVideo, 0x082c2ae0");
__asm__(".set _ZN8CUopBaseC2EP8ub_title, FUN_0828d7e0");
__asm__(".global FUN_0828b320\n.set FUN_0828b320, _ZN9CUopVideoC2EP8ub_title");
__asm__(".global FUN_0828b340\n.set FUN_0828b340, _ZN9CUopVideoC1EP8ub_title");
__asm__(".global FUN_0828d1a0\n.set FUN_0828d1a0, _ZTv0_n12_N9CUopVideo2u0EP7ub_confi");
__asm__(".global FUN_0828d1c0\n.set FUN_0828d1c0, _ZTv0_n16_N9CUopVideo2u1Ei");
__asm__(".global FUN_0828d1e0\n.set FUN_0828d1e0, _ZTv0_n20_N9CUopVideo2u2Eii");
__asm__(".global FUN_0828d200\n.set FUN_0828d200, _ZTv0_n24_N9CUopVideo2u3Eii");
__asm__(".global FUN_0828d220\n.set FUN_0828d220, _ZTv0_n40_N9CUopVideo2u7Ei");
__asm__(".global FUN_0828d240\n.set FUN_0828d240, _ZTv0_n44_N9CUopVideo2u8Ei");
__asm__(".global FUN_0828d260\n.set FUN_0828d260, _ZTv0_n48_N9CUopVideo2u9Ei");
__asm__(".global FUN_0828d280\n.set FUN_0828d280, _ZTv0_n52_N9CUopVideo3u10Ei");
__asm__(".global FUN_0828d2a0\n.set FUN_0828d2a0, _ZTv0_n56_N9CUopVideo3u11Ei");
__asm__(".global FUN_0828d2c0\n.set FUN_0828d2c0, _ZTv0_n60_N9CUopVideo3u12Eii");
__asm__(".global FUN_0828d2e0\n.set FUN_0828d2e0, _ZTv0_n64_N9CUopVideo3u13Ei");
__asm__(".global FUN_0828d300\n.set FUN_0828d300, _ZTv0_n68_N9CUopVideo3u14Ei");
__asm__(".global FUN_0828d320\n.set FUN_0828d320, _ZTv0_n72_N9CUopVideo3u15Ei");
__asm__(".global FUN_0828d340\n.set FUN_0828d340, _ZTv0_n76_N9CUopVideo3u16Ei");
__asm__(".global FUN_0828d360\n.set FUN_0828d360, _ZTv0_n80_N9CUopVideo3u17Ei");
__asm__(".global FUN_0828d380\n.set FUN_0828d380, _ZTv0_n84_N9CUopVideo3u18Ei");
__asm__(".global FUN_0828d3a0\n.set FUN_0828d3a0, _ZTv0_n88_N9CUopVideo3u19Ei");
__asm__(".global FUN_0828d3c0\n.set FUN_0828d3c0, _ZTv0_n92_N9CUopVideo3u20Ei");
__asm__(".global FUN_0828d3e0\n.set FUN_0828d3e0, _ZTv0_n96_N9CUopVideo3u21Eii");
__asm__(".global FUN_0828d400\n.set FUN_0828d400, _ZTv0_n100_N9CUopVideo3u22Ei");
__asm__(".global FUN_0828d420\n.set FUN_0828d420, _ZTv0_n104_N9CUopVideo3u23Ei");
__asm__(".global FUN_0828d440\n.set FUN_0828d440, _ZTv0_n108_N9CUopVideo3u24Ei");
__asm__(".global FUN_0828d460\n.set FUN_0828d460, _ZTv0_n112_N9CUopVideo3u25Eti");
__asm__(".global FUN_0828d480\n.set FUN_0828d480, _ZTv0_n116_N9CUopVideo3u26Eii");
__asm__(".global FUN_0828d4a0\n.set FUN_0828d4a0, _ZTv0_n120_N9CUopVideo3u27Eiii");
__asm__(".global FUN_0828d4c0\n.set FUN_0828d4c0, _ZTv0_n124_N9CUopVideo3u28Eii");
__asm__(".global FUN_0828d4e0\n.set FUN_0828d4e0, _ZTv0_n128_N9CUopVideo3u29Eii");
__asm__(".global FUN_0828d500\n.set FUN_0828d500, _ZTv0_n132_N9CUopVideo3u30Eii");
__asm__(".global FUN_0828d520\n.set FUN_0828d520, _ZTv0_n136_N9CUopVideo3u31Eiiiii");
__asm__(".global FUN_0828d560\n.set FUN_0828d560, _ZTv0_n140_N9CUopVideo3u32Eiiiii");
__asm__(".global FUN_0828d5a0\n.set FUN_0828d5a0, _ZTv0_n144_N9CUopVideo3u33Eii");
__asm__(".global FUN_0828d5c0\n.set FUN_0828d5c0, _ZTv0_n148_N9CUopVideo3u34Eii");
__asm__(".global FUN_0828d5e0\n.set FUN_0828d5e0, _ZTv0_n152_N9CUopVideo3u35Etii");
__asm__(".global FUN_0828d600\n.set FUN_0828d600, _ZTv0_n156_N9CUopVideo3u36Etii");
__asm__(".global FUN_0828d620\n.set FUN_0828d620, _ZTv0_n164_N9CUopVideo3u38Ei");
__asm__(".global FUN_0828d640\n.set FUN_0828d640, _ZTv0_n168_N9CUopVideo3u39Eii");
__asm__(".global FUN_0828d660\n.set FUN_0828d660, _ZTv0_n172_N9CUopVideo3u40Eii");
__asm__(".global FUN_0828d680\n.set FUN_0828d680, _ZTv0_n176_N9CUopVideo3u41Ei");
__asm__(".global FUN_0828d6a0\n.set FUN_0828d6a0, _ZTv0_n180_N9CUopVideo3u42Ei");
__asm__(".global FUN_0828d6c0\n.set FUN_0828d6c0, _ZTv0_n184_N9CUopVideo3u43Ei");
__asm__(".global FUN_0828d6e0\n.set FUN_0828d6e0, _ZTv0_n188_N9CUopVideo3u44Ei");
__asm__(".global FUN_0828d700\n.set FUN_0828d700, _ZTv0_n192_N9CUopVideo3u45Et");
__asm__(".global FUN_0828d720\n.set FUN_0828d720, _ZTv0_n196_N9CUopVideo3u46Ei");
__asm__(".global FUN_0828d740\n.set FUN_0828d740, _ZTv0_n200_N9CUopVideo3u47Eiiii");
__asm__(".global FUN_0828d780\n.set FUN_0828d780, _ZTv0_n204_N9CUopVideo3u48Eiiii");
__asm__(".global FUN_0828d7c0\n.set FUN_0828d7c0, _ZTv0_n208_N9CUopVideo3u49Ev");

struct CUopVideo : virtual CUopBase {
    virtual ~CUopVideo();
    CUopVideo(ub_title *o);
    int u0(ub_conf *a, int b) __asm__("FUN_0828b380");
    int u1(int a) __asm__("FUN_0828b5c0");
    int u2(int a, int b) __asm__("FUN_0828b640");
    int u3(int a, int b) __asm__("FUN_0828b6c0");
    int u7(int a) __asm__("FUN_0828b720");
    int u8(int a) __asm__("FUN_0828b7c0");
    int u9(int a) __asm__("FUN_0828b840");
    int u10(int a) __asm__("FUN_0828b8c0");
    int u11(int a) __asm__("FUN_0828b940");
    int u12(int a, int b) __asm__("FUN_0828b9c0");
    int u13(int a) __asm__("FUN_0828baa0");
    int u14(int a) __asm__("FUN_0828bb20");
    int u15(int a) __asm__("FUN_0828bba0");
    int u16(int a) __asm__("FUN_0828bc20");
    int u17(int a) __asm__("FUN_0828bca0");
    int u18(int a) __asm__("FUN_0828bd20");
    int u19(int a) __asm__("FUN_0828bda0");
    int u20(int a) __asm__("FUN_0828be20");
    int u21(int a, int b) __asm__("FUN_0828bea0");
    int u22(int a) __asm__("FUN_0828bf40");
    int u23(int a) __asm__("FUN_0828bfc0");
    int u24(int a) __asm__("FUN_0828c040");
    int u25(unsigned short a, int b) __asm__("FUN_0828c0a0");
    int u26(int a, int b) __asm__("FUN_0828c100");
    int u27(int a, int b, int c) __asm__("FUN_0828c1a0");
    int u28(int a, int b) __asm__("FUN_0828c240");
    int u29(int a, int b) __asm__("FUN_0828c2e0");
    int u30(int a, int b) __asm__("FUN_0828c380");
    int u31(int a, int b, int c, int d, int e) __asm__("FUN_0828c420");
    int u32(int a, int b, int c, int d, int e) __asm__("FUN_0828c4c0");
    int u33(int a, int b) __asm__("FUN_0828c560");
    int u34(int a, int b) __asm__("FUN_0828c600");
    int u35(unsigned short a, int b, int c) __asm__("FUN_0828c6a0");
    int u36(unsigned short a, int b, int c) __asm__("FUN_0828c700");
    int u38(int a) __asm__("FUN_0828c760");
    int u39(int a, int b) __asm__("FUN_0828c800");
    int u40(int a, int b) __asm__("FUN_0828c8c0");
    int u41(int a) __asm__("FUN_0828c980");
    int u42(int a) __asm__("FUN_0828ca40");
    int u43(int a) __asm__("FUN_0828cb00");
    int u44(int a) __asm__("FUN_0828cbc0");
    int u45(unsigned short a) __asm__("FUN_0828cc40");
    int u46(int a) __asm__("FUN_0828ccc0");
    int u47(int a, int b, int c, int d) __asm__("FUN_0828cd60");
    int u48(int a, int b, int c, int d) __asm__("FUN_0828cdc0");
    int u49() __asm__("FUN_0828ce20");
    bool is(int m) __asm__("FUN_0828ce80");
    bool any(int a, int b) __asm__("FUN_0828cee0");
    bool any(int a, int b, int c) __asm__("FUN_0828cf40");
    bool any(int a, int b, int c, int d) __asm__("FUN_0828cfa0");
    bool ok(int m) __asm__("FUN_0828d000");
    bool ok(int a, int m) __asm__("FUN_0828d060");
    int mask(int x) __asm__("FUN_0828d0c0");
};

CUopVideo::CUopVideo(ub_title *o) : CUopBase(o)
{
}

int CUopVideo::u0(ub_conf *const a, int b)
{
    int n;
    const char *dir = uv_video_ts;
    int r = title()->media()->v40(uv_name(dir, 0).str(), &n);
    if (NV_FAILED(r)) {
        dir = uv_empty;
        r = title()->media()->v40(uv_name(dir, 0).str(), &n);
        if (NV_FAILED(r))
            return r;
    }
    uv_set_vts(title()->regs(), dir);
    uv_824b720(uv_disc_ede0(title()->disc()), 5);
    r = uv_disc_ee40(title()->disc());
    if (r)
        return r;
    uv_disc_ee00(title()->disc());
    if (a->f100)
        return title()->nav()->v28();
    return uv_nav_d1e0(title()->nav());
}

int CUopVideo::u1(int a)
{
    int r = uv_nav_d1e0(title()->nav());
    if (r)
        return r;
    return CUopBase::u1(a);
}

int CUopVideo::u2(int a, int b)
{
    if (any(3, 4, 5) || is(1))
        return CUopBase::u2(a, b);
    return 0x8000002a;
}

int CUopVideo::u3(int a, int b)
{
    if (__builtin_expect(!(any(3, 4, 5, 1)), 0))
        return 0x8000002a;
    return CUopBase::u3(a, b);
}

int CUopVideo::u7(int a)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(8), 1))
            return CUopBase::u7(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u8(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(16), 1))
            return CUopBase::u8(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u9(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(64), 1))
            return CUopBase::u9(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u10(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(64), 1))
            return CUopBase::u10(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u11(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x80), 1))
            return CUopBase::u11(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u12(int a, int b)
{
    int m = 0;
    if (a != 0x10000) {
        if (a < 0)
            m = 0x200;
        else if (a > 0)
            m = 0x100;
        else
            m = 0x80000;
    }
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(m), 1))
            return CUopBase::u12(a, b);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u13(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x100), 1))
            return CUopBase::u13(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u14(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x200), 1))
            return CUopBase::u14(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u15(int a)
{
    if (__builtin_expect(any(3, 4), 1)) {
        if (__builtin_expect(ok(0x10000), 1))
            return CUopBase::u15(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u16(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x20000), 1))
            return CUopBase::u16(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u17(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x20000), 1))
            return CUopBase::u17(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u18(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x20000), 1))
            return CUopBase::u18(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u19(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x20000), 1))
            return CUopBase::u19(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u20(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x20000), 1))
            return CUopBase::u20(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u21(int a, int b)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x20000), 1))
            return CUopBase::u21(a, b);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u22(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x40000), 1))
            return CUopBase::u22(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u23(int a)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x80000), 1))
            return CUopBase::u23(a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u24(int a)
{
    if (__builtin_expect(!(any(3, 4, 5)), 0))
        return 0x8000002a;
    return CUopBase::u24(a);
}

int CUopVideo::u25(unsigned short a, int b)
{
    if (__builtin_expect(!(is(1)), 0))
        return 0x8000002a;
    return CUopBase::u25(a, b);
}

int CUopVideo::u26(int a, int b)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(0x100000), 1))
            return CUopBase::u26(a, b);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u27(int a, int b, int c)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(0x200000), 1))
            return CUopBase::u27(a, b, c);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u28(int a, int b)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(0x400000), 1))
            return CUopBase::u28(a, b);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u29(int a, int b)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(0x1000000), 1))
            return CUopBase::u29(a, b);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u30(int a, int b)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x20000), 1))
            return CUopBase::u30(a, b);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u31(int a, int b, int c, int d, int e)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x20000), 1))
            return CUopBase::u31(a, b, c, d, e);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u32(int a, int b, int c, int d, int e)
{
    if (__builtin_expect(any(3, 4, 5), 1)) {
        if (__builtin_expect(ok(0x20000), 1))
            return CUopBase::u32(a, b, c, d, e);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u33(int a, int b)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(0x200000), 1))
            return CUopBase::u33(a, b);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u34(int a, int b)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(0x200000), 1))
            return CUopBase::u34(a, b);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u35(unsigned short a, int b, int c)
{
    if (__builtin_expect(!(is(1)), 0))
        return 0x8000002a;
    return CUopBase::u35(a, b, c);
}

int CUopVideo::u36(unsigned short a, int b, int c)
{
    if (__builtin_expect(!(is(1)), 0))
        return 0x8000002a;
    return CUopBase::u36(a, b, c);
}

int CUopVideo::u38(int a)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(4), 1))
            return uv_nav_eb60(title()->nav(), a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u39(int a, int b)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(a, 2), 1))
            return uv_nav_ec00(title()->nav(), a, b);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u40(int a, int b)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(a, 1), 1))
            return uv_nav_ece0(title()->nav(), a, b);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u41(int a)
{
    if (__builtin_expect(is(5), 1)) {
        if (__builtin_expect(ok(uv_regs_6140(title()->regs()), 33), 1))
            return uv_nav_ede0(title()->nav(), a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u42(int a)
{
    if (__builtin_expect(is(5), 1)) {
        if (__builtin_expect(ok(uv_regs_6140(title()->regs()), 34), 1))
            return uv_nav_ee60(title()->nav(), a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u43(int a)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(mask(a)), 1))
            return uv_nav_ee80(title()->nav(), a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u44(int a)
{
    if (__builtin_expect(!(is(1)), 0))
        return 0x8000002a;
    return uv_regs_5c20(title()->regs(), a);
}

int CUopVideo::u45(unsigned short a)
{
    if (__builtin_expect(!(is(1)), 0))
        return 0x8000002a;
    return uv_regs_5c60(title()->regs(), a);
}

int CUopVideo::u46(int a)
{
    if (__builtin_expect(any(3, 4, 5, 1), 1)) {
        if (__builtin_expect(ok(0x800000), 1))
            return uv_nav_efa0(title()->nav(), a);
        return 0x80000029;
    }
    return 0x8000002a;
}

int CUopVideo::u47(int a, int b, int c, int d)
{
    if (__builtin_expect(!(any(3, 4, 5, 1)), 0))
        return 0x8000002a;
    if (ok(a, 2))
        return 0x8000000c;
    return 0x80000029;
}

int CUopVideo::u48(int a, int b, int c, int d)
{
    if (__builtin_expect(!(any(3, 4, 5, 1)), 0))
        return 0x8000002a;
    if (ok(a, 1))
        return 0x8000000c;
    return 0x80000029;
}

int CUopVideo::u49()
{
    if (__builtin_expect(!is(1), 0))
        return 0x8000002a;
    return title()->nav()->v28();
}

bool CUopVideo::is(int m)
{
    return uv_mode(info()->v11()) == m;
}

bool CUopVideo::any(int a, int b)
{
    bool r = false;
    if (is(a) || is(b))
        r = true;
    return r;
}

bool CUopVideo::any(int a, int b, int c)
{
    bool r = false;
    if (any(a, b) || is(c))
        r = true;
    return r;
}

bool CUopVideo::any(int a, int b, int c, int d)
{
    bool r = false;
    if (any(a, b) || any(c, d))
        r = true;
    return r;
}

bool CUopVideo::ok(int m)
{
    return (uv_flags(info()->v7()) & m) == 0;
}

bool CUopVideo::ok(int a, int m)
{
    return (uv_flags2(info()->v7(), a) & m) == 0;
}

int CUopVideo::mask(int x)
{
    switch (x) {
    case 2:
        return 0x400;
    case 3:
        return 0x800;
    case 5:
        return 0x2000;
    case 6:
        return 0x4000;
    case 7:
        return 0x8000;
    case 4:
        return 0x1000;
    }
    return 0;
}
