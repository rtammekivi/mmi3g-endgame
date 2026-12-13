/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIhEC1Ev=0x08085636 _ZN7CHBListIhED1Ev=0x0808588c _ZZ9ddDrawRGIvE4data=0x09d01168 _ZGVZ9ddDrawRGIvE4data=0x09d01148 __tcf_0=0x088be738 atexit=0x0804bfac */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBTrace.h"
#include "CHBString.h"
#include "CHBList.h"

template <> CHBList<unsigned char>::CHBList();
template <> CHBList<unsigned char>::~CHBList();
template <> void CHBList<unsigned char>::append(const unsigned char &value) __asm__("FUN_08066ae0");
template <> void CHBList<unsigned char>::resize(int n, const unsigned char &fill) __asm__("FUN_08066840");

class CDataDisplayProxy {
public:
    void drawRGIName(const CHBString &name) __asm__("FUN_09172238");
    void drawRGI(const CHBList<unsigned char> &data) __asm__("FUN_09172954");
};

int ddCheckProxy() __asm__("FUN_088bd8d4");
void hbReadInt(const void *key, const void *section, int *value) __asm__("FUN_0807c07c");
int ddDrawRGI() __asm__("FUN_088bf638");

extern CDataDisplayProxy *g_ddProxy __asm__("d_09a5028c");
extern const char g_ddManeuverKey[] __asm__("d_09d00be4");
extern const char g_ddManeuverSection[] __asm__("d_09d00bd4");
extern const CHBTraceInfo traceDrawRGI __asm__("d_09d00db8");
extern const char s_09699b28[] __asm__("s_09699b28");
extern const char s_0969995c[] __asm__("s_0969995c");
extern const char s_09699b38[] __asm__("s_09699b38");
extern const char s_09699b50[] __asm__("s_09699b50");
extern const char s_09699b58[] __asm__("s_09699b58");
extern const char s_09699b74[] __asm__("s_09699b74");
extern const char s_09699b84[] __asm__("s_09699b84");
extern const char s_09699b9c[] __asm__("s_09699b9c");
extern const char s_09699ba8[] __asm__("s_09699ba8");
extern const char s_09699bc4[] __asm__("s_09699bc4");
extern const char s_09699bd8[] __asm__("s_09699bd8");
extern const char s_09699bf4[] __asm__("s_09699bf4");
extern const char s_09699c08[] __asm__("s_09699c08");
extern const char s_09699c24[] __asm__("s_09699c24");
extern const char s_09699c38[] __asm__("s_09699c38");
extern const char s_09699c54[] __asm__("s_09699c54");
extern const char s_0969989c[] __asm__("s_0969989c");

int ddDrawRGI()
{
    CHBTrace trace(&traceDrawRGI);
    trace.info(s_09699b28);
    if (ddCheckProxy() == 1) {
        trace.info(s_0969995c);
        static CHBList<unsigned char> data;
        data.resize(0, 0);
        int maneuver = 0;
        hbReadInt(g_ddManeuverKey, g_ddManeuverSection, &maneuver);
        switch (maneuver) {
        case 0:
            trace.info(s_09699b38);
            g_ddProxy->drawRGIName(CHBString(s_09699b50));
            data.append(0xdc);
            data.append(2);
            data.append(8);
            data.append(0x50);
            break;
        case 1:
            trace.info(s_09699b58);
            g_ddProxy->drawRGIName(CHBString(s_09699b74));
            data.append(0xdc);
            data.append(2);
            data.append(11);
            data.append(0xff);
            break;
        case 2:
            trace.info(s_09699b84);
            g_ddProxy->drawRGIName(CHBString(s_09699b9c));
            data.append(0xdc);
            data.append(3);
            data.append(13);
            data.append(0x40);
            data.append(0);
            break;
        case 3:
            trace.info(s_09699ba8);
            g_ddProxy->drawRGIName(CHBString(s_09699bc4));
            data.append(0xdc);
            data.append(2);
            data.append(0x22);
            data.append(0x40);
            break;
        case 4:
            trace.info(s_09699bd8);
            g_ddProxy->drawRGIName(CHBString(s_09699bf4));
            data.append(0xdc);
            data.append(2);
            data.append(0x22);
            data.append(0xc0);
            break;
        case 5:
            trace.info(s_09699c08);
            g_ddProxy->drawRGIName(CHBString(s_09699c24));
            data.append(0xdc);
            data.append(2);
            data.append(0x23);
            data.append(0x40);
            break;
        case 6:
            trace.info(s_09699c38);
            g_ddProxy->drawRGIName(CHBString(s_09699c54));
            data.append(0xdc);
            data.append(2);
            data.append(0x23);
            data.append(0xc0);
            break;
        }
        g_ddProxy->drawRGI(data);
    } else {
        trace.info(s_0969989c);
    }
    return 0;
}
