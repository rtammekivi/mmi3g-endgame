/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= */
/* asmtree-syms: _ZdlPv=0x08045420 */
#include "nv_uop_iface.h"

__asm__(".set _ZTV4CUop, 0x082bfebc - 12");
__asm__(".set _ZTT4CUop, 0x082c0288");
__asm__(".set _ZTVN6NvmDvd4IUopE, 0x082b2d88");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZN8CUopBaseC2EPv, FUN_0828d7e0");
__asm__(".set _ZN9CUopVideoC2EPv, FUN_0828b320");
__asm__(".set _ZN9CUopAudioC2EPv, FUN_0828e720");

struct CUopDecoder : NvmDvd::IUop {
    virtual int Call(void *m);
};

struct CBase {
    void *owner;
    virtual ~CBase() {}
    virtual void *title();
    virtual void *info();
};

struct CUopBase : CUopDecoder, CBase {
    CUopBase(void *o);
    int u0();
    virtual ~CUopBase() {}
};

struct CUopVideo : virtual CUopBase {
    virtual void pv0(); virtual void pv1(); virtual void pv2(); virtual void pv3(); virtual void pv4(); virtual void pv5(); virtual void pv6(); virtual void pv7(); virtual void pv8(); virtual void pv9(); virtual void pv10(); virtual void pv11(); virtual void pv12(); virtual void pv13(); virtual void pv14(); virtual void pv15(); virtual void pv16(); virtual void pv17(); virtual void pv18(); virtual void pv19(); virtual void pv20(); virtual void pv21(); virtual void pv22(); virtual void pv23(); virtual void pv24(); virtual void pv25(); virtual void pv26(); virtual void pv27(); virtual void pv28(); virtual void pv29(); virtual void pv30(); virtual void pv31(); virtual void pv32(); virtual void pv33(); virtual void pv34(); virtual void pv35(); virtual void pv36(); virtual void pv37(); virtual void pv38(); virtual void pv39(); virtual void pv40(); virtual void pv41(); virtual void pv42(); virtual void pv43(); virtual void pv44(); virtual void pv45();
    CUopVideo(void *o);
    virtual ~CUopVideo() {}
};

struct CUopAudio : virtual CUopBase {
    virtual void pa0(); virtual void pa1(); virtual void pa2(); virtual void pa3(); virtual void pa4(); virtual void pa5(); virtual void pa6(); virtual void pa7(); virtual void pa8(); virtual void pa9(); virtual void pa10(); virtual void pa11(); virtual void pa12(); virtual void pa13(); virtual void pa14(); virtual void pa15(); virtual void pa16(); virtual void pa17(); virtual void pa18(); virtual void pa19(); virtual void pa20(); virtual void pa21(); virtual void pa22(); virtual void pa23(); virtual void pa24(); virtual void pa25(); virtual void pa26(); virtual void pa27(); virtual void pa28(); virtual void pa29(); virtual void pa30(); virtual void pa31(); virtual void pa32(); virtual void pa33(); virtual void pa34(); virtual void pa35(); virtual void pa36(); virtual void pa37(); virtual void pa38(); virtual void pa39(); virtual void pa40(); virtual void pa41(); virtual void pa42();
    CUopAudio(void *o);
    virtual ~CUopAudio() {}
};

struct uo_listener {
    virtual int add(const char *name, int *id);
    virtual int v1(int id);
    virtual int count(int id, int n);
    virtual int name(int id, int i, const char *s);
    virtual int last(int id, int n);
};

uo_listener *uo_listener_get() __asm__("FUN_080bde80");
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }
extern const char uo_name[] __asm__("s_082c08d4");
extern const char uo_cmd0[] __asm__("s_082c08d8");
extern const char uo_cmd1[] __asm__("s_082c08e0");
extern const char uo_cmd2[] __asm__("s_082c08e8");
extern const char uo_cmd3[] __asm__("s_082c08f4");
extern const char uo_cmd4[] __asm__("s_082c0904");
extern const char uo_cmd5[] __asm__("s_082c090c");
extern const char uo_cmd6[] __asm__("s_082c0914");
extern const char uo_cmd7[] __asm__("s_082c0924");
extern const char uo_cmd8[] __asm__("s_082c0930");
extern const char uo_cmd9[] __asm__("s_082c0940");
extern const char uo_cmd10[] __asm__("s_082c094c");
extern const char uo_cmd11[] __asm__("s_082c095c");
extern const char uo_cmd12[] __asm__("s_082c096c");
extern const char uo_cmd13[] __asm__("s_082c0974");
extern const char uo_cmd14[] __asm__("s_082c0988");
extern const char uo_cmd15[] __asm__("s_082c099c");
extern const char uo_cmd16[] __asm__("s_082c09b0");
extern const char uo_cmd17[] __asm__("s_082c09c4");
extern const char uo_cmd18[] __asm__("s_082c09d4");
extern const char uo_cmd19[] __asm__("s_082c09f0");
extern const char uo_cmd20[] __asm__("s_082c09fc");
extern const char uo_cmd21[] __asm__("s_082c0a04");
extern const char uo_cmd22[] __asm__("s_082c0a10");
extern const char uo_cmd23[] __asm__("s_082c0a24");
extern const char uo_cmd24[] __asm__("s_082c0a38");
extern const char uo_cmd25[] __asm__("s_082c0a50");
extern const char uo_cmd26[] __asm__("s_082c0a5c");
extern const char uo_cmd27[] __asm__("s_082c0a6c");


struct CUop : CUopVideo, CUopAudio {
    CUop(void *o);
    void pv0();
    virtual ~CUop();
    uo_listener *lis;
    int id;
    int x16;
};

CUop::CUop(void *o) : CUopBase(o), CUopVideo(o), CUopAudio(o), lis(uo_listener_get()), id(-1), x16(1)
{
    if (lis && NV_SUCCEEDED(lis->add(uo_name, &id))) {
        lis->count(id, 28);
        lis->name(id, 0, uo_cmd0);
        lis->name(id, 1, uo_cmd1);
        lis->name(id, 2, uo_cmd2);
        lis->name(id, 3, uo_cmd3);
        lis->name(id, 4, uo_cmd4);
        lis->name(id, 5, uo_cmd5);
        lis->name(id, 6, uo_cmd6);
        lis->name(id, 7, uo_cmd7);
        lis->name(id, 8, uo_cmd8);
        lis->name(id, 9, uo_cmd9);
        lis->name(id, 10, uo_cmd10);
        lis->name(id, 11, uo_cmd11);
        lis->name(id, 12, uo_cmd12);
        lis->name(id, 13, uo_cmd13);
        lis->name(id, 14, uo_cmd14);
        lis->name(id, 15, uo_cmd15);
        lis->name(id, 16, uo_cmd16);
        lis->name(id, 17, uo_cmd17);
        lis->name(id, 18, uo_cmd18);
        lis->name(id, 19, uo_cmd19);
        lis->name(id, 20, uo_cmd20);
        lis->name(id, 21, uo_cmd21);
        lis->name(id, 22, uo_cmd22);
        lis->name(id, 23, uo_cmd23);
        lis->name(id, 24, uo_cmd24);
        lis->name(id, 25, uo_cmd25);
        lis->name(id, 26, uo_cmd26);
        lis->name(id, 27, uo_cmd27);
        lis->last(id, 27);
    }
}

CUop::~CUop()
{
    if (lis && id != -1) {
        lis->v1(id);
        id = -1;
    }
}
