/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb  */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo trace0807256c __asm__("d_09a6b378");
extern const char name0807256c[] __asm__("s_093d4e5c");
void staticInit0807256c(int initialize, int priority) __asm__("FUN_08072568");

void staticInit0807256c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0807256c, name0807256c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0807256c);
}

extern const CHBTraceInfo trace08073c18 __asm__("d_09a6b3ac");
extern const char name08073c18[] __asm__("s_093d5080");
void staticInit08073c18(int initialize, int priority) __asm__("FUN_08073c14");

void staticInit08073c18(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08073c18, name08073c18);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08073c18);
}

extern const CHBTraceInfo trace08075bfc __asm__("d_09a6b4ac");
extern const char name08075bfc[] __asm__("s_093d525c");
void staticInit08075bfc(int initialize, int priority) __asm__("FUN_08075bf8");

void staticInit08075bfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08075bfc, name08075bfc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08075bfc);
}

extern const CHBTraceInfo trace080761d4 __asm__("d_09a6b4b8");
extern const char name080761d4[] __asm__("s_093d529c");
void staticInit080761d4(int initialize, int priority) __asm__("FUN_080761d0");

void staticInit080761d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080761d4, name080761d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080761d4);
}

extern const CHBTraceInfo trace080768a0 __asm__("d_09a6b4bc");
extern const char name080768a0[] __asm__("s_093d5304");
void staticInit080768a0(int initialize, int priority) __asm__("FUN_0807689c");

void staticInit080768a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080768a0, name080768a0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080768a0);
}

extern const CHBTraceInfo trace08084c64 __asm__("d_09a6b5e4");
extern const char name08084c64[] __asm__("s_093d6588");
void staticInit08084c64(int initialize, int priority) __asm__("FUN_08084c60");

void staticInit08084c64(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08084c64, name08084c64);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08084c64);
}

extern const CHBTraceInfo trace080850d8 __asm__("d_09a6b5f4");
extern const char name080850d8[] __asm__("s_093d65e8");
void staticInit080850d8(int initialize, int priority) __asm__("FUN_080850d4");

void staticInit080850d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080850d8, name080850d8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080850d8);
}

extern const CHBTraceInfo trace08088e70 __asm__("d_09a6b6d8");
extern const char name08088e70[] __asm__("s_093d6d6c");
void staticInit08088e70(int initialize, int priority) __asm__("FUN_08088e6c");

void staticInit08088e70(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08088e70, name08088e70);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08088e70);
}

extern const CHBTraceInfo trace0808af58 __asm__("d_09a6b724");
extern const char name0808af58[] __asm__("s_093d6ff4");
void staticInit0808af58(int initialize, int priority) __asm__("FUN_0808af54");

void staticInit0808af58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0808af58, name0808af58);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0808af58);
}

extern const CHBTraceInfo trace0808e7cc __asm__("d_09a6b81c");
extern const char name0808e7cc[] __asm__("s_093d7498");
void staticInit0808e7cc(int initialize, int priority) __asm__("FUN_0808e7c8");

void staticInit0808e7cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0808e7cc, name0808e7cc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0808e7cc);
}

extern const CHBTraceInfo trace0809a93c __asm__("d_09a6b948");
extern const char name0809a93c[] __asm__("s_093d84b0");
void staticInit0809a93c(int initialize, int priority) __asm__("FUN_0809a938");

void staticInit0809a93c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0809a93c, name0809a93c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0809a93c);
}

extern const CHBTraceInfo trace0809aec0 __asm__("d_09a6b94c");
extern const char name0809aec0[] __asm__("s_093d84fc");
void staticInit0809aec0(int initialize, int priority) __asm__("FUN_0809aebc");

void staticInit0809aec0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0809aec0, name0809aec0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0809aec0);
}

extern const CHBTraceInfo trace080d231c __asm__("d_09a6c760");
extern const char name080d231c[] __asm__("s_093e22b0");
void staticInit080d231c(int initialize, int priority) __asm__("FUN_080d2318");

void staticInit080d231c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080d231c, name080d231c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080d231c);
}

extern const CHBTraceInfo trace080e8a68 __asm__("d_09a6c974");
extern const char name080e8a68[] __asm__("s_093e5ac0");
void staticInit080e8a68(int initialize, int priority) __asm__("FUN_080e8a64");

void staticInit080e8a68(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080e8a68, name080e8a68);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080e8a68);
}

extern const CHBTraceInfo trace080eaf94 __asm__("d_09a6c9e8");
extern const char name080eaf94[] __asm__("s_093e6170");
void staticInit080eaf94(int initialize, int priority) __asm__("FUN_080eaf90");

void staticInit080eaf94(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080eaf94, name080eaf94);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080eaf94);
}

extern const CHBTraceInfo trace080ec658 __asm__("d_09a6ca5c");
extern const char name080ec658[] __asm__("s_093e65c4");
void staticInit080ec658(int initialize, int priority) __asm__("FUN_080ec654");

void staticInit080ec658(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080ec658, name080ec658);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080ec658);
}

extern const CHBTraceInfo trace080f0a74 __asm__("d_09a6cad4");
extern const char name080f0a74[] __asm__("s_093e69c0");
void staticInit080f0a74(int initialize, int priority) __asm__("FUN_080f0a70");

void staticInit080f0a74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080f0a74, name080f0a74);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080f0a74);
}

extern const CHBTraceInfo trace080f3588 __asm__("d_09a6cb24");
extern const char name080f3588[] __asm__("s_093e6c7c");
void staticInit080f3588(int initialize, int priority) __asm__("FUN_080f3584");

void staticInit080f3588(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080f3588, name080f3588);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080f3588);
}

extern const CHBTraceInfo trace08108ca8 __asm__("d_09a6cba8");
extern const char name08108ca8[] __asm__("s_093e8c04");
void staticInit08108ca8(int initialize, int priority) __asm__("FUN_08108ca4");

void staticInit08108ca8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08108ca8, name08108ca8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08108ca8);
}

extern const CHBTraceInfo trace08126ca0 __asm__("d_09a6cdf8");
extern const char name08126ca0[] __asm__("s_093ec2e0");
void staticInit08126ca0(int initialize, int priority) __asm__("FUN_08126c9c");

void staticInit08126ca0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08126ca0, name08126ca0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08126ca0);
}

extern const CHBTraceInfo trace08178fc8 __asm__("d_09a6dd1c");
extern const char name08178fc8[] __asm__("s_09401768");
void staticInit08178fc8(int initialize, int priority) __asm__("FUN_08178fc4");

void staticInit08178fc8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08178fc8, name08178fc8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08178fc8);
}

extern const CHBTraceInfo trace081b52b0 __asm__("d_09a75e08");
extern const char name081b52b0[] __asm__("s_09409c38");
void staticInit081b52b0(int initialize, int priority) __asm__("FUN_081b52ac");

void staticInit081b52b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081b52b0, name081b52b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081b52b0);
}

extern const CHBTraceInfo trace081b6768 __asm__("d_09a75e38");
extern const char name081b6768[] __asm__("s_0940a130");
void staticInit081b6768(int initialize, int priority) __asm__("FUN_081b6764");

void staticInit081b6768(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081b6768, name081b6768);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081b6768);
}

extern const CHBTraceInfo trace081cd47c __asm__("d_09a760d8");
extern const char name081cd47c[] __asm__("s_0940e844");
void staticInit081cd47c(int initialize, int priority) __asm__("FUN_081cd478");

void staticInit081cd47c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081cd47c, name081cd47c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081cd47c);
}

extern const CHBTraceInfo trace081cf098 __asm__("d_09a76124");
extern const char name081cf098[] __asm__("s_0940ea60");
void staticInit081cf098(int initialize, int priority) __asm__("FUN_081cf094");

void staticInit081cf098(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081cf098, name081cf098);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081cf098);
}

extern const CHBTraceInfo trace081d1a2c __asm__("d_09a76170");
extern const char name081d1a2c[] __asm__("s_0940ec8c");
void staticInit081d1a2c(int initialize, int priority) __asm__("FUN_081d1a28");

void staticInit081d1a2c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081d1a2c, name081d1a2c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081d1a2c);
}

extern const CHBTraceInfo trace081d45b0 __asm__("d_09a761bc");
extern const char name081d45b0[] __asm__("s_0940efb0");
void staticInit081d45b0(int initialize, int priority) __asm__("FUN_081d45ac");

void staticInit081d45b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081d45b0, name081d45b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081d45b0);
}

extern const CHBTraceInfo trace081d6f34 __asm__("d_09a76208");
extern const char name081d6f34[] __asm__("s_0940f190");
void staticInit081d6f34(int initialize, int priority) __asm__("FUN_081d6f30");

void staticInit081d6f34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081d6f34, name081d6f34);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081d6f34);
}

extern const CHBTraceInfo trace081d9260 __asm__("d_09a76254");
extern const char name081d9260[] __asm__("s_0940f444");
void staticInit081d9260(int initialize, int priority) __asm__("FUN_081d925c");

void staticInit081d9260(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081d9260, name081d9260);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081d9260);
}

extern const CHBTraceInfo trace081daf80 __asm__("d_09a762a0");
extern const char name081daf80[] __asm__("s_0940f638");
void staticInit081daf80(int initialize, int priority) __asm__("FUN_081daf7c");

void staticInit081daf80(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081daf80, name081daf80);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081daf80);
}

extern const CHBTraceInfo trace081dc608 __asm__("d_09a762ec");
extern const char name081dc608[] __asm__("s_0940f80c");
void staticInit081dc608(int initialize, int priority) __asm__("FUN_081dc604");

void staticInit081dc608(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081dc608, name081dc608);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081dc608);
}

extern const CHBTraceInfo trace081dda74 __asm__("d_09a76338");
extern const char name081dda74[] __asm__("s_0940f9d4");
void staticInit081dda74(int initialize, int priority) __asm__("FUN_081dda70");

void staticInit081dda74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081dda74, name081dda74);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081dda74);
}

extern const CHBTraceInfo trace081e01fc __asm__("d_09a76384");
extern const char name081e01fc[] __asm__("s_0940fc48");
void staticInit081e01fc(int initialize, int priority) __asm__("FUN_081e01f8");

void staticInit081e01fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081e01fc, name081e01fc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081e01fc);
}

extern const CHBTraceInfo trace081e5b88 __asm__("d_09a76510");
extern const char name081e5b88[] __asm__("s_094113e0");
void staticInit081e5b88(int initialize, int priority) __asm__("FUN_081e5b84");

void staticInit081e5b88(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081e5b88, name081e5b88);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081e5b88);
}

extern const CHBTraceInfo trace081e5c6c __asm__("d_09a76514");
extern const char name081e5c6c[] __asm__("s_094113f4");
void staticInit081e5c6c(int initialize, int priority) __asm__("FUN_081e5c68");

void staticInit081e5c6c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081e5c6c, name081e5c6c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081e5c6c);
}

extern const CHBTraceInfo trace081e6adc __asm__("d_09a7655c");
extern const char name081e6adc[] __asm__("s_09411854");
void staticInit081e6adc(int initialize, int priority) __asm__("FUN_081e6ad8");

void staticInit081e6adc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081e6adc, name081e6adc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081e6adc);
}

extern const CHBTraceInfo trace081e8ad8 __asm__("d_09a76620");
extern const char name081e8ad8[] __asm__("s_094123e4");
void staticInit081e8ad8(int initialize, int priority) __asm__("FUN_081e8ad4");

void staticInit081e8ad8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081e8ad8, name081e8ad8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081e8ad8);
}

extern const CHBTraceInfo trace081ed824 __asm__("d_09a7683c");
extern const char name081ed824[] __asm__("s_094141bc");
void staticInit081ed824(int initialize, int priority) __asm__("FUN_081ed820");

void staticInit081ed824(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081ed824, name081ed824);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081ed824);
}

extern const CHBTraceInfo trace081f05e4 __asm__("d_09a76918");
extern const char name081f05e4[] __asm__("s_0941506c");
void staticInit081f05e4(int initialize, int priority) __asm__("FUN_081f05e0");

void staticInit081f05e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081f05e4, name081f05e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081f05e4);
}

extern const CHBTraceInfo trace081f439c __asm__("d_09a76a84");
extern const char name081f439c[] __asm__("s_09416794");
void staticInit081f439c(int initialize, int priority) __asm__("FUN_081f4398");

void staticInit081f439c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081f439c, name081f439c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081f439c);
}

extern const CHBTraceInfo trace081f8b58 __asm__("d_09a76d2c");
extern const char name081f8b58[] __asm__("s_094187a0");
void staticInit081f8b58(int initialize, int priority) __asm__("FUN_081f8b54");

void staticInit081f8b58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace081f8b58, name081f8b58);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace081f8b58);
}

extern const CHBTraceInfo trace08317c18 __asm__("d_09cd8b98");
extern const char name08317c18[] __asm__("s_09487a50");
void staticInit08317c18(int initialize, int priority) __asm__("FUN_08317c14");

void staticInit08317c18(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08317c18, name08317c18);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08317c18);
}

extern const CHBTraceInfo trace08317d90 __asm__("d_09cd8b9c");
extern const char name08317d90[] __asm__("s_09487a78");
void staticInit08317d90(int initialize, int priority) __asm__("FUN_08317d8c");

void staticInit08317d90(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08317d90, name08317d90);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08317d90);
}

extern const CHBTraceInfo trace08318724 __asm__("d_09cd8ba0");
extern const char name08318724[] __asm__("s_09487b60");
void staticInit08318724(int initialize, int priority) __asm__("FUN_08318720");

void staticInit08318724(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08318724, name08318724);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08318724);
}

extern const CHBTraceInfo trace0831969c __asm__("d_09cd8bb0");
extern const char name0831969c[] __asm__("s_09487cf8");
void staticInit0831969c(int initialize, int priority) __asm__("FUN_08319698");

void staticInit0831969c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0831969c, name0831969c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0831969c);
}

extern const CHBTraceInfo trace08319c5c __asm__("d_09cd8bb4");
extern const char name08319c5c[] __asm__("s_09487d7c");
void staticInit08319c5c(int initialize, int priority) __asm__("FUN_08319c58");

void staticInit08319c5c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08319c5c, name08319c5c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08319c5c);
}

extern const CHBTraceInfo trace0831a1b0 __asm__("d_09cd8bb8");
extern const char name0831a1b0[] __asm__("s_09487e04");
void staticInit0831a1b0(int initialize, int priority) __asm__("FUN_0831a1ac");

void staticInit0831a1b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0831a1b0, name0831a1b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0831a1b0);
}

extern const CHBTraceInfo trace0831a74c __asm__("d_09cd8bbc");
extern const char name0831a74c[] __asm__("s_09487e90");
void staticInit0831a74c(int initialize, int priority) __asm__("FUN_0831a748");

void staticInit0831a74c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0831a74c, name0831a74c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0831a74c);
}

extern const CHBTraceInfo trace0831b3b8 __asm__("d_09cd8bc0");
extern const char name0831b3b8[] __asm__("s_09487fc8");
void staticInit0831b3b8(int initialize, int priority) __asm__("FUN_0831b3b4");

void staticInit0831b3b8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0831b3b8, name0831b3b8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0831b3b8);
}

extern const CHBTraceInfo trace0831c364 __asm__("d_09cd8bc4");
extern const char name0831c364[] __asm__("s_09488168");
void staticInit0831c364(int initialize, int priority) __asm__("FUN_0831c360");

void staticInit0831c364(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0831c364, name0831c364);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0831c364);
}

extern const CHBTraceInfo trace0831d904 __asm__("d_09cd8bc8");
extern const char name0831d904[] __asm__("s_094882d8");
void staticInit0831d904(int initialize, int priority) __asm__("FUN_0831d900");

void staticInit0831d904(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0831d904, name0831d904);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0831d904);
}

extern const CHBTraceInfo trace0831efbc __asm__("d_09cd8bdc");
extern const char name0831efbc[] __asm__("s_094884a4");
void staticInit0831efbc(int initialize, int priority) __asm__("FUN_0831efb8");

void staticInit0831efbc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0831efbc, name0831efbc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0831efbc);
}

extern const CHBTraceInfo trace0831f5dc __asm__("d_09cd8be0");
extern const char name0831f5dc[] __asm__("s_09488558");
void staticInit0831f5dc(int initialize, int priority) __asm__("FUN_0831f5d8");

void staticInit0831f5dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0831f5dc, name0831f5dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0831f5dc);
}

extern const CHBTraceInfo trace0831fa40 __asm__("d_09cd8be4");
extern const char name0831fa40[] __asm__("s_094885d4");
void staticInit0831fa40(int initialize, int priority) __asm__("FUN_0831fa3c");

void staticInit0831fa40(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0831fa40, name0831fa40);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0831fa40);
}

extern const CHBTraceInfo trace083201ec __asm__("d_09cd8be8");
extern const char name083201ec[] __asm__("s_09488680");
void staticInit083201ec(int initialize, int priority) __asm__("FUN_083201e8");

void staticInit083201ec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083201ec, name083201ec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083201ec);
}

extern const CHBTraceInfo trace083206d4 __asm__("d_09cd8bec");
extern const char name083206d4[] __asm__("s_09488724");
void staticInit083206d4(int initialize, int priority) __asm__("FUN_083206d0");

void staticInit083206d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083206d4, name083206d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083206d4);
}

extern const CHBTraceInfo trace08320f9c __asm__("d_09cd8bf0");
extern const char name08320f9c[] __asm__("s_094887b8");
void staticInit08320f9c(int initialize, int priority) __asm__("FUN_08320f98");

void staticInit08320f9c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08320f9c, name08320f9c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08320f9c);
}

extern const CHBTraceInfo trace083216c0 __asm__("d_09cd8bf4");
extern const char name083216c0[] __asm__("s_0948890c");
void staticInit083216c0(int initialize, int priority) __asm__("FUN_083216bc");

void staticInit083216c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083216c0, name083216c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083216c0);
}

extern const CHBTraceInfo trace0832bf44 __asm__("d_09cd8c94");
extern const char name0832bf44[] __asm__("s_09489778");
void staticInit0832bf44(int initialize, int priority) __asm__("FUN_0832bf40");

void staticInit0832bf44(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0832bf44, name0832bf44);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0832bf44);
}

extern const CHBTraceInfo trace0832ccf4 __asm__("d_09cd8cb4");
extern const char name0832ccf4[] __asm__("s_09489884");
void staticInit0832ccf4(int initialize, int priority) __asm__("FUN_0832ccf0");

void staticInit0832ccf4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0832ccf4, name0832ccf4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0832ccf4);
}

extern const CHBTraceInfo trace08351a58 __asm__("d_09cd8e88");
extern const char name08351a58[] __asm__("s_0949153c");
void staticInit08351a58(int initialize, int priority) __asm__("FUN_08351a54");

void staticInit08351a58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08351a58, name08351a58);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08351a58);
}

extern const CHBTraceInfo trace08354bd4 __asm__("d_09cd8ea4");
extern const char name08354bd4[] __asm__("s_09491ca8");
void staticInit08354bd4(int initialize, int priority) __asm__("FUN_08354bd0");

void staticInit08354bd4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08354bd4, name08354bd4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08354bd4);
}

extern const CHBTraceInfo trace083a3874 __asm__("d_09cd9820");
extern const char name083a3874[] __asm__("s_094eaa84");
void staticInit083a3874(int initialize, int priority) __asm__("FUN_083a3870");

void staticInit083a3874(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a3874, name083a3874);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a3874);
}

extern const CHBTraceInfo trace083a3934 __asm__("d_09cd9824");
extern const char name083a3934[] __asm__("s_094eaaa4");
void staticInit083a3934(int initialize, int priority) __asm__("FUN_083a3930");

void staticInit083a3934(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a3934, name083a3934);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a3934);
}

extern const CHBTraceInfo trace083a3a10 __asm__("d_09cd9828");
extern const char name083a3a10[] __asm__("s_094eaad0");
void staticInit083a3a10(int initialize, int priority) __asm__("FUN_083a3a0c");

void staticInit083a3a10(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a3a10, name083a3a10);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a3a10);
}

extern const CHBTraceInfo trace083a3aec __asm__("d_09cd982c");
extern const char name083a3aec[] __asm__("s_094eaaec");
void staticInit083a3aec(int initialize, int priority) __asm__("FUN_083a3ae8");

void staticInit083a3aec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a3aec, name083a3aec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a3aec);
}

extern const CHBTraceInfo trace083a3bac __asm__("d_09cd9830");
extern const char name083a3bac[] __asm__("s_094eab08");
void staticInit083a3bac(int initialize, int priority) __asm__("FUN_083a3ba8");

void staticInit083a3bac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a3bac, name083a3bac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a3bac);
}

extern const CHBTraceInfo trace083a3c7c __asm__("d_09cd9834");
extern const char name083a3c7c[] __asm__("s_094eab28");
void staticInit083a3c7c(int initialize, int priority) __asm__("FUN_083a3c78");

void staticInit083a3c7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a3c7c, name083a3c7c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a3c7c);
}

extern const CHBTraceInfo trace083a3d3c __asm__("d_09cd9838");
extern const char name083a3d3c[] __asm__("s_094eab48");
void staticInit083a3d3c(int initialize, int priority) __asm__("FUN_083a3d38");

void staticInit083a3d3c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a3d3c, name083a3d3c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a3d3c);
}

extern const CHBTraceInfo trace083a3dfc __asm__("d_09cd983c");
extern const char name083a3dfc[] __asm__("s_094eab68");
void staticInit083a3dfc(int initialize, int priority) __asm__("FUN_083a3df8");

void staticInit083a3dfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a3dfc, name083a3dfc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a3dfc);
}

extern const CHBTraceInfo trace083a3ebc __asm__("d_09cd9840");
extern const char name083a3ebc[] __asm__("s_094eab88");
void staticInit083a3ebc(int initialize, int priority) __asm__("FUN_083a3eb8");

void staticInit083a3ebc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a3ebc, name083a3ebc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a3ebc);
}

extern const CHBTraceInfo trace083a3f7c __asm__("d_09cd9844");
extern const char name083a3f7c[] __asm__("s_094eaba8");
void staticInit083a3f7c(int initialize, int priority) __asm__("FUN_083a3f78");

void staticInit083a3f7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a3f7c, name083a3f7c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a3f7c);
}

extern const CHBTraceInfo trace083a403c __asm__("d_09cd9848");
extern const char name083a403c[] __asm__("s_094eabcc");
void staticInit083a403c(int initialize, int priority) __asm__("FUN_083a4038");

void staticInit083a403c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a403c, name083a403c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a403c);
}

extern const CHBTraceInfo trace083a40fc __asm__("d_09cd984c");
extern const char name083a40fc[] __asm__("s_094eabec");
void staticInit083a40fc(int initialize, int priority) __asm__("FUN_083a40f8");

void staticInit083a40fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a40fc, name083a40fc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a40fc);
}

extern const CHBTraceInfo trace083a41b4 __asm__("d_09cd9850");
extern const char name083a41b4[] __asm__("s_094eac04");
void staticInit083a41b4(int initialize, int priority) __asm__("FUN_083a41b0");

void staticInit083a41b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a41b4, name083a41b4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a41b4);
}

extern const CHBTraceInfo trace083a4280 __asm__("d_09cd9854");
extern const char name083a4280[] __asm__("s_094eac1c");
void staticInit083a4280(int initialize, int priority) __asm__("FUN_083a427c");

void staticInit083a4280(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4280, name083a4280);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4280);
}

extern const CHBTraceInfo trace083a433c __asm__("d_09cd9858");
extern const char name083a433c[] __asm__("s_094eac3c");
void staticInit083a433c(int initialize, int priority) __asm__("FUN_083a4338");

void staticInit083a433c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a433c, name083a433c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a433c);
}

extern const CHBTraceInfo trace083a43f8 __asm__("d_09cd985c");
extern const char name083a43f8[] __asm__("s_094eac58");
void staticInit083a43f8(int initialize, int priority) __asm__("FUN_083a43f4");

void staticInit083a43f8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a43f8, name083a43f8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a43f8);
}

extern const CHBTraceInfo trace083a44d4 __asm__("d_09cd9860");
extern const char name083a44d4[] __asm__("s_094eac80");
void staticInit083a44d4(int initialize, int priority) __asm__("FUN_083a44d0");

void staticInit083a44d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a44d4, name083a44d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a44d4);
}

extern const CHBTraceInfo trace083a4594 __asm__("d_09cd9864");
extern const char name083a4594[] __asm__("s_094eaca0");
void staticInit083a4594(int initialize, int priority) __asm__("FUN_083a4590");

void staticInit083a4594(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4594, name083a4594);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4594);
}

extern const CHBTraceInfo trace083a4654 __asm__("d_09cd9868");
extern const char name083a4654[] __asm__("s_094eacbc");
void staticInit083a4654(int initialize, int priority) __asm__("FUN_083a4650");

void staticInit083a4654(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4654, name083a4654);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4654);
}

extern const CHBTraceInfo trace083a4720 __asm__("d_09cd986c");
extern const char name083a4720[] __asm__("s_094eacdc");
void staticInit083a4720(int initialize, int priority) __asm__("FUN_083a471c");

void staticInit083a4720(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4720, name083a4720);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4720);
}

extern const CHBTraceInfo trace083a47d8 __asm__("d_09cd9870");
extern const char name083a47d8[] __asm__("s_094eacf8");
void staticInit083a47d8(int initialize, int priority) __asm__("FUN_083a47d4");

void staticInit083a47d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a47d8, name083a47d8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a47d8);
}

extern const CHBTraceInfo trace083a4890 __asm__("d_09cd9874");
extern const char name083a4890[] __asm__("s_094ead14");
void staticInit083a4890(int initialize, int priority) __asm__("FUN_083a488c");

void staticInit083a4890(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4890, name083a4890);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4890);
}

extern const CHBTraceInfo trace083a494c __asm__("d_09cd9878");
extern const char name083a494c[] __asm__("s_094ead34");
void staticInit083a494c(int initialize, int priority) __asm__("FUN_083a4948");

void staticInit083a494c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a494c, name083a494c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a494c);
}

extern const CHBTraceInfo trace083a4a1c __asm__("d_09cd987c");
extern const char name083a4a1c[] __asm__("s_094ead58");
void staticInit083a4a1c(int initialize, int priority) __asm__("FUN_083a4a18");

void staticInit083a4a1c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4a1c, name083a4a1c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4a1c);
}

extern const CHBTraceInfo trace083a4ad8 __asm__("d_09cd9880");
extern const char name083a4ad8[] __asm__("s_094ead78");
void staticInit083a4ad8(int initialize, int priority) __asm__("FUN_083a4ad4");

void staticInit083a4ad8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4ad8, name083a4ad8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4ad8);
}

extern const CHBTraceInfo trace083a4bd0 __asm__("d_09cd9884");
extern const char name083a4bd0[] __asm__("s_094ead94");
void staticInit083a4bd0(int initialize, int priority) __asm__("FUN_083a4bcc");

void staticInit083a4bd0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4bd0, name083a4bd0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4bd0);
}

extern const CHBTraceInfo trace083a4cd8 __asm__("d_09cd9888");
extern const char name083a4cd8[] __asm__("s_094eadb0");
void staticInit083a4cd8(int initialize, int priority) __asm__("FUN_083a4cd4");

void staticInit083a4cd8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4cd8, name083a4cd8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4cd8);
}

extern const CHBTraceInfo trace083a4ddc __asm__("d_09cd988c");
extern const char name083a4ddc[] __asm__("s_094eadd0");
void staticInit083a4ddc(int initialize, int priority) __asm__("FUN_083a4dd8");

void staticInit083a4ddc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4ddc, name083a4ddc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4ddc);
}

extern const CHBTraceInfo trace083a4ee8 __asm__("d_09cd9890");
extern const char name083a4ee8[] __asm__("s_094eadec");
void staticInit083a4ee8(int initialize, int priority) __asm__("FUN_083a4ee4");

void staticInit083a4ee8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4ee8, name083a4ee8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4ee8);
}

extern const CHBTraceInfo trace083a4fc4 __asm__("d_09cd9894");
extern const char name083a4fc4[] __asm__("s_094eae10");
void staticInit083a4fc4(int initialize, int priority) __asm__("FUN_083a4fc0");

void staticInit083a4fc4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a4fc4, name083a4fc4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a4fc4);
}

extern const CHBTraceInfo trace083a5090 __asm__("d_09cd9898");
extern const char name083a5090[] __asm__("s_094eae30");
void staticInit083a5090(int initialize, int priority) __asm__("FUN_083a508c");

void staticInit083a5090(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5090, name083a5090);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5090);
}

extern const CHBTraceInfo trace083a5158 __asm__("d_09cd989c");
extern const char name083a5158[] __asm__("s_094eae4c");
void staticInit083a5158(int initialize, int priority) __asm__("FUN_083a5154");

void staticInit083a5158(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5158, name083a5158);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5158);
}

extern const CHBTraceInfo trace083a5264 __asm__("d_09cd98a0");
extern const char name083a5264[] __asm__("s_094eae6c");
void staticInit083a5264(int initialize, int priority) __asm__("FUN_083a5260");

void staticInit083a5264(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5264, name083a5264);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5264);
}

extern const CHBTraceInfo trace083a5378 __asm__("d_09cd98a4");
extern const char name083a5378[] __asm__("s_094eae8c");
void staticInit083a5378(int initialize, int priority) __asm__("FUN_083a5374");

void staticInit083a5378(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5378, name083a5378);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5378);
}

extern const CHBTraceInfo trace083a5464 __asm__("d_09cd98a8");
extern const char name083a5464[] __asm__("s_094eaea8");
void staticInit083a5464(int initialize, int priority) __asm__("FUN_083a5460");

void staticInit083a5464(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5464, name083a5464);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5464);
}

extern const CHBTraceInfo trace083a5544 __asm__("d_09cd98ac");
extern const char name083a5544[] __asm__("s_094eaec4");
void staticInit083a5544(int initialize, int priority) __asm__("FUN_083a5540");

void staticInit083a5544(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5544, name083a5544);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5544);
}

extern const CHBTraceInfo trace083a5614 __asm__("d_09cd98b0");
extern const char name083a5614[] __asm__("s_094eaedc");
void staticInit083a5614(int initialize, int priority) __asm__("FUN_083a5610");

void staticInit083a5614(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5614, name083a5614);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5614);
}

extern const CHBTraceInfo trace083a56e0 __asm__("d_09cd98b4");
extern const char name083a56e0[] __asm__("s_094eaef0");
void staticInit083a56e0(int initialize, int priority) __asm__("FUN_083a56dc");

void staticInit083a56e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a56e0, name083a56e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a56e0);
}

extern const CHBTraceInfo trace083a57c4 __asm__("d_09cd98b8");
extern const char name083a57c4[] __asm__("s_094eaf14");
void staticInit083a57c4(int initialize, int priority) __asm__("FUN_083a57c0");

void staticInit083a57c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a57c4, name083a57c4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a57c4);
}

extern const CHBTraceInfo trace083a5894 __asm__("d_09cd98bc");
extern const char name083a5894[] __asm__("s_094eaf30");
void staticInit083a5894(int initialize, int priority) __asm__("FUN_083a5890");

void staticInit083a5894(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5894, name083a5894);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5894);
}

extern const CHBTraceInfo trace083a5950 __asm__("d_09cd98c0");
extern const char name083a5950[] __asm__("s_094eaf4c");
void staticInit083a5950(int initialize, int priority) __asm__("FUN_083a594c");

void staticInit083a5950(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5950, name083a5950);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5950);
}

extern const CHBTraceInfo trace083a5a08 __asm__("d_09cd98c4");
extern const char name083a5a08[] __asm__("s_094eaf68");
void staticInit083a5a08(int initialize, int priority) __asm__("FUN_083a5a04");

void staticInit083a5a08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5a08, name083a5a08);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5a08);
}

extern const CHBTraceInfo trace083a5ac4 __asm__("d_09cd98c8");
extern const char name083a5ac4[] __asm__("s_094eaf84");
void staticInit083a5ac4(int initialize, int priority) __asm__("FUN_083a5ac0");

void staticInit083a5ac4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5ac4, name083a5ac4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5ac4);
}

extern const CHBTraceInfo trace083a5b7c __asm__("d_09cd98cc");
extern const char name083a5b7c[] __asm__("s_094eafa0");
void staticInit083a5b7c(int initialize, int priority) __asm__("FUN_083a5b78");

void staticInit083a5b7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5b7c, name083a5b7c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5b7c);
}

extern const CHBTraceInfo trace083a5c68 __asm__("d_09cd98d0");
extern const char name083a5c68[] __asm__("s_094eafbc");
void staticInit083a5c68(int initialize, int priority) __asm__("FUN_083a5c64");

void staticInit083a5c68(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5c68, name083a5c68);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5c68);
}

extern const CHBTraceInfo trace083a5d50 __asm__("d_09cd98d4");
extern const char name083a5d50[] __asm__("s_094eafe4");
void staticInit083a5d50(int initialize, int priority) __asm__("FUN_083a5d4c");

void staticInit083a5d50(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5d50, name083a5d50);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5d50);
}

extern const CHBTraceInfo trace083a5e20 __asm__("d_09cd98d8");
extern const char name083a5e20[] __asm__("s_094eb004");
void staticInit083a5e20(int initialize, int priority) __asm__("FUN_083a5e1c");

void staticInit083a5e20(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5e20, name083a5e20);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5e20);
}

extern const CHBTraceInfo trace083a5edc __asm__("d_09cd98dc");
extern const char name083a5edc[] __asm__("s_094eb02c");
void staticInit083a5edc(int initialize, int priority) __asm__("FUN_083a5ed8");

void staticInit083a5edc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5edc, name083a5edc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5edc);
}

extern const CHBTraceInfo trace083a5f98 __asm__("d_09cd98e0");
extern const char name083a5f98[] __asm__("s_094eb048");
void staticInit083a5f98(int initialize, int priority) __asm__("FUN_083a5f94");

void staticInit083a5f98(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a5f98, name083a5f98);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a5f98);
}

extern const CHBTraceInfo trace083a6094 __asm__("d_09cd98e4");
extern const char name083a6094[] __asm__("s_094eb068");
void staticInit083a6094(int initialize, int priority) __asm__("FUN_083a6090");

void staticInit083a6094(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083a6094, name083a6094);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083a6094);
}

extern const CHBTraceInfo trace083cfcac __asm__("d_09cd9f74");
extern const char name083cfcac[] __asm__("s_094f79fc");
void staticInit083cfcac(int initialize, int priority) __asm__("FUN_083cfca8");

void staticInit083cfcac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083cfcac, name083cfcac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083cfcac);
}

extern const CHBTraceInfo trace083d5c38 __asm__("d_09cda0f0");
extern const char name083d5c38[] __asm__("s_094f9320");
void staticInit083d5c38(int initialize, int priority) __asm__("FUN_083d5c34");

void staticInit083d5c38(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083d5c38, name083d5c38);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083d5c38);
}

extern const CHBTraceInfo trace083e3124 __asm__("d_09cda784");
extern const char name083e3124[] __asm__("s_094fdb2c");
void staticInit083e3124(int initialize, int priority) __asm__("FUN_083e3120");

void staticInit083e3124(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083e3124, name083e3124);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083e3124);
}

extern const CHBTraceInfo trace083e3420 __asm__("d_09cda788");
extern const char name083e3420[] __asm__("s_094fdb7c");
void staticInit083e3420(int initialize, int priority) __asm__("FUN_083e341c");

void staticInit083e3420(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083e3420, name083e3420);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083e3420);
}

extern const CHBTraceInfo trace083e80d8 __asm__("d_09cdaacc");
extern const char name083e80d8[] __asm__("s_094fef88");
void staticInit083e80d8(int initialize, int priority) __asm__("FUN_083e80d4");

void staticInit083e80d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083e80d8, name083e80d8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083e80d8);
}

extern const CHBTraceInfo trace083e85fc __asm__("d_09cdaad0");
extern const char name083e85fc[] __asm__("s_094ff1e4");
void staticInit083e85fc(int initialize, int priority) __asm__("FUN_083e85f8");

void staticInit083e85fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083e85fc, name083e85fc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083e85fc);
}

extern const CHBTraceInfo trace083e995c __asm__("d_09cdaaf8");
extern const char name083e995c[] __asm__("s_094ffb44");
void staticInit083e995c(int initialize, int priority) __asm__("FUN_083e9958");

void staticInit083e995c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083e995c, name083e995c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083e995c);
}

extern const CHBTraceInfo trace083e9aa4 __asm__("d_09cdaafc");
extern const char name083e9aa4[] __asm__("s_094ffb68");
void staticInit083e9aa4(int initialize, int priority) __asm__("FUN_083e9aa0");

void staticInit083e9aa4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083e9aa4, name083e9aa4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083e9aa4);
}

extern const CHBTraceInfo trace083ea748 __asm__("d_09cdab0c");
extern const char name083ea748[] __asm__("s_09500044");
void staticInit083ea748(int initialize, int priority) __asm__("FUN_083ea744");

void staticInit083ea748(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083ea748, name083ea748);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083ea748);
}

extern const CHBTraceInfo trace083ffe28 __asm__("d_09cdb3d4");
extern const char name083ffe28[] __asm__("s_09505644");
void staticInit083ffe28(int initialize, int priority) __asm__("FUN_083ffe24");

void staticInit083ffe28(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace083ffe28, name083ffe28);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace083ffe28);
}

extern const CHBTraceInfo trace08402f40 __asm__("d_09cdb3fc");
extern const char name08402f40[] __asm__("s_09505c44");
void staticInit08402f40(int initialize, int priority) __asm__("FUN_08402f3c");

void staticInit08402f40(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08402f40, name08402f40);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08402f40);
}

extern const CHBTraceInfo trace084072c0 __asm__("d_09cdb418");
extern const char name084072c0[] __asm__("s_09506654");
void staticInit084072c0(int initialize, int priority) __asm__("FUN_084072bc");

void staticInit084072c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace084072c0, name084072c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace084072c0);
}

extern const CHBTraceInfo trace0844aba0 __asm__("d_09cdc3a4");
extern const char name0844aba0[] __asm__("s_0951b7ac");
void staticInit0844aba0(int initialize, int priority) __asm__("FUN_0844ab9c");

void staticInit0844aba0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0844aba0, name0844aba0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0844aba0);
}

extern const CHBTraceInfo trace0844d754 __asm__("d_09cdc3f4");
extern const char name0844d754[] __asm__("s_0951b9e8");
void staticInit0844d754(int initialize, int priority) __asm__("FUN_0844d750");

void staticInit0844d754(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0844d754, name0844d754);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0844d754);
}

extern const CHBTraceInfo trace0844f0f8 __asm__("d_09cdc444");
extern const char name0844f0f8[] __asm__("s_0951bbac");
void staticInit0844f0f8(int initialize, int priority) __asm__("FUN_0844f0f4");

void staticInit0844f0f8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0844f0f8, name0844f0f8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0844f0f8);
}

extern const CHBTraceInfo trace08451ce4 __asm__("d_09cdc494");
extern const char name08451ce4[] __asm__("s_0951befc");
void staticInit08451ce4(int initialize, int priority) __asm__("FUN_08451ce0");

void staticInit08451ce4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08451ce4, name08451ce4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08451ce4);
}

extern const CHBTraceInfo trace084531fc __asm__("d_09cdc4e4");
extern const char name084531fc[] __asm__("s_0951c088");
void staticInit084531fc(int initialize, int priority) __asm__("FUN_084531f8");

void staticInit084531fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace084531fc, name084531fc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace084531fc);
}

extern const CHBTraceInfo trace08454bd8 __asm__("d_09cdc534");
extern const char name08454bd8[] __asm__("s_0951c2c8");
void staticInit08454bd8(int initialize, int priority) __asm__("FUN_08454bd4");

void staticInit08454bd8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08454bd8, name08454bd8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08454bd8);
}

extern const CHBTraceInfo trace084568d4 __asm__("d_09cdc584");
extern const char name084568d4[] __asm__("s_0951c4b4");
void staticInit084568d4(int initialize, int priority) __asm__("FUN_084568d0");

void staticInit084568d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace084568d4, name084568d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace084568d4);
}

extern const CHBTraceInfo trace08459b10 __asm__("d_09cdc5d4");
extern const char name08459b10[] __asm__("s_0951c720");
void staticInit08459b10(int initialize, int priority) __asm__("FUN_08459b0c");

void staticInit08459b10(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08459b10, name08459b10);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08459b10);
}

extern const CHBTraceInfo trace0845ce64 __asm__("d_09cdc624");
extern const char name0845ce64[] __asm__("s_0951c9b4");
void staticInit0845ce64(int initialize, int priority) __asm__("FUN_0845ce60");

void staticInit0845ce64(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0845ce64, name0845ce64);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0845ce64);
}

extern const CHBTraceInfo trace0845f2b4 __asm__("d_09cdc674");
extern const char name0845f2b4[] __asm__("s_0951cbb0");
void staticInit0845f2b4(int initialize, int priority) __asm__("FUN_0845f2b0");

void staticInit0845f2b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0845f2b4, name0845f2b4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0845f2b4);
}

extern const CHBTraceInfo trace08463310 __asm__("d_09cdc6c4");
extern const char name08463310[] __asm__("s_0951cf14");
void staticInit08463310(int initialize, int priority) __asm__("FUN_0846330c");

void staticInit08463310(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08463310, name08463310);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08463310);
}

extern const CHBTraceInfo trace08466880 __asm__("d_09cdc714");
extern const char name08466880[] __asm__("s_0951d1a8");
void staticInit08466880(int initialize, int priority) __asm__("FUN_0846687c");

void staticInit08466880(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08466880, name08466880);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08466880);
}

extern const CHBTraceInfo trace08469024 __asm__("d_09cdc774");
extern const char name08469024[] __asm__("s_0951d420");
void staticInit08469024(int initialize, int priority) __asm__("FUN_08469020");

void staticInit08469024(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08469024, name08469024);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08469024);
}

extern const CHBTraceInfo trace08470b74 __asm__("d_09cdc814");
extern const char name08470b74[] __asm__("s_0951da08");
void staticInit08470b74(int initialize, int priority) __asm__("FUN_08470b70");

void staticInit08470b74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08470b74, name08470b74);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08470b74);
}

extern const CHBTraceInfo trace08473080 __asm__("d_09cdc860");
extern const char name08473080[] __asm__("s_0951db9c");
void staticInit08473080(int initialize, int priority) __asm__("FUN_0847307c");

void staticInit08473080(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08473080, name08473080);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08473080);
}

extern const CHBTraceInfo trace08479094 __asm__("d_09cdc8b0");
extern const char name08479094[] __asm__("s_0951df1c");
void staticInit08479094(int initialize, int priority) __asm__("FUN_08479090");

void staticInit08479094(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08479094, name08479094);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08479094);
}

extern const CHBTraceInfo trace0848b2f4 __asm__("d_09cdcfd0");
extern const char name0848b2f4[] __asm__("s_09523908");
void staticInit0848b2f4(int initialize, int priority) __asm__("FUN_0848b2f0");

void staticInit0848b2f4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0848b2f4, name0848b2f4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0848b2f4);
}

extern const CHBTraceInfo trace0848d260 __asm__("d_09cdd01c");
extern const char name0848d260[] __asm__("s_09523b44");
void staticInit0848d260(int initialize, int priority) __asm__("FUN_0848d25c");

void staticInit0848d260(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0848d260, name0848d260);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0848d260);
}

extern const CHBTraceInfo trace084c9b44 __asm__("d_09cde9a8");
extern const char name084c9b44[] __asm__("s_0953c41c");
void staticInit084c9b44(int initialize, int priority) __asm__("FUN_084c9b40");

void staticInit084c9b44(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace084c9b44, name084c9b44);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace084c9b44);
}

extern const CHBTraceInfo trace084cf968 __asm__("d_09cdea48");
extern const char name084cf968[] __asm__("s_0953c9b0");
void staticInit084cf968(int initialize, int priority) __asm__("FUN_084cf964");

void staticInit084cf968(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace084cf968, name084cf968);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace084cf968);
}

extern const CHBTraceInfo trace084d94e8 __asm__("d_09cdeac0");
extern const char name084d94e8[] __asm__("s_0953d25c");
void staticInit084d94e8(int initialize, int priority) __asm__("FUN_084d94e4");

void staticInit084d94e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace084d94e8, name084d94e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace084d94e8);
}

extern const CHBTraceInfo trace0851651c __asm__("d_09cdf4a0");
extern const char name0851651c[] __asm__("s_09549c2c");
void staticInit0851651c(int initialize, int priority) __asm__("FUN_08516518");

void staticInit0851651c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0851651c, name0851651c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0851651c);
}

extern const CHBTraceInfo trace08521e94 __asm__("d_09cdf5c4");
extern const char name08521e94[] __asm__("s_0954e028");
void staticInit08521e94(int initialize, int priority) __asm__("FUN_08521e90");

void staticInit08521e94(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08521e94, name08521e94);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08521e94);
}

extern const CHBTraceInfo trace0852502c __asm__("d_09cdf628");
extern const char name0852502c[] __asm__("s_0954f08c");
void staticInit0852502c(int initialize, int priority) __asm__("FUN_08525028");

void staticInit0852502c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0852502c, name0852502c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0852502c);
}

extern const CHBTraceInfo trace085280c0 __asm__("d_09cdf6a0");
extern const char name085280c0[] __asm__("s_0954f3cc");
void staticInit085280c0(int initialize, int priority) __asm__("FUN_085280bc");

void staticInit085280c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace085280c0, name085280c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace085280c0);
}

extern const CHBTraceInfo trace08529f80 __asm__("d_09cdf6f0");
extern const char name08529f80[] __asm__("s_0954f660");
void staticInit08529f80(int initialize, int priority) __asm__("FUN_08529f7c");

void staticInit08529f80(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08529f80, name08529f80);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08529f80);
}

extern const CHBTraceInfo trace0852b48c __asm__("d_09cdf73c");
extern const char name0852b48c[] __asm__("s_0954f860");
void staticInit0852b48c(int initialize, int priority) __asm__("FUN_0852b488");

void staticInit0852b48c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0852b48c, name0852b48c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0852b48c);
}

extern const CHBTraceInfo trace0852d034 __asm__("d_09cdf788");
extern const char name0852d034[] __asm__("s_0954fb2c");
void staticInit0852d034(int initialize, int priority) __asm__("FUN_0852d030");

void staticInit0852d034(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0852d034, name0852d034);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0852d034);
}

extern const CHBTraceInfo trace08533898 __asm__("d_09cdfa38");
extern const char name08533898[] __asm__("s_09551e0c");
void staticInit08533898(int initialize, int priority) __asm__("FUN_08533894");

void staticInit08533898(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08533898, name08533898);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08533898);
}

extern const CHBTraceInfo trace08538944 __asm__("d_09cdfb68");
extern const char name08538944[] __asm__("s_09553408");
void staticInit08538944(int initialize, int priority) __asm__("FUN_08538940");

void staticInit08538944(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08538944, name08538944);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08538944);
}

extern const CHBTraceInfo trace08540514 __asm__("d_09cdfd08");
extern const char name08540514[] __asm__("s_095544d8");
void staticInit08540514(int initialize, int priority) __asm__("FUN_08540510");

void staticInit08540514(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08540514, name08540514);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08540514);
}

extern const CHBTraceInfo trace08542624 __asm__("d_09cdfe1c");
extern const char name08542624[] __asm__("s_09554b40");
void staticInit08542624(int initialize, int priority) __asm__("FUN_08542620");

void staticInit08542624(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08542624, name08542624);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08542624);
}

extern const CHBTraceInfo trace08542d50 __asm__("d_09cdfe28");
extern const char name08542d50[] __asm__("s_09554bc4");
void staticInit08542d50(int initialize, int priority) __asm__("FUN_08542d4c");

void staticInit08542d50(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08542d50, name08542d50);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08542d50);
}

extern const CHBTraceInfo trace0856d69c __asm__("d_09ce0894");
extern const char name0856d69c[] __asm__("s_09562cc8");
void staticInit0856d69c(int initialize, int priority) __asm__("FUN_0856d698");

void staticInit0856d69c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0856d69c, name0856d69c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0856d69c);
}

extern const CHBTraceInfo trace085a317c __asm__("d_09ce1474");
extern const char name085a317c[] __asm__("s_095789d0");
void staticInit085a317c(int initialize, int priority) __asm__("FUN_085a3178");

void staticInit085a317c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace085a317c, name085a317c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace085a317c);
}

extern const CHBTraceInfo trace085def38 __asm__("d_09ce1d38");
extern const char name085def38[] __asm__("s_09592c14");
void staticInit085def38(int initialize, int priority) __asm__("FUN_085def34");

void staticInit085def38(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace085def38, name085def38);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace085def38);
}

extern const CHBTraceInfo trace085df35c __asm__("d_09ce1d3c");
extern const char name085df35c[] __asm__("s_09592c80");
void staticInit085df35c(int initialize, int priority) __asm__("FUN_085df358");

void staticInit085df35c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace085df35c, name085df35c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace085df35c);
}

extern const CHBTraceInfo trace085e5ed0 __asm__("d_09ce1f6c");
extern const char name085e5ed0[] __asm__("s_09594ff0");
void staticInit085e5ed0(int initialize, int priority) __asm__("FUN_085e5ecc");

void staticInit085e5ed0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace085e5ed0, name085e5ed0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace085e5ed0);
}

extern const CHBTraceInfo trace085f3e4c __asm__("d_09ce2854");
extern const char name085f3e4c[] __asm__("s_0959a3b4");
void staticInit085f3e4c(int initialize, int priority) __asm__("FUN_085f3e48");

void staticInit085f3e4c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace085f3e4c, name085f3e4c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace085f3e4c);
}

extern const CHBTraceInfo trace085f63d8 __asm__("d_09ce28a4");
extern const char name085f63d8[] __asm__("s_0959a6fc");
void staticInit085f63d8(int initialize, int priority) __asm__("FUN_085f63d4");

void staticInit085f63d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace085f63d8, name085f63d8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace085f63d8);
}

extern const CHBTraceInfo trace085fd0ac __asm__("d_09ce2b28");
extern const char name085fd0ac[] __asm__("s_0959be94");
void staticInit085fd0ac(int initialize, int priority) __asm__("FUN_085fd0a8");

void staticInit085fd0ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace085fd0ac, name085fd0ac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace085fd0ac);
}

extern const CHBTraceInfo trace0860064c __asm__("d_09ce2d70");
extern const char name0860064c[] __asm__("s_0959e3b8");
void staticInit0860064c(int initialize, int priority) __asm__("FUN_08600648");

void staticInit0860064c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0860064c, name0860064c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0860064c);
}

extern const CHBTraceInfo trace08608eb4 __asm__("d_09ce30e4");
extern const char name08608eb4[] __asm__("s_095a4ff4");
void staticInit08608eb4(int initialize, int priority) __asm__("FUN_08608eb0");

void staticInit08608eb4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08608eb4, name08608eb4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08608eb4);
}

extern const CHBTraceInfo trace0863a3c8 __asm__("d_09ce3504");
extern const char name0863a3c8[] __asm__("s_095af2a0");
void staticInit0863a3c8(int initialize, int priority) __asm__("FUN_0863a3c4");

void staticInit0863a3c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0863a3c8, name0863a3c8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0863a3c8);
}

extern const CHBTraceInfo trace0864c3bc __asm__("d_09ce365c");
extern const char name0864c3bc[] __asm__("s_095b1a24");
void staticInit0864c3bc(int initialize, int priority) __asm__("FUN_0864c3b8");

void staticInit0864c3bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0864c3bc, name0864c3bc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0864c3bc);
}

extern const CHBTraceInfo trace086990e0 __asm__("d_09ce4838");
extern const char name086990e0[] __asm__("s_095be4f0");
void staticInit086990e0(int initialize, int priority) __asm__("FUN_086990dc");

void staticInit086990e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace086990e0, name086990e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace086990e0);
}

extern const CHBTraceInfo trace0869da60 __asm__("d_09ce4914");
extern const char name0869da60[] __asm__("s_095bf290");
void staticInit0869da60(int initialize, int priority) __asm__("FUN_0869da5c");

void staticInit0869da60(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0869da60, name0869da60);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0869da60);
}

extern const CHBTraceInfo trace0869dba0 __asm__("d_09ce4918");
extern const char name0869dba0[] __asm__("s_095bf2d4");
void staticInit0869dba0(int initialize, int priority) __asm__("FUN_0869db9c");

void staticInit0869dba0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0869dba0, name0869dba0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0869dba0);
}

extern const CHBTraceInfo trace086a9258 __asm__("d_09ce4bd4");
extern const char name086a9258[] __asm__("s_095c1c4c");
void staticInit086a9258(int initialize, int priority) __asm__("FUN_086a9254");

void staticInit086a9258(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace086a9258, name086a9258);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace086a9258);
}

extern const CHBTraceInfo trace086b37e0 __asm__("d_09ce5078");
extern const char name086b37e0[] __asm__("s_095c5798");
void staticInit086b37e0(int initialize, int priority) __asm__("FUN_086b37dc");

void staticInit086b37e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace086b37e0, name086b37e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace086b37e0);
}

extern const CHBTraceInfo trace086b38c8 __asm__("d_09ce507c");
extern const char name086b38c8[] __asm__("s_095c57b8");
void staticInit086b38c8(int initialize, int priority) __asm__("FUN_086b38c4");

void staticInit086b38c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace086b38c8, name086b38c8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace086b38c8);
}

extern const CHBTraceInfo trace086c01e0 __asm__("d_09ce5190");
extern const char name086c01e0[] __asm__("s_095c6a30");
void staticInit086c01e0(int initialize, int priority) __asm__("FUN_086c01dc");

void staticInit086c01e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace086c01e0, name086c01e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace086c01e0);
}

extern const CHBTraceInfo trace086c3ec0 __asm__("d_09ce51e0");
extern const char name086c3ec0[] __asm__("s_095c6e6c");
void staticInit086c3ec0(int initialize, int priority) __asm__("FUN_086c3ebc");

void staticInit086c3ec0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace086c3ec0, name086c3ec0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace086c3ec0);
}

extern const CHBTraceInfo trace086ddb90 __asm__("d_09ce57ac");
extern const char name086ddb90[] __asm__("s_095ccfe8");
void staticInit086ddb90(int initialize, int priority) __asm__("FUN_086ddb8c");

void staticInit086ddb90(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace086ddb90, name086ddb90);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace086ddb90);
}

extern const CHBTraceInfo trace086ea50c __asm__("d_09cf58ac");
extern const char name086ea50c[] __asm__("s_095cec2c");
void staticInit086ea50c(int initialize, int priority) __asm__("FUN_086ea508");

void staticInit086ea50c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace086ea50c, name086ea50c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace086ea50c);
}

extern const CHBTraceInfo trace086eb250 __asm__("d_09cf58b0");
extern const char name086eb250[] __asm__("s_095ced60");
void staticInit086eb250(int initialize, int priority) __asm__("FUN_086eb24c");

void staticInit086eb250(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace086eb250, name086eb250);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace086eb250);
}

extern const CHBTraceInfo trace086f4df0 __asm__("d_09cf5bc8");
extern const char name086f4df0[] __asm__("s_095d1de0");
void staticInit086f4df0(int initialize, int priority) __asm__("FUN_086f4dec");

void staticInit086f4df0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace086f4df0, name086f4df0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace086f4df0);
}

extern const CHBTraceInfo trace08706124 __asm__("d_09cf6300");
extern const char name08706124[] __asm__("s_095d74ac");
void staticInit08706124(int initialize, int priority) __asm__("FUN_08706120");

void staticInit08706124(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08706124, name08706124);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08706124);
}

extern const CHBTraceInfo trace08707068 __asm__("d_09cf634c");
extern const char name08707068[] __asm__("s_095d762c");
void staticInit08707068(int initialize, int priority) __asm__("FUN_08707064");

void staticInit08707068(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08707068, name08707068);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08707068);
}

extern const CHBTraceInfo trace0870897c __asm__("d_09cf639c");
extern const char name0870897c[] __asm__("s_095d77f0");
void staticInit0870897c(int initialize, int priority) __asm__("FUN_08708978");

void staticInit0870897c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0870897c, name0870897c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0870897c);
}

extern const CHBTraceInfo trace087147e8 __asm__("d_09cf63ec");
extern const char name087147e8[] __asm__("s_095d803c");
void staticInit087147e8(int initialize, int priority) __asm__("FUN_087147e4");

void staticInit087147e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace087147e8, name087147e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace087147e8);
}

extern const CHBTraceInfo trace0871a510 __asm__("d_09cf6438");
extern const char name0871a510[] __asm__("s_095d83f8");
void staticInit0871a510(int initialize, int priority) __asm__("FUN_0871a50c");

void staticInit0871a510(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0871a510, name0871a510);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0871a510);
}

extern const CHBTraceInfo trace0871e6e8 __asm__("d_09cf64d0");
extern const char name0871e6e8[] __asm__("s_095d8838");
void staticInit0871e6e8(int initialize, int priority) __asm__("FUN_0871e6e4");

void staticInit0871e6e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0871e6e8, name0871e6e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0871e6e8);
}

extern const CHBTraceInfo trace08721c84 __asm__("d_09cf6520");
extern const char name08721c84[] __asm__("s_095d8c00");
void staticInit08721c84(int initialize, int priority) __asm__("FUN_08721c80");

void staticInit08721c84(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08721c84, name08721c84);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08721c84);
}

extern const CHBTraceInfo trace087247c0 __asm__("d_09cf6570");
extern const char name087247c0[] __asm__("s_095d8f08");
void staticInit087247c0(int initialize, int priority) __asm__("FUN_087247bc");

void staticInit087247c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace087247c0, name087247c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace087247c0);
}

extern const CHBTraceInfo trace08727454 __asm__("d_09cf65c0");
extern const char name08727454[] __asm__("s_095d91ec");
void staticInit08727454(int initialize, int priority) __asm__("FUN_08727450");

void staticInit08727454(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08727454, name08727454);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08727454);
}

extern const CHBTraceInfo trace0872d198 __asm__("d_09cf6610");
extern const char name0872d198[] __asm__("s_095d9778");
void staticInit0872d198(int initialize, int priority) __asm__("FUN_0872d194");

void staticInit0872d198(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0872d198, name0872d198);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0872d198);
}

extern const CHBTraceInfo trace08733f3c __asm__("d_09cf6684");
extern const char name08733f3c[] __asm__("s_095d9ce8");
void staticInit08733f3c(int initialize, int priority) __asm__("FUN_08733f38");

void staticInit08733f3c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08733f3c, name08733f3c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08733f3c);
}

extern const CHBTraceInfo trace087691b0 __asm__("d_09cf76c8");
extern const char name087691b0[] __asm__("s_095e5468");
void staticInit087691b0(int initialize, int priority) __asm__("FUN_087691ac");

void staticInit087691b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace087691b0, name087691b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace087691b0);
}

extern const CHBTraceInfo trace0876c420 __asm__("d_09cf7718");
extern const char name0876c420[] __asm__("s_095e5804");
void staticInit0876c420(int initialize, int priority) __asm__("FUN_0876c41c");

void staticInit0876c420(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0876c420, name0876c420);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0876c420);
}

extern const CHBTraceInfo trace0881e6f4 __asm__("d_09cfc734");
extern const char name0881e6f4[] __asm__("s_09657214");
void staticInit0881e6f4(int initialize, int priority) __asm__("FUN_0881e6f0");

void staticInit0881e6f4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0881e6f4, name0881e6f4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0881e6f4);
}

extern const CHBTraceInfo trace08884d58 __asm__("d_09cff6cc");
extern const char name08884d58[] __asm__("s_09683ab0");
void staticInit08884d58(int initialize, int priority) __asm__("FUN_08884d54");

void staticInit08884d58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08884d58, name08884d58);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08884d58);
}

extern const CHBTraceInfo trace088a8df8 __asm__("d_09d002b8");
extern const char name088a8df8[] __asm__("s_09691ea0");
void staticInit088a8df8(int initialize, int priority) __asm__("FUN_088a8df4");

void staticInit088a8df8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace088a8df8, name088a8df8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace088a8df8);
}

extern const CHBTraceInfo trace088d30dc __asm__("d_09d0185c");
extern const char name088d30dc[] __asm__("s_096a55c4");
void staticInit088d30dc(int initialize, int priority) __asm__("FUN_088d30d8");

void staticInit088d30dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace088d30dc, name088d30dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace088d30dc);
}

extern const CHBTraceInfo trace088d43a4 __asm__("d_09d018ac");
extern const char name088d43a4[] __asm__("s_096a57b8");
void staticInit088d43a4(int initialize, int priority) __asm__("FUN_088d43a0");

void staticInit088d43a4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace088d43a4, name088d43a4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace088d43a4);
}

extern const CHBTraceInfo trace088d5590 __asm__("d_09d01968");
extern const char name088d5590[] __asm__("s_096a5eb8");
void staticInit088d5590(int initialize, int priority) __asm__("FUN_088d558c");

void staticInit088d5590(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace088d5590, name088d5590);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace088d5590);
}

extern const CHBTraceInfo trace088f16f0 __asm__("d_09d026d0");
extern const char name088f16f0[] __asm__("s_096b1044");
void staticInit088f16f0(int initialize, int priority) __asm__("FUN_088f16ec");

void staticInit088f16f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace088f16f0, name088f16f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace088f16f0);
}

extern const CHBTraceInfo trace08955030 __asm__("d_09d04e6c");
extern const char name08955030[] __asm__("s_096e700c");
void staticInit08955030(int initialize, int priority) __asm__("FUN_0895502c");

void staticInit08955030(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08955030, name08955030);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08955030);
}

extern const CHBTraceInfo trace0895e3f0 __asm__("d_09d0526c");
extern const char name0895e3f0[] __asm__("s_096eab2c");
void staticInit0895e3f0(int initialize, int priority) __asm__("FUN_0895e3ec");

void staticInit0895e3f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0895e3f0, name0895e3f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0895e3f0);
}

extern const CHBTraceInfo trace08973a60 __asm__("d_09d05fa0");
extern const char name08973a60[] __asm__("s_096f1cb0");
void staticInit08973a60(int initialize, int priority) __asm__("FUN_08973a5c");

void staticInit08973a60(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08973a60, name08973a60);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08973a60);
}

extern const CHBTraceInfo trace08976360 __asm__("d_09d05fbc");
extern const char name08976360[] __asm__("s_096f2468");
void staticInit08976360(int initialize, int priority) __asm__("FUN_0897635c");

void staticInit08976360(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08976360, name08976360);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08976360);
}

extern const CHBTraceInfo trace0897a478 __asm__("d_09d05fd8");
extern const char name0897a478[] __asm__("s_096f31e8");
void staticInit0897a478(int initialize, int priority) __asm__("FUN_0897a474");

void staticInit0897a478(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0897a478, name0897a478);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0897a478);
}

extern const CHBTraceInfo trace089edb60 __asm__("d_09d08ea4");
extern const char name089edb60[] __asm__("s_09727dc0");
void staticInit089edb60(int initialize, int priority) __asm__("FUN_089edb5c");

void staticInit089edb60(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace089edb60, name089edb60);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace089edb60);
}

extern const CHBTraceInfo trace089eedc0 __asm__("d_09d08ed4");
extern const char name089eedc0[] __asm__("s_09727ef4");
void staticInit089eedc0(int initialize, int priority) __asm__("FUN_089eedbc");

void staticInit089eedc0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace089eedc0, name089eedc0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace089eedc0);
}

extern const CHBTraceInfo trace08c5599c __asm__("d_09d0a754");
extern const char name08c5599c[] __asm__("s_098013d4");
void staticInit08c5599c(int initialize, int priority) __asm__("FUN_08c55998");

void staticInit08c5599c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08c5599c, name08c5599c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08c5599c);
}

extern const CHBTraceInfo trace08c83b40 __asm__("d_09d0aee8");
extern const char name08c83b40[] __asm__("s_09808de4");
void staticInit08c83b40(int initialize, int priority) __asm__("FUN_08c83b3c");

void staticInit08c83b40(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08c83b40, name08c83b40);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08c83b40);
}

extern const CHBTraceInfo trace08d2259c __asm__("d_09d0d028");
extern const char name08d2259c[] __asm__("s_098329e4");
void staticInit08d2259c(int initialize, int priority) __asm__("FUN_08d22598");

void staticInit08d2259c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08d2259c, name08d2259c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08d2259c);
}

extern const CHBTraceInfo trace08d23540 __asm__("d_09d0d074");
extern const char name08d23540[] __asm__("s_09832b58");
void staticInit08d23540(int initialize, int priority) __asm__("FUN_08d2353c");

void staticInit08d23540(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08d23540, name08d23540);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08d23540);
}

extern const CHBTraceInfo trace08d250a8 __asm__("d_09d0d0c4");
extern const char name08d250a8[] __asm__("s_09832d64");
void staticInit08d250a8(int initialize, int priority) __asm__("FUN_08d250a4");

void staticInit08d250a8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08d250a8, name08d250a8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08d250a8);
}

extern const CHBTraceInfo trace08d26534 __asm__("d_09d0d110");
extern const char name08d26534[] __asm__("s_09832edc");
void staticInit08d26534(int initialize, int priority) __asm__("FUN_08d26530");

void staticInit08d26534(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08d26534, name08d26534);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08d26534);
}

extern const CHBTraceInfo trace08d27808 __asm__("d_09d0d15c");
extern const char name08d27808[] __asm__("s_09833060");
void staticInit08d27808(int initialize, int priority) __asm__("FUN_08d27804");

void staticInit08d27808(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08d27808, name08d27808);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08d27808);
}

extern const CHBTraceInfo trace08d2d2e4 __asm__("d_09d0d1ac");
extern const char name08d2d2e4[] __asm__("s_098334cc");
void staticInit08d2d2e4(int initialize, int priority) __asm__("FUN_08d2d2e0");

void staticInit08d2d2e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08d2d2e4, name08d2d2e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08d2d2e4);
}

extern const CHBTraceInfo trace08d5fb98 __asm__("d_09d0f4a0");
extern const char name08d5fb98[] __asm__("s_0983bc68");
void staticInit08d5fb98(int initialize, int priority) __asm__("FUN_08d5fb94");

void staticInit08d5fb98(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08d5fb98, name08d5fb98);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08d5fb98);
}

extern const CHBTraceInfo trace08da529c __asm__("d_09d0f930");
extern const char name08da529c[] __asm__("s_0984d840");
void staticInit08da529c(int initialize, int priority) __asm__("FUN_08da5298");

void staticInit08da529c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08da529c, name08da529c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08da529c);
}

extern const CHBTraceInfo trace08dcc4f0 __asm__("d_09d0faa0");
extern const char name08dcc4f0[] __asm__("s_09851b04");
void staticInit08dcc4f0(int initialize, int priority) __asm__("FUN_08dcc4ec");

void staticInit08dcc4f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08dcc4f0, name08dcc4f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08dcc4f0);
}

extern const CHBTraceInfo trace08dcd414 __asm__("d_09d0facc");
extern const char name08dcd414[] __asm__("s_09851cac");
void staticInit08dcd414(int initialize, int priority) __asm__("FUN_08dcd410");

void staticInit08dcd414(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08dcd414, name08dcd414);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08dcd414);
}

extern const CHBTraceInfo trace08dd0b54 __asm__("d_09d0fb24");
extern const char name08dd0b54[] __asm__("s_09852034");
void staticInit08dd0b54(int initialize, int priority) __asm__("FUN_08dd0b50");

void staticInit08dd0b54(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08dd0b54, name08dd0b54);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08dd0b54);
}

extern const CHBTraceInfo trace08dd33ac __asm__("d_09d0fb70");
extern const char name08dd33ac[] __asm__("s_098522d8");
void staticInit08dd33ac(int initialize, int priority) __asm__("FUN_08dd33a8");

void staticInit08dd33ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08dd33ac, name08dd33ac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08dd33ac);
}

extern const CHBTraceInfo trace08dd42cc __asm__("d_09d0fba0");
extern const char name08dd42cc[] __asm__("s_09852450");
void staticInit08dd42cc(int initialize, int priority) __asm__("FUN_08dd42c8");

void staticInit08dd42cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08dd42cc, name08dd42cc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08dd42cc);
}

extern const CHBTraceInfo trace08dda894 __asm__("d_09d0fd68");
extern const char name08dda894[] __asm__("s_0985494c");
void staticInit08dda894(int initialize, int priority) __asm__("FUN_08dda890");

void staticInit08dda894(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08dda894, name08dda894);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08dda894);
}

extern const CHBTraceInfo trace08dda960 __asm__("d_09d0fd6c");
extern const char name08dda960[] __asm__("s_09854960");
void staticInit08dda960(int initialize, int priority) __asm__("FUN_08dda95c");

void staticInit08dda960(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08dda960, name08dda960);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08dda960);
}

extern const CHBTraceInfo trace08ddaa28 __asm__("d_09d0fd70");
extern const char name08ddaa28[] __asm__("s_09854978");
void staticInit08ddaa28(int initialize, int priority) __asm__("FUN_08ddaa24");

void staticInit08ddaa28(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08ddaa28, name08ddaa28);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08ddaa28);
}

extern const CHBTraceInfo trace08ddaae4 __asm__("d_09d0fd74");
extern const char name08ddaae4[] __asm__("s_09854990");
void staticInit08ddaae4(int initialize, int priority) __asm__("FUN_08ddaae0");

void staticInit08ddaae4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08ddaae4, name08ddaae4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08ddaae4);
}

extern const CHBTraceInfo trace08ddabb4 __asm__("d_09d0fd78");
extern const char name08ddabb4[] __asm__("s_098549a4");
void staticInit08ddabb4(int initialize, int priority) __asm__("FUN_08ddabb0");

void staticInit08ddabb4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08ddabb4, name08ddabb4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08ddabb4);
}

extern const CHBTraceInfo trace08de8658 __asm__("d_09d1005c");
extern const char name08de8658[] __asm__("s_09858f20");
void staticInit08de8658(int initialize, int priority) __asm__("FUN_08de8654");

void staticInit08de8658(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08de8658, name08de8658);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08de8658);
}

extern const CHBTraceInfo trace08deab20 __asm__("d_09d100ac");
extern const char name08deab20[] __asm__("s_098591b4");
void staticInit08deab20(int initialize, int priority) __asm__("FUN_08deab1c");

void staticInit08deab20(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08deab20, name08deab20);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08deab20);
}

extern const CHBTraceInfo trace08ded194 __asm__("d_09d100fc");
extern const char name08ded194[] __asm__("s_098593d4");
void staticInit08ded194(int initialize, int priority) __asm__("FUN_08ded190");

void staticInit08ded194(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08ded194, name08ded194);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08ded194);
}

extern const CHBTraceInfo trace08def3c4 __asm__("d_09d10170");
extern const char name08def3c4[] __asm__("s_098596cc");
void staticInit08def3c4(int initialize, int priority) __asm__("FUN_08def3c0");

void staticInit08def3c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08def3c4, name08def3c4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08def3c4);
}

extern const CHBTraceInfo trace08df5b6c __asm__("d_09d1036c");
extern const char name08df5b6c[] __asm__("s_0985bd74");
void staticInit08df5b6c(int initialize, int priority) __asm__("FUN_08df5b68");

void staticInit08df5b6c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08df5b6c, name08df5b6c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08df5b6c);
}

extern const CHBTraceInfo trace08e3c4e4 __asm__("d_09d110e0");
extern const char name08e3c4e4[] __asm__("s_09869f68");
void staticInit08e3c4e4(int initialize, int priority) __asm__("FUN_08e3c4e0");

void staticInit08e3c4e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e3c4e4, name08e3c4e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e3c4e4);
}

extern const CHBTraceInfo trace08e3d830 __asm__("d_09d110e4");
extern const char name08e3d830[] __asm__("s_0986a044");
void staticInit08e3d830(int initialize, int priority) __asm__("FUN_08e3d82c");

void staticInit08e3d830(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e3d830, name08e3d830);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e3d830);
}

extern const CHBTraceInfo trace08e3f1e4 __asm__("d_09d110f4");
extern const char name08e3f1e4[] __asm__("s_0986a190");
void staticInit08e3f1e4(int initialize, int priority) __asm__("FUN_08e3f1e0");

void staticInit08e3f1e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e3f1e4, name08e3f1e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e3f1e4);
}

extern const CHBTraceInfo trace08e3f828 __asm__("d_09d11128");
extern const char name08e3f828[] __asm__("s_0986af4c");
void staticInit08e3f828(int initialize, int priority) __asm__("FUN_08e3f824");

void staticInit08e3f828(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e3f828, name08e3f828);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e3f828);
}

extern const CHBTraceInfo trace08e458dc __asm__("d_09d111f8");
extern const char name08e458dc[] __asm__("s_0986bd44");
void staticInit08e458dc(int initialize, int priority) __asm__("FUN_08e458d8");

void staticInit08e458dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e458dc, name08e458dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e458dc);
}

extern const CHBTraceInfo trace08e4aed8 __asm__("d_09d112a8");
extern const char name08e4aed8[] __asm__("s_0986c800");
void staticInit08e4aed8(int initialize, int priority) __asm__("FUN_08e4aed4");

void staticInit08e4aed8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e4aed8, name08e4aed8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e4aed8);
}

extern const CHBTraceInfo trace08e4c564 __asm__("d_09d112d8");
extern const char name08e4c564[] __asm__("s_0986c950");
void staticInit08e4c564(int initialize, int priority) __asm__("FUN_08e4c560");

void staticInit08e4c564(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e4c564, name08e4c564);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e4c564);
}

extern const CHBTraceInfo trace08e4dd98 __asm__("d_09d11328");
extern const char name08e4dd98[] __asm__("s_0986cb44");
void staticInit08e4dd98(int initialize, int priority) __asm__("FUN_08e4dd94");

void staticInit08e4dd98(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e4dd98, name08e4dd98);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e4dd98);
}

extern const CHBTraceInfo trace08e61b2c __asm__("d_09d11418");
extern const char name08e61b2c[] __asm__("s_0986d878");
void staticInit08e61b2c(int initialize, int priority) __asm__("FUN_08e61b28");

void staticInit08e61b2c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e61b2c, name08e61b2c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e61b2c);
}

extern const CHBTraceInfo trace08e61de8 __asm__("d_09d1141c");
extern const char name08e61de8[] __asm__("s_0986d8d8");
void staticInit08e61de8(int initialize, int priority) __asm__("FUN_08e61de4");

void staticInit08e61de8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e61de8, name08e61de8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e61de8);
}

extern const CHBTraceInfo trace08e62558 __asm__("d_09d11420");
extern const char name08e62558[] __asm__("s_0986d968");
void staticInit08e62558(int initialize, int priority) __asm__("FUN_08e62554");

void staticInit08e62558(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e62558, name08e62558);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e62558);
}

extern const CHBTraceInfo trace08e62b48 __asm__("d_09d11424");
extern const char name08e62b48[] __asm__("s_0986d9f0");
void staticInit08e62b48(int initialize, int priority) __asm__("FUN_08e62b44");

void staticInit08e62b48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e62b48, name08e62b48);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e62b48);
}

extern const CHBTraceInfo trace08e64198 __asm__("d_09d11428");
extern const char name08e64198[] __asm__("s_0986dad0");
void staticInit08e64198(int initialize, int priority) __asm__("FUN_08e64194");

void staticInit08e64198(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e64198, name08e64198);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e64198);
}

extern const CHBTraceInfo trace08e642ac __asm__("d_09d1142c");
extern const char name08e642ac[] __asm__("s_0986db14");
void staticInit08e642ac(int initialize, int priority) __asm__("FUN_08e642a8");

void staticInit08e642ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e642ac, name08e642ac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e642ac);
}

extern const CHBTraceInfo trace08e644ec __asm__("d_09d11430");
extern const char name08e644ec[] __asm__("s_0986db68");
void staticInit08e644ec(int initialize, int priority) __asm__("FUN_08e644e8");

void staticInit08e644ec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e644ec, name08e644ec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e644ec);
}

extern const CHBTraceInfo trace08e646a0 __asm__("d_09d11434");
extern const char name08e646a0[] __asm__("s_0986dbc0");
void staticInit08e646a0(int initialize, int priority) __asm__("FUN_08e6469c");

void staticInit08e646a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e646a0, name08e646a0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e646a0);
}

extern const CHBTraceInfo trace08e6496c __asm__("d_09d11438");
extern const char name08e6496c[] __asm__("s_0986dc1c");
void staticInit08e6496c(int initialize, int priority) __asm__("FUN_08e64968");

void staticInit08e6496c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e6496c, name08e6496c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e6496c);
}

extern const CHBTraceInfo trace08e64a54 __asm__("d_09d1143c");
extern const char name08e64a54[] __asm__("s_0986dc50");
void staticInit08e64a54(int initialize, int priority) __asm__("FUN_08e64a50");

void staticInit08e64a54(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e64a54, name08e64a54);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e64a54);
}

extern const CHBTraceInfo trace08e64c48 __asm__("d_09d11440");
extern const char name08e64c48[] __asm__("s_0986dc9c");
void staticInit08e64c48(int initialize, int priority) __asm__("FUN_08e64c44");

void staticInit08e64c48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e64c48, name08e64c48);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e64c48);
}

extern const CHBTraceInfo trace08e64e3c __asm__("d_09d11444");
extern const char name08e64e3c[] __asm__("s_0986dce4");
void staticInit08e64e3c(int initialize, int priority) __asm__("FUN_08e64e38");

void staticInit08e64e3c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e64e3c, name08e64e3c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e64e3c);
}

extern const CHBTraceInfo trace08e64fb8 __asm__("d_09d11448");
extern const char name08e64fb8[] __asm__("s_0986dd24");
void staticInit08e64fb8(int initialize, int priority) __asm__("FUN_08e64fb4");

void staticInit08e64fb8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e64fb8, name08e64fb8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e64fb8);
}

extern const CHBTraceInfo trace08e65190 __asm__("d_09d1144c");
extern const char name08e65190[] __asm__("s_0986dd78");
void staticInit08e65190(int initialize, int priority) __asm__("FUN_08e6518c");

void staticInit08e65190(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e65190, name08e65190);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e65190);
}

extern const CHBTraceInfo trace08e6530c __asm__("d_09d11450");
extern const char name08e6530c[] __asm__("s_0986ddb8");
void staticInit08e6530c(int initialize, int priority) __asm__("FUN_08e65308");

void staticInit08e6530c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e6530c, name08e6530c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e6530c);
}

extern const CHBTraceInfo trace08e65478 __asm__("d_09d11454");
extern const char name08e65478[] __asm__("s_0986dde4");
void staticInit08e65478(int initialize, int priority) __asm__("FUN_08e65474");

void staticInit08e65478(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e65478, name08e65478);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e65478);
}

extern const CHBTraceInfo trace08e6a8ac __asm__("d_09d114d4");
extern const char name08e6a8ac[] __asm__("s_0986e0f8");
void staticInit08e6a8ac(int initialize, int priority) __asm__("FUN_08e6a8a8");

void staticInit08e6a8ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e6a8ac, name08e6a8ac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e6a8ac);
}

extern const CHBTraceInfo trace08e6c074 __asm__("d_09d11518");
extern const char name08e6c074[] __asm__("s_0986e380");
void staticInit08e6c074(int initialize, int priority) __asm__("FUN_08e6c070");

void staticInit08e6c074(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e6c074, name08e6c074);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e6c074);
}

extern const CHBTraceInfo trace08e6c22c __asm__("d_09d1151c");
extern const char name08e6c22c[] __asm__("s_0986e3c8");
void staticInit08e6c22c(int initialize, int priority) __asm__("FUN_08e6c228");

void staticInit08e6c22c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e6c22c, name08e6c22c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e6c22c);
}

extern const CHBTraceInfo trace08e71384 __asm__("d_09d11590");
extern const char name08e71384[] __asm__("s_0986e5e0");
void staticInit08e71384(int initialize, int priority) __asm__("FUN_08e71380");

void staticInit08e71384(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e71384, name08e71384);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e71384);
}

extern const CHBTraceInfo trace08e71b6c __asm__("d_09d115e0");
extern const char name08e71b6c[] __asm__("s_0986e6e0");
void staticInit08e71b6c(int initialize, int priority) __asm__("FUN_08e71b68");

void staticInit08e71b6c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e71b6c, name08e71b6c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e71b6c);
}

extern const CHBTraceInfo trace08e71e38 __asm__("d_09d115e4");
extern const char name08e71e38[] __asm__("s_0986e73c");
void staticInit08e71e38(int initialize, int priority) __asm__("FUN_08e71e34");

void staticInit08e71e38(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e71e38, name08e71e38);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e71e38);
}

extern const CHBTraceInfo trace08e71fa4 __asm__("d_09d115e8");
extern const char name08e71fa4[] __asm__("s_0986e798");
void staticInit08e71fa4(int initialize, int priority) __asm__("FUN_08e71fa0");

void staticInit08e71fa4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e71fa4, name08e71fa4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e71fa4);
}

extern const CHBTraceInfo trace08e72170 __asm__("d_09d115ec");
extern const char name08e72170[] __asm__("s_0986e7d4");
void staticInit08e72170(int initialize, int priority) __asm__("FUN_08e7216c");

void staticInit08e72170(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e72170, name08e72170);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e72170);
}

extern const CHBTraceInfo trace08e73168 __asm__("d_09d1177c");
extern const char name08e73168[] __asm__("s_0986e904");
void staticInit08e73168(int initialize, int priority) __asm__("FUN_08e73164");

void staticInit08e73168(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e73168, name08e73168);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e73168);
}

extern const CHBTraceInfo trace08e73a74 __asm__("d_09d11780");
extern const char name08e73a74[] __asm__("s_0986e9fc");
void staticInit08e73a74(int initialize, int priority) __asm__("FUN_08e73a70");

void staticInit08e73a74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e73a74, name08e73a74);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e73a74);
}

extern const CHBTraceInfo trace08e73b40 __asm__("d_09d11784");
extern const char name08e73b40[] __asm__("s_0986ea24");
void staticInit08e73b40(int initialize, int priority) __asm__("FUN_08e73b3c");

void staticInit08e73b40(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e73b40, name08e73b40);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e73b40);
}

extern const CHBTraceInfo trace08e73bdc __asm__("d_09d11788");
extern const char name08e73bdc[] __asm__("s_0986ea58");
void staticInit08e73bdc(int initialize, int priority) __asm__("FUN_08e73bd8");

void staticInit08e73bdc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e73bdc, name08e73bdc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e73bdc);
}

extern const CHBTraceInfo trace08e73f1c __asm__("d_09d1178c");
extern const char name08e73f1c[] __asm__("s_0986eb0c");
void staticInit08e73f1c(int initialize, int priority) __asm__("FUN_08e73f18");

void staticInit08e73f1c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e73f1c, name08e73f1c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e73f1c);
}

extern const CHBTraceInfo trace08e742e4 __asm__("d_09d11790");
extern const char name08e742e4[] __asm__("s_0986ebb4");
void staticInit08e742e4(int initialize, int priority) __asm__("FUN_08e742e0");

void staticInit08e742e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e742e4, name08e742e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e742e4);
}

extern const CHBTraceInfo trace08e745d4 __asm__("d_09d11794");
extern const char name08e745d4[] __asm__("s_0986ec4c");
void staticInit08e745d4(int initialize, int priority) __asm__("FUN_08e745d0");

void staticInit08e745d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e745d4, name08e745d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e745d4);
}

extern const CHBTraceInfo trace08e74ad8 __asm__("d_09d11798");
extern const char name08e74ad8[] __asm__("s_0986ece4");
void staticInit08e74ad8(int initialize, int priority) __asm__("FUN_08e74ad4");

void staticInit08e74ad8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e74ad8, name08e74ad8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e74ad8);
}

extern const CHBTraceInfo trace08e74ee0 __asm__("d_09d1179c");
extern const char name08e74ee0[] __asm__("s_0986ed90");
void staticInit08e74ee0(int initialize, int priority) __asm__("FUN_08e74edc");

void staticInit08e74ee0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e74ee0, name08e74ee0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e74ee0);
}

extern const CHBTraceInfo trace08e75334 __asm__("d_09d117a0");
extern const char name08e75334[] __asm__("s_0986ee2c");
void staticInit08e75334(int initialize, int priority) __asm__("FUN_08e75330");

void staticInit08e75334(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e75334, name08e75334);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e75334);
}

extern const CHBTraceInfo trace08e75690 __asm__("d_09d117a4");
extern const char name08e75690[] __asm__("s_0986eec4");
void staticInit08e75690(int initialize, int priority) __asm__("FUN_08e7568c");

void staticInit08e75690(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e75690, name08e75690);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e75690);
}

extern const CHBTraceInfo trace08e75a7c __asm__("d_09d117a8");
extern const char name08e75a7c[] __asm__("s_0986ef5c");
void staticInit08e75a7c(int initialize, int priority) __asm__("FUN_08e75a78");

void staticInit08e75a7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e75a7c, name08e75a7c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e75a7c);
}

extern const CHBTraceInfo trace08e7718c __asm__("d_09d117cc");
extern const char name08e7718c[] __asm__("s_0986f01c");
void staticInit08e7718c(int initialize, int priority) __asm__("FUN_08e77188");

void staticInit08e7718c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e7718c, name08e7718c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e7718c);
}

extern const CHBTraceInfo trace08e77b40 __asm__("d_09d117d0");
extern const char name08e77b40[] __asm__("s_0986f094");
void staticInit08e77b40(int initialize, int priority) __asm__("FUN_08e77b3c");

void staticInit08e77b40(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08e77b40, name08e77b40);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08e77b40);
}

extern const CHBTraceInfo trace08f5ae58 __asm__("d_09d76928");
extern const char name08f5ae58[] __asm__("s_099300a4");
void staticInit08f5ae58(int initialize, int priority) __asm__("FUN_08f5ae54");

void staticInit08f5ae58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08f5ae58, name08f5ae58);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08f5ae58);
}

extern const CHBTraceInfo trace08f5f0c0 __asm__("d_09d7692c");
extern const char name08f5f0c0[] __asm__("s_09930598");
void staticInit08f5f0c0(int initialize, int priority) __asm__("FUN_08f5f0bc");

void staticInit08f5f0c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08f5f0c0, name08f5f0c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08f5f0c0);
}

extern const CHBTraceInfo trace08f6031c __asm__("d_09d76958");
extern const char name08f6031c[] __asm__("s_099306d0");
void staticInit08f6031c(int initialize, int priority) __asm__("FUN_08f60318");

void staticInit08f6031c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08f6031c, name08f6031c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08f6031c);
}

extern const CHBTraceInfo trace08f63054 __asm__("d_09d7696c");
extern const char name08f63054[] __asm__("s_09930998");
void staticInit08f63054(int initialize, int priority) __asm__("FUN_08f63050");

void staticInit08f63054(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08f63054, name08f63054);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08f63054);
}

extern const CHBTraceInfo trace08f65140 __asm__("d_09d7699c");
extern const char name08f65140[] __asm__("s_09930bfc");
void staticInit08f65140(int initialize, int priority) __asm__("FUN_08f6513c");

void staticInit08f65140(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08f65140, name08f65140);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08f65140);
}

extern const CHBTraceInfo trace08f6b074 __asm__("d_09d769ec");
extern const char name08f6b074[] __asm__("s_099310e8");
void staticInit08f6b074(int initialize, int priority) __asm__("FUN_08f6b070");

void staticInit08f6b074(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08f6b074, name08f6b074);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08f6b074);
}

extern const CHBTraceInfo trace08fa5ea8 __asm__("d_09d77fec");
extern const char name08fa5ea8[] __asm__("s_0994d828");
void staticInit08fa5ea8(int initialize, int priority) __asm__("FUN_08fa5ea4");

void staticInit08fa5ea8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08fa5ea8, name08fa5ea8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08fa5ea8);
}

extern const CHBTraceInfo trace08fb3f20 __asm__("d_09d78210");
extern const char name08fb3f20[] __asm__("s_09951fa4");
void staticInit08fb3f20(int initialize, int priority) __asm__("FUN_08fb3f1c");

void staticInit08fb3f20(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08fb3f20, name08fb3f20);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08fb3f20);
}

extern const CHBTraceInfo trace08fb66e0 __asm__("d_09d78260");
extern const char name08fb66e0[] __asm__("s_09952188");
void staticInit08fb66e0(int initialize, int priority) __asm__("FUN_08fb66dc");

void staticInit08fb66e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08fb66e0, name08fb66e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08fb66e0);
}

extern const CHBTraceInfo trace08fb7e94 __asm__("d_09d782ac");
extern const char name08fb7e94[] __asm__("s_099523a8");
void staticInit08fb7e94(int initialize, int priority) __asm__("FUN_08fb7e90");

void staticInit08fb7e94(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08fb7e94, name08fb7e94);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08fb7e94);
}

extern const CHBTraceInfo trace08fba664 __asm__("d_09d782dc");
extern const char name08fba664[] __asm__("s_099526f4");
void staticInit08fba664(int initialize, int priority) __asm__("FUN_08fba660");

void staticInit08fba664(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08fba664, name08fba664);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08fba664);
}

extern const CHBTraceInfo trace08fddaac __asm__("d_09d7cc20");
extern const char name08fddaac[] __asm__("s_09970018");
void staticInit08fddaac(int initialize, int priority) __asm__("FUN_08fddaa8");

void staticInit08fddaac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08fddaac, name08fddaac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08fddaac);
}

extern const CHBTraceInfo trace08fde8c0 __asm__("d_09d7cc4c");
extern const char name08fde8c0[] __asm__("s_09970184");
void staticInit08fde8c0(int initialize, int priority) __asm__("FUN_08fde8bc");

void staticInit08fde8c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08fde8c0, name08fde8c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08fde8c0);
}

extern const CHBTraceInfo trace08fe0bd8 __asm__("d_09d7cc78");
extern const char name08fe0bd8[] __asm__("s_099704e4");
void staticInit08fe0bd8(int initialize, int priority) __asm__("FUN_08fe0bd4");

void staticInit08fe0bd8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08fe0bd8, name08fe0bd8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08fe0bd8);
}

extern const CHBTraceInfo trace08fe37b4 __asm__("d_09d7cca4");
extern const char name08fe37b4[] __asm__("s_09970894");
void staticInit08fe37b4(int initialize, int priority) __asm__("FUN_08fe37b0");

void staticInit08fe37b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08fe37b4, name08fe37b4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08fe37b4);
}

extern const CHBTraceInfo trace0902ac78 __asm__("d_09d7d714");
extern const char name0902ac78[] __asm__("s_0997c788");
void staticInit0902ac78(int initialize, int priority) __asm__("FUN_0902ac74");

void staticInit0902ac78(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0902ac78, name0902ac78);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0902ac78);
}

extern const CHBTraceInfo trace0902cff0 __asm__("d_09d7d764");
extern const char name0902cff0[] __asm__("s_0997ca9c");
void staticInit0902cff0(int initialize, int priority) __asm__("FUN_0902cfec");

void staticInit0902cff0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0902cff0, name0902cff0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0902cff0);
}

extern const CHBTraceInfo trace0902e444 __asm__("d_09d7d7b4");
extern const char name0902e444[] __asm__("s_0997cc84");
void staticInit0902e444(int initialize, int priority) __asm__("FUN_0902e440");

void staticInit0902e444(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0902e444, name0902e444);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0902e444);
}

extern const CHBTraceInfo trace0902f50c __asm__("d_09d7d804");
extern const char name0902f50c[] __asm__("s_0997ce88");
void staticInit0902f50c(int initialize, int priority) __asm__("FUN_0902f508");

void staticInit0902f50c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0902f50c, name0902f50c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0902f50c);
}

extern const CHBTraceInfo trace09030fec __asm__("d_09d7d850");
extern const char name09030fec[] __asm__("s_0997d168");
void staticInit09030fec(int initialize, int priority) __asm__("FUN_09030fe8");

void staticInit09030fec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09030fec, name09030fec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09030fec);
}

extern const CHBTraceInfo trace09031dfc __asm__("d_09d7d880");
extern const char name09031dfc[] __asm__("s_0997d2ec");
void staticInit09031dfc(int initialize, int priority) __asm__("FUN_09031df8");

void staticInit09031dfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09031dfc, name09031dfc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09031dfc);
}

extern const CHBTraceInfo trace09050b98 __asm__("d_09d7dd38");
extern const char name09050b98[] __asm__("s_09985cf4");
void staticInit09050b98(int initialize, int priority) __asm__("FUN_09050b94");

void staticInit09050b98(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09050b98, name09050b98);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09050b98);
}

extern const CHBTraceInfo trace0905f62c __asm__("d_09d7dfe8");
extern const char name0905f62c[] __asm__("s_0998b2b0");
void staticInit0905f62c(int initialize, int priority) __asm__("FUN_0905f628");

void staticInit0905f62c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0905f62c, name0905f62c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0905f62c);
}

extern const CHBTraceInfo trace09060ff8 __asm__("d_09d7e038");
extern const char name09060ff8[] __asm__("s_0998b4b4");
void staticInit09060ff8(int initialize, int priority) __asm__("FUN_09060ff4");

void staticInit09060ff8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09060ff8, name09060ff8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09060ff8);
}

extern const CHBTraceInfo trace09066ad4 __asm__("d_09d7e088");
extern const char name09066ad4[] __asm__("s_0998b8ac");
void staticInit09066ad4(int initialize, int priority) __asm__("FUN_09066ad0");

void staticInit09066ad4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09066ad4, name09066ad4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09066ad4);
}

extern const CHBTraceInfo trace09069b08 __asm__("d_09d7e0d8");
extern const char name09069b08[] __asm__("s_0998bab4");
void staticInit09069b08(int initialize, int priority) __asm__("FUN_09069b04");

void staticInit09069b08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09069b08, name09069b08);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09069b08);
}

extern const CHBTraceInfo trace0906c0bc __asm__("d_09d7e128");
extern const char name0906c0bc[] __asm__("s_0998bd00");
void staticInit0906c0bc(int initialize, int priority) __asm__("FUN_0906c0b8");

void staticInit0906c0bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0906c0bc, name0906c0bc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0906c0bc);
}

extern const CHBTraceInfo trace0906de38 __asm__("d_09d7e178");
extern const char name0906de38[] __asm__("s_0998bf60");
void staticInit0906de38(int initialize, int priority) __asm__("FUN_0906de34");

void staticInit0906de38(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0906de38, name0906de38);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0906de38);
}

extern const CHBTraceInfo trace0906f6d0 __asm__("d_09d7e1c8");
extern const char name0906f6d0[] __asm__("s_0998c120");
void staticInit0906f6d0(int initialize, int priority) __asm__("FUN_0906f6cc");

void staticInit0906f6d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0906f6d0, name0906f6d0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0906f6d0);
}

extern const CHBTraceInfo trace09070e44 __asm__("d_09d7e218");
extern const char name09070e44[] __asm__("s_0998c324");
void staticInit09070e44(int initialize, int priority) __asm__("FUN_09070e40");

void staticInit09070e44(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09070e44, name09070e44);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09070e44);
}

extern const CHBTraceInfo trace09072744 __asm__("d_09d7e268");
extern const char name09072744[] __asm__("s_0998c54c");
void staticInit09072744(int initialize, int priority) __asm__("FUN_09072740");

void staticInit09072744(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09072744, name09072744);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09072744);
}

extern const CHBTraceInfo trace09080b5c __asm__("d_09d7e43c");
extern const char name09080b5c[] __asm__("s_0998e74c");
void staticInit09080b5c(int initialize, int priority) __asm__("FUN_09080b58");

void staticInit09080b5c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09080b5c, name09080b5c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09080b5c);
}

extern const CHBTraceInfo trace0908122c __asm__("d_09d7e468");
extern const char name0908122c[] __asm__("s_0998e800");
void staticInit0908122c(int initialize, int priority) __asm__("FUN_09081228");

void staticInit0908122c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0908122c, name0908122c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0908122c);
}

extern const CHBTraceInfo trace09082618 __asm__("d_09d7e494");
extern const char name09082618[] __asm__("s_0998e9b8");
void staticInit09082618(int initialize, int priority) __asm__("FUN_09082614");

void staticInit09082618(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09082618, name09082618);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09082618);
}

extern const CHBTraceInfo trace09082eec __asm__("d_09d7e4c0");
extern const char name09082eec[] __asm__("s_0998eab0");
void staticInit09082eec(int initialize, int priority) __asm__("FUN_09082ee8");

void staticInit09082eec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09082eec, name09082eec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09082eec);
}

extern const CHBTraceInfo trace09089384 __asm__("d_09d7e58c");
extern const char name09089384[] __asm__("s_0998f270");
void staticInit09089384(int initialize, int priority) __asm__("FUN_09089380");

void staticInit09089384(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09089384, name09089384);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09089384);
}

extern const CHBTraceInfo trace0908a060 __asm__("d_09d7e5d8");
extern const char name0908a060[] __asm__("s_0998f3a4");
void staticInit0908a060(int initialize, int priority) __asm__("FUN_0908a05c");

void staticInit0908a060(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0908a060, name0908a060);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0908a060);
}

extern const CHBTraceInfo trace09126f18 __asm__("d_09d80258");
extern const char name09126f18[] __asm__("s_099d1d38");
void staticInit09126f18(int initialize, int priority) __asm__("FUN_09126f14");

void staticInit09126f18(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09126f18, name09126f18);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09126f18);
}

extern const CHBTraceInfo trace09129cd0 __asm__("d_09d802a8");
extern const char name09129cd0[] __asm__("s_099d2004");
void staticInit09129cd0(int initialize, int priority) __asm__("FUN_09129ccc");

void staticInit09129cd0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09129cd0, name09129cd0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09129cd0);
}

extern const CHBTraceInfo trace0913702c __asm__("d_09d803e8");
extern const char name0913702c[] __asm__("s_099d2bac");
void staticInit0913702c(int initialize, int priority) __asm__("FUN_09137028");

void staticInit0913702c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0913702c, name0913702c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0913702c);
}

extern const CHBTraceInfo trace0913a388 __asm__("d_09d80438");
extern const char name0913a388[] __asm__("s_099d2ed4");
void staticInit0913a388(int initialize, int priority) __asm__("FUN_0913a384");

void staticInit0913a388(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0913a388, name0913a388);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0913a388);
}

extern const CHBTraceInfo trace0913c4ec __asm__("d_09d80488");
extern const char name0913c4ec[] __asm__("s_099d3154");
void staticInit0913c4ec(int initialize, int priority) __asm__("FUN_0913c4e8");

void staticInit0913c4ec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0913c4ec, name0913c4ec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0913c4ec);
}

extern const CHBTraceInfo trace0913eca8 __asm__("d_09d804d8");
extern const char name0913eca8[] __asm__("s_099d3428");
void staticInit0913eca8(int initialize, int priority) __asm__("FUN_0913eca4");

void staticInit0913eca8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0913eca8, name0913eca8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0913eca8);
}

extern const CHBTraceInfo trace09140f9c __asm__("d_09d80528");
extern const char name09140f9c[] __asm__("s_099d3604");
void staticInit09140f9c(int initialize, int priority) __asm__("FUN_09140f98");

void staticInit09140f9c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09140f9c, name09140f9c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09140f9c);
}

extern const CHBTraceInfo trace09143590 __asm__("d_09d80578");
extern const char name09143590[] __asm__("s_099d3874");
void staticInit09143590(int initialize, int priority) __asm__("FUN_0914358c");

void staticInit09143590(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09143590, name09143590);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09143590);
}

extern const CHBTraceInfo trace09149abc __asm__("d_09d805c8");
extern const char name09149abc[] __asm__("s_099d3c7c");
void staticInit09149abc(int initialize, int priority) __asm__("FUN_09149ab8");

void staticInit09149abc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09149abc, name09149abc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09149abc);
}

extern const CHBTraceInfo trace0914fd44 __asm__("d_09d80618");
extern const char name0914fd44[] __asm__("s_099d3f84");
void staticInit0914fd44(int initialize, int priority) __asm__("FUN_0914fd40");

void staticInit0914fd44(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0914fd44, name0914fd44);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0914fd44);
}

extern const CHBTraceInfo trace09153388 __asm__("d_09d80668");
extern const char name09153388[] __asm__("s_099d4214");
void staticInit09153388(int initialize, int priority) __asm__("FUN_09153384");

void staticInit09153388(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09153388, name09153388);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09153388);
}

extern const CHBTraceInfo trace091589ec __asm__("d_09d806b8");
extern const char name091589ec[] __asm__("s_099d44b0");
void staticInit091589ec(int initialize, int priority) __asm__("FUN_091589e8");

void staticInit091589ec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091589ec, name091589ec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091589ec);
}

extern const CHBTraceInfo trace0915be28 __asm__("d_09d80708");
extern const char name0915be28[] __asm__("s_099d46f0");
void staticInit0915be28(int initialize, int priority) __asm__("FUN_0915be24");

void staticInit0915be28(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0915be28, name0915be28);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0915be28);
}

extern const CHBTraceInfo trace0915ef48 __asm__("d_09d80758");
extern const char name0915ef48[] __asm__("s_099d4978");
void staticInit0915ef48(int initialize, int priority) __asm__("FUN_0915ef44");

void staticInit0915ef48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0915ef48, name0915ef48);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0915ef48);
}

extern const CHBTraceInfo trace09162dd8 __asm__("d_09d807a8");
extern const char name09162dd8[] __asm__("s_099d4c58");
void staticInit09162dd8(int initialize, int priority) __asm__("FUN_09162dd4");

void staticInit09162dd8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09162dd8, name09162dd8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09162dd8);
}

extern const CHBTraceInfo trace09165cb8 __asm__("d_09d807f8");
extern const char name09165cb8[] __asm__("s_099d4f0c");
void staticInit09165cb8(int initialize, int priority) __asm__("FUN_09165cb4");

void staticInit09165cb8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09165cb8, name09165cb8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09165cb8);
}

extern const CHBTraceInfo trace09167c38 __asm__("d_09d80848");
extern const char name09167c38[] __asm__("s_099d5124");
void staticInit09167c38(int initialize, int priority) __asm__("FUN_09167c34");

void staticInit09167c38(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09167c38, name09167c38);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09167c38);
}

extern const CHBTraceInfo trace09172ce8 __asm__("d_09d80938");
extern const char name09172ce8[] __asm__("s_099d58a8");
void staticInit09172ce8(int initialize, int priority) __asm__("FUN_09172ce4");

void staticInit09172ce8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09172ce8, name09172ce8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09172ce8);
}

extern const CHBTraceInfo trace09174338 __asm__("d_09d80988");
extern const char name09174338[] __asm__("s_099d5aa8");
void staticInit09174338(int initialize, int priority) __asm__("FUN_09174334");

void staticInit09174338(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09174338, name09174338);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09174338);
}

extern const CHBTraceInfo trace09175df4 __asm__("d_09d809d8");
extern const char name09175df4[] __asm__("s_099d5cb0");
void staticInit09175df4(int initialize, int priority) __asm__("FUN_09175df0");

void staticInit09175df4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09175df4, name09175df4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09175df4);
}

extern const CHBTraceInfo trace09178624 __asm__("d_09d80a28");
extern const char name09178624[] __asm__("s_099d5fb0");
void staticInit09178624(int initialize, int priority) __asm__("FUN_09178620");

void staticInit09178624(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09178624, name09178624);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09178624);
}

extern const CHBTraceInfo trace0917c1a8 __asm__("d_09d80aa0");
extern const char name0917c1a8[] __asm__("s_099d6484");
void staticInit0917c1a8(int initialize, int priority) __asm__("FUN_0917c1a4");

void staticInit0917c1a8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0917c1a8, name0917c1a8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0917c1a8);
}

extern const CHBTraceInfo trace0917d5a8 __asm__("d_09d80af0");
extern const char name0917d5a8[] __asm__("s_099d6650");
void staticInit0917d5a8(int initialize, int priority) __asm__("FUN_0917d5a4");

void staticInit0917d5a8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0917d5a8, name0917d5a8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0917d5a8);
}

extern const CHBTraceInfo trace0917ef54 __asm__("d_09d80b40");
extern const char name0917ef54[] __asm__("s_099d68b8");
void staticInit0917ef54(int initialize, int priority) __asm__("FUN_0917ef50");

void staticInit0917ef54(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0917ef54, name0917ef54);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0917ef54);
}

extern const CHBTraceInfo trace0918030c __asm__("d_09d80b90");
extern const char name0918030c[] __asm__("s_099d6aec");
void staticInit0918030c(int initialize, int priority) __asm__("FUN_09180308");

void staticInit0918030c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0918030c, name0918030c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0918030c);
}

extern const CHBTraceInfo trace09181c30 __asm__("d_09d80be0");
extern const char name09181c30[] __asm__("s_099d6d5c");
void staticInit09181c30(int initialize, int priority) __asm__("FUN_09181c2c");

void staticInit09181c30(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09181c30, name09181c30);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09181c30);
}

extern const CHBTraceInfo trace09186ac4 __asm__("d_09d80c30");
extern const char name09186ac4[] __asm__("s_099d70f4");
void staticInit09186ac4(int initialize, int priority) __asm__("FUN_09186ac0");

void staticInit09186ac4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09186ac4, name09186ac4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09186ac4);
}

extern const CHBTraceInfo trace0918949c __asm__("d_09d80c80");
extern const char name0918949c[] __asm__("s_099d72ec");
void staticInit0918949c(int initialize, int priority) __asm__("FUN_09189498");

void staticInit0918949c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0918949c, name0918949c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0918949c);
}

extern const CHBTraceInfo trace0918a8b8 __asm__("d_09d80cd0");
extern const char name0918a8b8[] __asm__("s_099d74ac");
void staticInit0918a8b8(int initialize, int priority) __asm__("FUN_0918a8b4");

void staticInit0918a8b8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0918a8b8, name0918a8b8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0918a8b8);
}

extern const CHBTraceInfo trace0918bd80 __asm__("d_09d80d20");
extern const char name0918bd80[] __asm__("s_099d767c");
void staticInit0918bd80(int initialize, int priority) __asm__("FUN_0918bd7c");

void staticInit0918bd80(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0918bd80, name0918bd80);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0918bd80);
}

extern const CHBTraceInfo trace0918dfb4 __asm__("d_09d80d70");
extern const char name0918dfb4[] __asm__("s_099d7858");
void staticInit0918dfb4(int initialize, int priority) __asm__("FUN_0918dfb0");

void staticInit0918dfb4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0918dfb4, name0918dfb4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0918dfb4);
}

extern const CHBTraceInfo trace09191fd8 __asm__("d_09d80dc0");
extern const char name09191fd8[] __asm__("s_099d7b20");
void staticInit09191fd8(int initialize, int priority) __asm__("FUN_09191fd4");

void staticInit09191fd8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09191fd8, name09191fd8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09191fd8);
}

extern const CHBTraceInfo trace09193e90 __asm__("d_09d80e10");
extern const char name09193e90[] __asm__("s_099d7d58");
void staticInit09193e90(int initialize, int priority) __asm__("FUN_09193e8c");

void staticInit09193e90(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09193e90, name09193e90);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09193e90);
}

extern const CHBTraceInfo trace091959d0 __asm__("d_09d80e60");
extern const char name091959d0[] __asm__("s_099d7f84");
void staticInit091959d0(int initialize, int priority) __asm__("FUN_091959cc");

void staticInit091959d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091959d0, name091959d0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091959d0);
}

extern const CHBTraceInfo trace09197978 __asm__("d_09d80ed8");
extern const char name09197978[] __asm__("s_099d82a8");
void staticInit09197978(int initialize, int priority) __asm__("FUN_09197974");

void staticInit09197978(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09197978, name09197978);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09197978);
}

extern const CHBTraceInfo trace09198eb8 __asm__("d_09d80f28");
extern const char name09198eb8[] __asm__("s_099d8480");
void staticInit09198eb8(int initialize, int priority) __asm__("FUN_09198eb4");

void staticInit09198eb8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09198eb8, name09198eb8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09198eb8);
}

extern const CHBTraceInfo trace0919aea4 __asm__("d_09d80f78");
extern const char name0919aea4[] __asm__("s_099d86d4");
void staticInit0919aea4(int initialize, int priority) __asm__("FUN_0919aea0");

void staticInit0919aea4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0919aea4, name0919aea4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0919aea4);
}

extern const CHBTraceInfo trace0919daa0 __asm__("d_09d80fd0");
extern const char name0919daa0[] __asm__("s_099d8a20");
void staticInit0919daa0(int initialize, int priority) __asm__("FUN_0919da9c");

void staticInit0919daa0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0919daa0, name0919daa0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0919daa0);
}

extern const CHBTraceInfo trace091a0f54 __asm__("d_09d81020");
extern const char name091a0f54[] __asm__("s_099d8dfc");
void staticInit091a0f54(int initialize, int priority) __asm__("FUN_091a0f50");

void staticInit091a0f54(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091a0f54, name091a0f54);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091a0f54);
}

extern const CHBTraceInfo trace091a55fc __asm__("d_09d810c8");
extern const char name091a55fc[] __asm__("s_099d92fc");
void staticInit091a55fc(int initialize, int priority) __asm__("FUN_091a55f8");

void staticInit091a55fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091a55fc, name091a55fc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091a55fc);
}

extern const CHBTraceInfo trace091a8f54 __asm__("d_09d81118");
extern const char name091a8f54[] __asm__("s_099d9640");
void staticInit091a8f54(int initialize, int priority) __asm__("FUN_091a8f50");

void staticInit091a8f54(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091a8f54, name091a8f54);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091a8f54);
}

extern const CHBTraceInfo trace091ae7b4 __asm__("d_09d81168");
extern const char name091ae7b4[] __asm__("s_099d99ec");
void staticInit091ae7b4(int initialize, int priority) __asm__("FUN_091ae7b0");

void staticInit091ae7b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091ae7b4, name091ae7b4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091ae7b4);
}

extern const CHBTraceInfo trace091b0b04 __asm__("d_09d811b8");
extern const char name091b0b04[] __asm__("s_099d9b80");
void staticInit091b0b04(int initialize, int priority) __asm__("FUN_091b0b00");

void staticInit091b0b04(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091b0b04, name091b0b04);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091b0b04);
}

extern const CHBTraceInfo trace091b62f0 __asm__("d_09d81214");
extern const char name091b62f0[] __asm__("s_099d9f6c");
void staticInit091b62f0(int initialize, int priority) __asm__("FUN_091b62ec");

void staticInit091b62f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091b62f0, name091b62f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091b62f0);
}

extern const CHBTraceInfo trace091b79ac __asm__("d_09d81264");
extern const char name091b79ac[] __asm__("s_099da194");
void staticInit091b79ac(int initialize, int priority) __asm__("FUN_091b79a8");

void staticInit091b79ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091b79ac, name091b79ac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091b79ac);
}

extern const CHBTraceInfo trace091c54b4 __asm__("d_09d813fc");
extern const char name091c54b4[] __asm__("s_099dadd4");
void staticInit091c54b4(int initialize, int priority) __asm__("FUN_091c54b0");

void staticInit091c54b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091c54b4, name091c54b4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091c54b4);
}

extern const CHBTraceInfo trace091c7098 __asm__("d_09d8144c");
extern const char name091c7098[] __asm__("s_099dafec");
void staticInit091c7098(int initialize, int priority) __asm__("FUN_091c7094");

void staticInit091c7098(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091c7098, name091c7098);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091c7098);
}

extern const CHBTraceInfo trace091c8a64 __asm__("d_09d8149c");
extern const char name091c8a64[] __asm__("s_099db1e8");
void staticInit091c8a64(int initialize, int priority) __asm__("FUN_091c8a60");

void staticInit091c8a64(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091c8a64, name091c8a64);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091c8a64);
}

extern const CHBTraceInfo trace091c9fac __asm__("d_09d814ec");
extern const char name091c9fac[] __asm__("s_099db3c0");
void staticInit091c9fac(int initialize, int priority) __asm__("FUN_091c9fa8");

void staticInit091c9fac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091c9fac, name091c9fac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091c9fac);
}

extern const CHBTraceInfo trace091cbec8 __asm__("d_09d8153c");
extern const char name091cbec8[] __asm__("s_099db694");
void staticInit091cbec8(int initialize, int priority) __asm__("FUN_091cbec4");

void staticInit091cbec8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091cbec8, name091cbec8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091cbec8);
}

extern const CHBTraceInfo trace091cdfa4 __asm__("d_09d8158c");
extern const char name091cdfa4[] __asm__("s_099db964");
void staticInit091cdfa4(int initialize, int priority) __asm__("FUN_091cdfa0");

void staticInit091cdfa4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091cdfa4, name091cdfa4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091cdfa4);
}

extern const CHBTraceInfo trace091d057c __asm__("d_09d815dc");
extern const char name091d057c[] __asm__("s_099dbc38");
void staticInit091d057c(int initialize, int priority) __asm__("FUN_091d0578");

void staticInit091d057c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091d057c, name091d057c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091d057c);
}

extern const CHBTraceInfo trace091d1efc __asm__("d_09d8162c");
extern const char name091d1efc[] __asm__("s_099dbe50");
void staticInit091d1efc(int initialize, int priority) __asm__("FUN_091d1ef8");

void staticInit091d1efc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091d1efc, name091d1efc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091d1efc);
}

extern const CHBTraceInfo trace091d33a8 __asm__("d_09d8167c");
extern const char name091d33a8[] __asm__("s_099dc03c");
void staticInit091d33a8(int initialize, int priority) __asm__("FUN_091d33a4");

void staticInit091d33a8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace091d33a8, name091d33a8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace091d33a8);
}

extern const CHBTraceInfo trace0921a66c __asm__("d_09d834c4");
extern const char name0921a66c[] __asm__("s_099e43f4");
void staticInit0921a66c(int initialize, int priority) __asm__("FUN_0921a668");

void staticInit0921a66c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0921a66c, name0921a66c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0921a66c);
}

extern const CHBTraceInfo trace0921d3e8 __asm__("d_09d834e0");
extern const char name0921d3e8[] __asm__("s_099e4eb0");
void staticInit0921d3e8(int initialize, int priority) __asm__("FUN_0921d3e4");

void staticInit0921d3e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0921d3e8, name0921d3e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0921d3e8);
}

extern const CHBTraceInfo trace09221954 __asm__("d_09d834fc");
extern const char name09221954[] __asm__("s_099e5a74");
void staticInit09221954(int initialize, int priority) __asm__("FUN_09221950");

void staticInit09221954(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09221954, name09221954);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09221954);
}

extern const CHBTraceInfo trace092291c8 __asm__("d_09d83518");
extern const char name092291c8[] __asm__("s_099e7270");
void staticInit092291c8(int initialize, int priority) __asm__("FUN_092291c4");

void staticInit092291c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace092291c8, name092291c8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace092291c8);
}

extern const CHBTraceInfo trace0922e00c __asm__("d_09d83568");
extern const char name0922e00c[] __asm__("s_099e9484");
void staticInit0922e00c(int initialize, int priority) __asm__("FUN_0922e008");

void staticInit0922e00c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0922e00c, name0922e00c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0922e00c);
}

extern const CHBTraceInfo trace09245378 __asm__("d_09d83730");
extern const char name09245378[] __asm__("s_099f0634");
void staticInit09245378(int initialize, int priority) __asm__("FUN_09245374");

void staticInit09245378(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09245378, name09245378);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09245378);
}

extern const CHBTraceInfo trace09263790 __asm__("d_09d83aa0");
extern const char name09263790[] __asm__("s_099f95a4");
void staticInit09263790(int initialize, int priority) __asm__("FUN_0926378c");

void staticInit09263790(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09263790, name09263790);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09263790);
}

extern const CHBTraceInfo trace09268808 __asm__("d_09d83c1c");
extern const char name09268808[] __asm__("s_099fab64");
void staticInit09268808(int initialize, int priority) __asm__("FUN_09268804");

void staticInit09268808(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09268808, name09268808);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09268808);
}

extern const CHBTraceInfo trace0933289c __asm__("d_09d8a7b8");
extern const char name0933289c[] __asm__("s_09a0f53c");
void staticInit0933289c(int initialize, int priority) __asm__("FUN_09332898");

void staticInit0933289c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0933289c, name0933289c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0933289c);
}

extern const CHBTraceInfo trace09357440 __asm__("d_09d8ae54");
extern const char name09357440[] __asm__("s_09a1536c");
void staticInit09357440(int initialize, int priority) __asm__("FUN_0935743c");

void staticInit09357440(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace09357440, name09357440);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace09357440);
}

extern const CHBTraceInfo trace093744dc __asm__("d_09d8ea68");
extern const char name093744dc[] __asm__("s_09a1a6b4");
void staticInit093744dc(int initialize, int priority) __asm__("FUN_093744d8");

void staticInit093744dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace093744dc, name093744dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace093744dc);
}

extern const CHBTraceInfo trace093745dc __asm__("d_09d8ea6c");
extern const char name093745dc[] __asm__("s_09a1a6fc");
void staticInit093745dc(int initialize, int priority) __asm__("FUN_093745d8");

void staticInit093745dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace093745dc, name093745dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace093745dc);
}

extern const CHBTraceInfo trace093bcf28 __asm__("d_09da9c4c");
extern const char name093bcf28[] __asm__("s_09a26ad4");
void staticInit093bcf28(int initialize, int priority) __asm__("FUN_093bcf24");

void staticInit093bcf28(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace093bcf28, name093bcf28);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace093bcf28);
}

