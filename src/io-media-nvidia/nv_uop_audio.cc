/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "nv_uop_base.h"

int ua_mode(void *p) __asm__("FUN_08205e00");
struct ua_name {
    char d[28];
    ua_name(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7ua_nameC1EPKci, FUN_0825ac00");
void ua_set_vts(ub_regs *r, const char *dir) __asm__("FUN_082069a0");
void ua_set_ats(ub_regs *r, const char *dir) __asm__("FUN_082069e0");
int ua_set_da0(ub_regs *r, int v) __asm__("FUN_08205da0");
int ua_set_e20(ub_regs *r, int v) __asm__("FUN_08205e20");
int ua_disc_9c0(void *d) __asm__("FUN_081ff9c0");
int ua_disc_e40(void *d) __asm__("FUN_081fee40");
int ua_disc_080(void *d) __asm__("FUN_081ff080");
int ua_disc_780(void *d) __asm__("FUN_081ff780");
int ua_regs_c80(ub_regs *r, unsigned short a) __asm__("FUN_08205c80");
int ua_nav_f020(ub_media *n, int a) __asm__("FUN_0820f020");
int ua_nav_f040(ub_media *n, int a, int b) __asm__("FUN_0820f040");
int ua_nav_f060(ub_media *n, int a, int b) __asm__("FUN_0820f060");
int ua_nav_f080(ub_media *n, int a) __asm__("FUN_0820f080");
int ua_nav_f0a0(ub_media *n, int a) __asm__("FUN_0820f0a0");
int ua_nav_f0c0(ub_media *n) __asm__("FUN_0820f0c0");
int ua_nav_f0e0(ub_media *n) __asm__("FUN_0820f0e0");
int ua_nav_f100(ub_media *n) __asm__("FUN_0820f100");
int ua_nav_f120(ub_media *n) __asm__("FUN_0820f120");
int ua_nav_f160(ub_media *n) __asm__("FUN_0820f160");
int ua_nav_f1a0(ub_media *n) __asm__("FUN_0820f1a0");
int ua_nav_f1e0(ub_media *n) __asm__("FUN_0820f1e0");
int ua_nav_f280(ub_media *n, int a) __asm__("FUN_0820f280");
int ua_nav_f2a0(ub_media *n, int a, int b) __asm__("FUN_0820f2a0");
int ua_nav_f2c0(ub_media *n, int a, int b) __asm__("FUN_0820f2c0");

extern const char ua_audio_ts[] __asm__("s_082c2fa8");
extern const char ua_video_ts[] __asm__("s_082c2fb4");

static inline bool NV_FAILED(int r) { return r < 0; }

struct ub_conf {
    char x0[100];
    int f100;
    int f104;
};

__asm__(".set _ZTV9CUopAudio, 0x082c2c90");
__asm__(".set _ZTT9CUopAudio, 0x082c2f9c");
__asm__(".set _ZN8CUopBaseC2EP8ub_title, FUN_0828d7e0");
__asm__(".global FUN_0828e720\n.set FUN_0828e720, _ZN9CUopAudioC2EP8ub_title");
__asm__(".global FUN_0828e740\n.set FUN_0828e740, _ZN9CUopAudioC1EP8ub_title");

__asm__(".global FUN_0828fc40\n.set FUN_0828fc40, _ZTv0_n12_N9CUopAudio2u0EP7ub_confi");
__asm__(".global FUN_0828fc60\n.set FUN_0828fc60, _ZTv0_n16_N9CUopAudio2u1Ei");
__asm__(".global FUN_0828fc80\n.set FUN_0828fc80, _ZTv0_n20_N9CUopAudio2u2Eii");
__asm__(".global FUN_0828fca0\n.set FUN_0828fca0, _ZTv0_n24_N9CUopAudio2u3Eii");
__asm__(".global FUN_0828fcc0\n.set FUN_0828fcc0, _ZTv0_n40_N9CUopAudio2u7Ei");
__asm__(".global FUN_0828fce0\n.set FUN_0828fce0, _ZTv0_n44_N9CUopAudio2u8Ei");
__asm__(".global FUN_0828fd00\n.set FUN_0828fd00, _ZTv0_n48_N9CUopAudio2u9Ei");
__asm__(".global FUN_0828fd20\n.set FUN_0828fd20, _ZTv0_n52_N9CUopAudio3u10Ei");
__asm__(".global FUN_0828fd40\n.set FUN_0828fd40, _ZTv0_n56_N9CUopAudio3u11Ei");
__asm__(".global FUN_0828fd60\n.set FUN_0828fd60, _ZTv0_n60_N9CUopAudio3u12Eii");
__asm__(".global FUN_0828fd80\n.set FUN_0828fd80, _ZTv0_n64_N9CUopAudio3u13Ei");
__asm__(".global FUN_0828fda0\n.set FUN_0828fda0, _ZTv0_n68_N9CUopAudio3u14Ei");
__asm__(".global FUN_0828fdc0\n.set FUN_0828fdc0, _ZTv0_n72_N9CUopAudio3u15Ei");
__asm__(".global FUN_0828fde0\n.set FUN_0828fde0, _ZTv0_n76_N9CUopAudio3u16Ei");
__asm__(".global FUN_0828fe00\n.set FUN_0828fe00, _ZTv0_n80_N9CUopAudio3u17Ei");
__asm__(".global FUN_0828fe20\n.set FUN_0828fe20, _ZTv0_n84_N9CUopAudio3u18Ei");
__asm__(".global FUN_0828fe40\n.set FUN_0828fe40, _ZTv0_n88_N9CUopAudio3u19Ei");
__asm__(".global FUN_0828fe60\n.set FUN_0828fe60, _ZTv0_n92_N9CUopAudio3u20Ei");
__asm__(".global FUN_0828fe80\n.set FUN_0828fe80, _ZTv0_n96_N9CUopAudio3u21Eii");
__asm__(".global FUN_0828fea0\n.set FUN_0828fea0, _ZTv0_n100_N9CUopAudio3u22Ei");
__asm__(".global FUN_0828fec0\n.set FUN_0828fec0, _ZTv0_n104_N9CUopAudio3u23Ei");
__asm__(".global FUN_0828fee0\n.set FUN_0828fee0, _ZTv0_n108_N9CUopAudio3u24Ei");
__asm__(".global FUN_0828ff00\n.set FUN_0828ff00, _ZTv0_n112_N9CUopAudio3u25Eti");
__asm__(".global FUN_0828ff20\n.set FUN_0828ff20, _ZTv0_n116_N9CUopAudio3u26Eii");
__asm__(".global FUN_0828ff40\n.set FUN_0828ff40, _ZTv0_n120_N9CUopAudio3u27Eiii");
__asm__(".global FUN_0828ff60\n.set FUN_0828ff60, _ZTv0_n124_N9CUopAudio3u28Eii");
__asm__(".global FUN_0828ff80\n.set FUN_0828ff80, _ZTv0_n128_N9CUopAudio3u29Eii");
__asm__(".global FUN_0828ffa0\n.set FUN_0828ffa0, _ZTv0_n212_N9CUopAudio3u50Ei");
__asm__(".global FUN_0828ffc0\n.set FUN_0828ffc0, _ZTv0_n216_N9CUopAudio3u51Eii");
__asm__(".global FUN_0828ffe0\n.set FUN_0828ffe0, _ZTv0_n220_N9CUopAudio3u52Eii");
__asm__(".global FUN_08290000\n.set FUN_08290000, _ZTv0_n224_N9CUopAudio3u53Ei");
__asm__(".global FUN_08290020\n.set FUN_08290020, _ZTv0_n228_N9CUopAudio3u54Ei");
__asm__(".global FUN_08290040\n.set FUN_08290040, _ZTv0_n232_N9CUopAudio3u55Ev");
__asm__(".global FUN_08290060\n.set FUN_08290060, _ZTv0_n236_N9CUopAudio3u56Ev");
__asm__(".global FUN_08290080\n.set FUN_08290080, _ZTv0_n240_N9CUopAudio3u57Ev");
__asm__(".global FUN_082900a0\n.set FUN_082900a0, _ZTv0_n244_N9CUopAudio3u58Ev");
__asm__(".global FUN_082900c0\n.set FUN_082900c0, _ZTv0_n248_N9CUopAudio3u59Ev");
__asm__(".global FUN_082900e0\n.set FUN_082900e0, _ZTv0_n252_N9CUopAudio3u60Ev");
__asm__(".global FUN_08290100\n.set FUN_08290100, _ZTv0_n256_N9CUopAudio3u61Ei");
__asm__(".global FUN_08290120\n.set FUN_08290120, _ZTv0_n260_N9CUopAudio3u62Et");
__asm__(".global FUN_08290140\n.set FUN_08290140, _ZTv0_n264_N9CUopAudio3u63Ei");
__asm__(".global FUN_08290160\n.set FUN_08290160, _ZTv0_n268_N9CUopAudio3u64Eii");
__asm__(".global FUN_08290180\n.set FUN_08290180, _ZTv0_n272_N9CUopAudio3u65Eii");

struct CUopAudio : virtual CUopBase {
    virtual ~CUopAudio();
    CUopAudio(ub_title *o);
    int u0(ub_conf *a, int b) __asm__("FUN_0828e780");
    int u1(int a) __asm__("FUN_0828ea40");
    int u2(int a, int b) __asm__("FUN_0828ea60");
    int u3(int a, int b) __asm__("FUN_0828eae0");
    int u7(int a) __asm__("FUN_0828eb40");
    int u8(int a) __asm__("FUN_0828eba0");
    int u9(int a) __asm__("FUN_0828ec00");
    int u10(int a) __asm__("FUN_0828ec60");
    int u11(int a) __asm__("FUN_0828ecc0");
    int u12(int a, int b) __asm__("FUN_0828ed20");
    int u13(int a) __asm__("FUN_0828ed80");
    int u14(int a) __asm__("FUN_0828ede0");
    int u15(int a) __asm__("FUN_0828ee40");
    int u16(int a) __asm__("FUN_0828eea0");
    int u17(int a) __asm__("FUN_0828ef00");
    int u18(int a) __asm__("FUN_0828ef60");
    int u19(int a) __asm__("FUN_0828efc0");
    int u20(int a) __asm__("FUN_0828f020");
    int u21(int a, int b) __asm__("FUN_0828f080");
    int u22(int a) __asm__("FUN_0828f0e0");
    int u23(int a) __asm__("FUN_0828f140");
    int u24(int a) __asm__("FUN_0828f1a0");
    int u25(unsigned short a, int b) __asm__("FUN_0828f200");
    int u26(int a, int b) __asm__("FUN_0828f260");
    int u27(int a, int b, int c) __asm__("FUN_0828f2c0");
    int u28(int a, int b) __asm__("FUN_0828f320");
    int u29(int a, int b) __asm__("FUN_0828f380");
    int u50(int a) __asm__("FUN_0828f3e0");
    int u51(int a, int b) __asm__("FUN_0828f460");
    int u52(int a, int b) __asm__("FUN_0828f4e0");
    int u53(int a) __asm__("FUN_0828f560");
    int u54(int a) __asm__("FUN_0828f5e0");
    int u55() __asm__("FUN_0828f660");
    int u56() __asm__("FUN_0828f6c0");
    int u57() __asm__("FUN_0828f720");
    int u58() __asm__("FUN_0828f780");
    int u59() __asm__("FUN_0828f7e0");
    int u60() __asm__("FUN_0828f840");
    int u61(int a) __asm__("FUN_0828f8a0");
    int u62(unsigned short a) __asm__("FUN_0828f920");
    int u63(int a) __asm__("FUN_0828f9a0");
    int u64(int a, int b) __asm__("FUN_0828fa20");
    int u65(int a, int b) __asm__("FUN_0828faa0");
    bool is(int m) __asm__("FUN_0828fb20");
    bool any(int a, int b) __asm__("FUN_0828fb80");
    bool any(int a, int b, int c) __asm__("FUN_0828fbe0");
};

CUopAudio::CUopAudio(ub_title *o) : CUopBase(o)
{
}

int CUopAudio::u0(ub_conf *a, int b)
{
    int n;
    int r = title()->media()->v40(ua_name(ua_audio_ts, 0).str(), &n);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    ua_set_vts(title()->regs(), ua_video_ts);
    ua_set_ats(title()->regs(), ua_audio_ts);
    ua_set_da0(title()->regs(), a->f104);
    if (a->f104) {
        ua_disc_9c0(title()->disc());
        title()->nav()->v34(1, 1);
    } else {
        ua_disc_e40(title()->disc());
        r = ua_disc_080(title()->disc());
        if (r)
            return r;
        ua_disc_780(title()->disc());
        ua_set_e20(title()->regs(), 1);
        if (NV_FAILED(u61(0)))
            return title()->nav()->v34(1, 1);
    }
    return 0;
}

int CUopAudio::u1(int a)
{
    return CUopBase::u1(a);
}

int CUopAudio::u2(int a, int b)
{
    if (any(6, 7) || is(1))
        return CUopBase::u2(a, b);
    return 0x8000002a;
}

int CUopAudio::u3(int a, int b)
{
    if (__builtin_expect(!(any(6, 7, 1)), 0))
        return 0x8000002a;
    return CUopBase::u3(a, b);
}

int CUopAudio::u7(int a)
{
    if (__builtin_expect(!(any(6, 7, 1)), 0))
        return 0x8000002a;
    return CUopBase::u7(a);
}

int CUopAudio::u8(int a)
{
    if (__builtin_expect(!(is(6)), 0))
        return 0x8000002a;
    return CUopBase::u8(a);
}

int CUopAudio::u9(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u9(a);
}

int CUopAudio::u10(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u10(a);
}

int CUopAudio::u11(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u11(a);
}

int CUopAudio::u12(int a, int b)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u12(a, b);
}

int CUopAudio::u13(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u13(a);
}

int CUopAudio::u14(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u14(a);
}

int CUopAudio::u15(int a)
{
    if (__builtin_expect(!(is(6)), 0))
        return 0x8000002a;
    return CUopBase::u15(a);
}

int CUopAudio::u16(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u16(a);
}

int CUopAudio::u17(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u17(a);
}

int CUopAudio::u18(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u18(a);
}

int CUopAudio::u19(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u19(a);
}

int CUopAudio::u20(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u20(a);
}

int CUopAudio::u21(int a, int b)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u21(a, b);
}

int CUopAudio::u22(int a)
{
    if (__builtin_expect(!(is(6)), 0))
        return 0x8000002a;
    return CUopBase::u22(a);
}

int CUopAudio::u23(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u23(a);
}

int CUopAudio::u24(int a)
{
    if (__builtin_expect(!(any(6, 7)), 0))
        return 0x8000002a;
    return CUopBase::u24(a);
}

int CUopAudio::u25(unsigned short a, int b)
{
    if (__builtin_expect(!(is(1)), 0))
        return 0x8000002a;
    return CUopBase::u25(a, b);
}

int CUopAudio::u26(int a, int b)
{
    if (__builtin_expect(!(any(6, 7, 1)), 0))
        return 0x8000002a;
    return CUopBase::u26(a, b);
}

int CUopAudio::u27(int a, int b, int c)
{
    if (__builtin_expect(!(any(7, 1)), 0))
        return 0x8000002a;
    return CUopBase::u27(a, b, c);
}

int CUopAudio::u28(int a, int b)
{
    if (__builtin_expect(!(is(7)), 0))
        return 0x8000002a;
    return CUopBase::u28(a, b);
}

int CUopAudio::u29(int a, int b)
{
    if (__builtin_expect(!(any(6, 7, 1)), 0))
        return 0x8000002a;
    return CUopBase::u29(a, b);
}

int CUopAudio::u50(int a)
{
    if (__builtin_expect(!(any(6, 7, 1)), 0))
        return 0x8000002a;
    return ua_nav_f020(title()->nav(), a);
}

int CUopAudio::u51(int a, int b)
{
    if (__builtin_expect(!(any(6, 7, 1)), 0))
        return 0x8000002a;
    return ua_nav_f040(title()->nav(), a, b);
}

int CUopAudio::u52(int a, int b)
{
    if (__builtin_expect(!(any(6, 7, 1)), 0))
        return 0x8000002a;
    return ua_nav_f060(title()->nav(), a, b);
}

int CUopAudio::u53(int a)
{
    if (__builtin_expect(!(is(7)), 0))
        return 0x8000002a;
    return ua_nav_f080(title()->nav(), a);
}

int CUopAudio::u54(int a)
{
    if (__builtin_expect(!(is(7)), 0))
        return 0x8000002a;
    return ua_nav_f0a0(title()->nav(), a);
}

int CUopAudio::u55()
{
    if (__builtin_expect(!(is(7)), 0))
        return 0x8000002a;
    return ua_nav_f0c0(title()->nav());
}

int CUopAudio::u56()
{
    if (__builtin_expect(!(is(7)), 0))
        return 0x8000002a;
    return ua_nav_f0e0(title()->nav());
}

int CUopAudio::u57()
{
    if (__builtin_expect(!(is(7)), 0))
        return 0x8000002a;
    return ua_nav_f100(title()->nav());
}

int CUopAudio::u58()
{
    if (__builtin_expect(!(is(7)), 0))
        return 0x8000002a;
    return ua_nav_f120(title()->nav());
}

int CUopAudio::u59()
{
    if (__builtin_expect(!(is(7)), 0))
        return 0x8000002a;
    return ua_nav_f160(title()->nav());
}

int CUopAudio::u60()
{
    if (__builtin_expect(!(is(7)), 0))
        return 0x8000002a;
    return ua_nav_f1a0(title()->nav());
}

int CUopAudio::u61(int a)
{
    if (__builtin_expect(!(any(7, 1)), 0))
        return 0x8000002a;
    return ua_nav_f1e0(title()->nav());
}

int CUopAudio::u62(unsigned short a)
{
    if (__builtin_expect(!(is(1)), 0))
        return 0x8000002a;
    return ua_regs_c80(title()->regs(), a);
}

int CUopAudio::u63(int a)
{
    if (__builtin_expect(!(any(6, 7, 1)), 0))
        return 0x8000002a;
    return ua_nav_f280(title()->nav(), a);
}

int CUopAudio::u64(int a, int b)
{
    if (__builtin_expect(!(any(6, 7, 1)), 0))
        return 0x8000002a;
    return ua_nav_f2a0(title()->nav(), a, b);
}

int CUopAudio::u65(int a, int b)
{
    if (__builtin_expect(!(any(6, 7, 1)), 0))
        return 0x8000002a;
    return ua_nav_f2c0(title()->nav(), a, b);
}

bool CUopAudio::is(int m)
{
    return ua_mode(info()->v11()) == m;
}

bool CUopAudio::any(int a, int b)
{
    bool r = false;
    if (is(a) || is(b))
        r = true;
    return r;
}

bool CUopAudio::any(int a, int b, int c)
{
    bool r = false;
    if (any(a, b) || is(c))
        r = true;
    return r;
}
