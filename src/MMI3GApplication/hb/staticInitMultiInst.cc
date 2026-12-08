/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void traceInfoInitB(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void traceInfoFiniB(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo t09052624_9d7ddd0 __asm__("d_09d7ddd0");
extern const char n09052624_99865f4[] __asm__("s_099865f4");
extern const CHBTraceInfo t09052624_9d7ddc4 __asm__("d_09d7ddc4");
extern const char n09052624_9986620[] __asm__("s_09986620");
extern const CHBTraceInfo t09052624_9d7ddb8 __asm__("d_09d7ddb8");
extern const char n09052624_998664c[] __asm__("s_0998664c");
extern const CHBTraceInfo t09052624_9d7ddac __asm__("d_09d7ddac");
extern const char n09052624_9986678[] __asm__("s_09986678");
extern const CHBTraceInfo t09052624_9d7dda0 __asm__("d_09d7dda0");
extern const char n09052624_99866a8[] __asm__("s_099866a8");
extern const CHBTraceInfo t09052624_9d7dd94 __asm__("d_09d7dd94");
extern const char n09052624_99866d8[] __asm__("s_099866d8");
extern const CHBTraceInfo t09052624_9d7dd88 __asm__("d_09d7dd88");
extern const char n09052624_998670c[] __asm__("s_0998670c");
extern const CHBTraceInfo t09052624_9d7dd7c __asm__("d_09d7dd7c");
extern const char n09052624_998674c[] __asm__("s_0998674c");
extern const CHBTraceInfo t09052624_9d7dd70 __asm__("d_09d7dd70");
extern const char n09052624_9986788[] __asm__("s_09986788");
extern const CHBTraceInfo t09052624_9d7dd64 __asm__("d_09d7dd64");
extern const char n09052624_99867c4[] __asm__("s_099867c4");
extern const CHBTraceInfo t09052624_9d7dd58 __asm__("d_09d7dd58");
extern const char n09052624_99867f8[] __asm__("s_099867f8");
extern const CHBTraceInfo t09052624_9d7dd4c __asm__("d_09d7dd4c");
extern const char n09052624_998682c[] __asm__("s_0998682c");
extern const CHBTraceInfo t09052624_9d7dd40 __asm__("d_09d7dd40");
extern const char n09052624_9986864[] __asm__("s_09986864");
extern const CHBTraceInfo t09052624_9d7dd3c __asm__("d_09d7dd3c");
extern const char n09052624_99868a4[] __asm__("s_099868a4");
void f09052624(int initialize, int priority) __asm__("FUN_09052624");

void f09052624(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09052624_9d7ddd0, n09052624_99865f4);
    if (int c = g)
        traceInfoInit(&t09052624_9d7ddc4, n09052624_9986620);
    if (int c = g)
        traceInfoInit(&t09052624_9d7ddb8, n09052624_998664c);
    if (int c = g)
        traceInfoInit(&t09052624_9d7ddac, n09052624_9986678);
    if (int c = g)
        traceInfoInit(&t09052624_9d7dda0, n09052624_99866a8);
    if (int c = g)
        traceInfoInit(&t09052624_9d7dd94, n09052624_99866d8);
    if (int c = g)
        traceInfoInit(&t09052624_9d7dd88, n09052624_998670c);
    if (int c = g)
        traceInfoInit(&t09052624_9d7dd7c, n09052624_998674c);
    if (int c = g)
        traceInfoInit(&t09052624_9d7dd70, n09052624_9986788);
    if (int c = g)
        traceInfoInit(&t09052624_9d7dd64, n09052624_99867c4);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09052624_9d7dd58, n09052624_99867f8);
    if (int c = g)
        traceInfoInit(&t09052624_9d7dd4c, n09052624_998682c);
    if (int c = g)
        traceInfoInit(&t09052624_9d7dd40, n09052624_9986864);
    if (int c = g)
        traceInfoInitB(&t09052624_9d7dd3c, n09052624_99868a4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t09052624_9d7dd3c);
    if (int c = g)
        traceInfoFini(&t09052624_9d7dd40);
    if (int c = g)
        traceInfoFini(&t09052624_9d7dd4c);
    if (int c = g)
        traceInfoFini(&t09052624_9d7dd58);
    if (int c = g)
        traceInfoFini(&t09052624_9d7dd64);
    if (int c = g)
        traceInfoFini(&t09052624_9d7dd70);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09052624_9d7dd7c);
    if (int c = g)
        traceInfoFini(&t09052624_9d7dd88);
    if (int c = g)
        traceInfoFini(&t09052624_9d7dd94);
    if (int c = g)
        traceInfoFini(&t09052624_9d7dda0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09052624_9d7ddac);
    if (int c = g)
        traceInfoFini(&t09052624_9d7ddb8);
    if (int c = g)
        traceInfoFini(&t09052624_9d7ddc4);
    if (int c = g)
        traceInfoFini(&t09052624_9d7ddd0);
}

extern const CHBTraceInfo t09059b08_9d7de70 __asm__("d_09d7de70");
extern const char n09059b08_99895d4[] __asm__("s_099895d4");
extern const CHBTraceInfo t09059b08_9d7de64 __asm__("d_09d7de64");
extern const char n09059b08_99895fc[] __asm__("s_099895fc");
extern const CHBTraceInfo t09059b08_9d7de58 __asm__("d_09d7de58");
extern const char n09059b08_9989624[] __asm__("s_09989624");
extern const CHBTraceInfo t09059b08_9d7de4c __asm__("d_09d7de4c");
extern const char n09059b08_998964c[] __asm__("s_0998964c");
extern const CHBTraceInfo t09059b08_9d7de40 __asm__("d_09d7de40");
extern const char n09059b08_9989678[] __asm__("s_09989678");
extern const CHBTraceInfo t09059b08_9d7de34 __asm__("d_09d7de34");
extern const char n09059b08_99896a4[] __asm__("s_099896a4");
extern const CHBTraceInfo t09059b08_9d7de28 __asm__("d_09d7de28");
extern const char n09059b08_99896d4[] __asm__("s_099896d4");
extern const CHBTraceInfo t09059b08_9d7de1c __asm__("d_09d7de1c");
extern const char n09059b08_9989714[] __asm__("s_09989714");
extern const CHBTraceInfo t09059b08_9d7de10 __asm__("d_09d7de10");
extern const char n09059b08_9989750[] __asm__("s_09989750");
extern const CHBTraceInfo t09059b08_9d7de04 __asm__("d_09d7de04");
extern const char n09059b08_9989788[] __asm__("s_09989788");
extern const CHBTraceInfo t09059b08_9d7ddf8 __asm__("d_09d7ddf8");
extern const char n09059b08_99897b8[] __asm__("s_099897b8");
extern const CHBTraceInfo t09059b08_9d7ddec __asm__("d_09d7ddec");
extern const char n09059b08_99897e8[] __asm__("s_099897e8");
extern const CHBTraceInfo t09059b08_9d7dde0 __asm__("d_09d7dde0");
extern const char n09059b08_998981c[] __asm__("s_0998981c");
extern const CHBTraceInfo t09059b08_9d7dddc __asm__("d_09d7dddc");
extern const char n09059b08_9989858[] __asm__("s_09989858");
void f09059b08(int initialize, int priority) __asm__("FUN_09059b08");

void f09059b08(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09059b08_9d7de70, n09059b08_99895d4);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7de64, n09059b08_99895fc);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7de58, n09059b08_9989624);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7de4c, n09059b08_998964c);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7de40, n09059b08_9989678);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7de34, n09059b08_99896a4);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7de28, n09059b08_99896d4);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7de1c, n09059b08_9989714);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7de10, n09059b08_9989750);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7de04, n09059b08_9989788);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09059b08_9d7ddf8, n09059b08_99897b8);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7ddec, n09059b08_99897e8);
    if (int c = g)
        traceInfoInit(&t09059b08_9d7dde0, n09059b08_998981c);
    if (int c = g)
        traceInfoInitB(&t09059b08_9d7dddc, n09059b08_9989858);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t09059b08_9d7dddc);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7dde0);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7ddec);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7ddf8);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7de04);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7de10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09059b08_9d7de1c);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7de28);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7de34);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7de40);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09059b08_9d7de4c);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7de58);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7de64);
    if (int c = g)
        traceInfoFini(&t09059b08_9d7de70);
}

extern const CHBTraceInfo t0905c65c_9d7df10 __asm__("d_09d7df10");
extern const char n0905c65c_998a514[] __asm__("s_0998a514");
extern const CHBTraceInfo t0905c65c_9d7df04 __asm__("d_09d7df04");
extern const char n0905c65c_998a538[] __asm__("s_0998a538");
extern const CHBTraceInfo t0905c65c_9d7def8 __asm__("d_09d7def8");
extern const char n0905c65c_998a55c[] __asm__("s_0998a55c");
extern const CHBTraceInfo t0905c65c_9d7deec __asm__("d_09d7deec");
extern const char n0905c65c_998a57c[] __asm__("s_0998a57c");
extern const CHBTraceInfo t0905c65c_9d7dee0 __asm__("d_09d7dee0");
extern const char n0905c65c_998a5a0[] __asm__("s_0998a5a0");
extern const CHBTraceInfo t0905c65c_9d7ded4 __asm__("d_09d7ded4");
extern const char n0905c65c_998a5c8[] __asm__("s_0998a5c8");
extern const CHBTraceInfo t0905c65c_9d7dec8 __asm__("d_09d7dec8");
extern const char n0905c65c_998a5f0[] __asm__("s_0998a5f0");
extern const CHBTraceInfo t0905c65c_9d7debc __asm__("d_09d7debc");
extern const char n0905c65c_998a628[] __asm__("s_0998a628");
extern const CHBTraceInfo t0905c65c_9d7deb0 __asm__("d_09d7deb0");
extern const char n0905c65c_998a65c[] __asm__("s_0998a65c");
extern const CHBTraceInfo t0905c65c_9d7dea4 __asm__("d_09d7dea4");
extern const char n0905c65c_998a68c[] __asm__("s_0998a68c");
extern const CHBTraceInfo t0905c65c_9d7de98 __asm__("d_09d7de98");
extern const char n0905c65c_998a6b4[] __asm__("s_0998a6b4");
extern const CHBTraceInfo t0905c65c_9d7de8c __asm__("d_09d7de8c");
extern const char n0905c65c_998a6e0[] __asm__("s_0998a6e0");
extern const CHBTraceInfo t0905c65c_9d7de80 __asm__("d_09d7de80");
extern const char n0905c65c_998a710[] __asm__("s_0998a710");
extern const CHBTraceInfo t0905c65c_9d7de7c __asm__("d_09d7de7c");
extern const char n0905c65c_998a744[] __asm__("s_0998a744");
void f0905c65c(int initialize, int priority) __asm__("FUN_0905c65c");

void f0905c65c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7df10, n0905c65c_998a514);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7df04, n0905c65c_998a538);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7def8, n0905c65c_998a55c);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7deec, n0905c65c_998a57c);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7dee0, n0905c65c_998a5a0);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7ded4, n0905c65c_998a5c8);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7dec8, n0905c65c_998a5f0);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7debc, n0905c65c_998a628);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7deb0, n0905c65c_998a65c);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7dea4, n0905c65c_998a68c);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7de98, n0905c65c_998a6b4);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7de8c, n0905c65c_998a6e0);
    if (int c = g)
        traceInfoInit(&t0905c65c_9d7de80, n0905c65c_998a710);
    if (int c = g)
        traceInfoInitB(&t0905c65c_9d7de7c, n0905c65c_998a744);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t0905c65c_9d7de7c);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7de80);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7de8c);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7de98);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7dea4);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7deb0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7debc);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7dec8);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7ded4);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7dee0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7deec);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7def8);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7df04);
    if (int c = g)
        traceInfoFini(&t0905c65c_9d7df10);
}

extern const CHBTraceInfo t0905dc68_9d7dfb0 __asm__("d_09d7dfb0");
extern const char n0905dc68_998ae60[] __asm__("s_0998ae60");
extern const CHBTraceInfo t0905dc68_9d7dfa4 __asm__("d_09d7dfa4");
extern const char n0905dc68_998ae8c[] __asm__("s_0998ae8c");
extern const CHBTraceInfo t0905dc68_9d7df98 __asm__("d_09d7df98");
extern const char n0905dc68_998aeb8[] __asm__("s_0998aeb8");
extern const CHBTraceInfo t0905dc68_9d7df8c __asm__("d_09d7df8c");
extern const char n0905dc68_998aee0[] __asm__("s_0998aee0");
extern const CHBTraceInfo t0905dc68_9d7df80 __asm__("d_09d7df80");
extern const char n0905dc68_998af0c[] __asm__("s_0998af0c");
extern const CHBTraceInfo t0905dc68_9d7df74 __asm__("d_09d7df74");
extern const char n0905dc68_998af3c[] __asm__("s_0998af3c");
extern const CHBTraceInfo t0905dc68_9d7df68 __asm__("d_09d7df68");
extern const char n0905dc68_998af6c[] __asm__("s_0998af6c");
extern const CHBTraceInfo t0905dc68_9d7df5c __asm__("d_09d7df5c");
extern const char n0905dc68_998afac[] __asm__("s_0998afac");
extern const CHBTraceInfo t0905dc68_9d7df50 __asm__("d_09d7df50");
extern const char n0905dc68_998afe8[] __asm__("s_0998afe8");
extern const CHBTraceInfo t0905dc68_9d7df44 __asm__("d_09d7df44");
extern const char n0905dc68_998b020[] __asm__("s_0998b020");
extern const CHBTraceInfo t0905dc68_9d7df38 __asm__("d_09d7df38");
extern const char n0905dc68_998b050[] __asm__("s_0998b050");
extern const CHBTraceInfo t0905dc68_9d7df2c __asm__("d_09d7df2c");
extern const char n0905dc68_998b084[] __asm__("s_0998b084");
extern const CHBTraceInfo t0905dc68_9d7df20 __asm__("d_09d7df20");
extern const char n0905dc68_998b0bc[] __asm__("s_0998b0bc");
extern const CHBTraceInfo t0905dc68_9d7df1c __asm__("d_09d7df1c");
extern const char n0905dc68_998b0f8[] __asm__("s_0998b0f8");
void f0905dc68(int initialize, int priority) __asm__("FUN_0905dc68");

void f0905dc68(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7dfb0, n0905dc68_998ae60);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7dfa4, n0905dc68_998ae8c);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df98, n0905dc68_998aeb8);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df8c, n0905dc68_998aee0);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df80, n0905dc68_998af0c);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df74, n0905dc68_998af3c);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df68, n0905dc68_998af6c);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df5c, n0905dc68_998afac);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df50, n0905dc68_998afe8);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df44, n0905dc68_998b020);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df38, n0905dc68_998b050);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df2c, n0905dc68_998b084);
    if (int c = g)
        traceInfoInit(&t0905dc68_9d7df20, n0905dc68_998b0bc);
    if (int c = g)
        traceInfoInitB(&t0905dc68_9d7df1c, n0905dc68_998b0f8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t0905dc68_9d7df1c);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df20);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df2c);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df38);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df44);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df50);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df5c);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df68);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df74);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df80);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df8c);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7df98);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7dfa4);
    if (int c = g)
        traceInfoFini(&t0905dc68_9d7dfb0);
}

extern const CHBTraceInfo t0908fc1c_9d7e670 __asm__("d_09d7e670");
extern const char n0908fc1c_9991498[] __asm__("s_09991498");
extern const CHBTraceInfo t0908fc1c_9d7e664 __asm__("d_09d7e664");
extern const char n0908fc1c_99914c4[] __asm__("s_099914c4");
extern const CHBTraceInfo t0908fc1c_9d7e658 __asm__("d_09d7e658");
extern const char n0908fc1c_99914f0[] __asm__("s_099914f0");
extern const CHBTraceInfo t0908fc1c_9d7e64c __asm__("d_09d7e64c");
extern const char n0908fc1c_9991518[] __asm__("s_09991518");
extern const CHBTraceInfo t0908fc1c_9d7e640 __asm__("d_09d7e640");
extern const char n0908fc1c_9991544[] __asm__("s_09991544");
extern const CHBTraceInfo t0908fc1c_9d7e634 __asm__("d_09d7e634");
extern const char n0908fc1c_9991574[] __asm__("s_09991574");
extern const CHBTraceInfo t0908fc1c_9d7e628 __asm__("d_09d7e628");
extern const char n0908fc1c_99915a4[] __asm__("s_099915a4");
extern const CHBTraceInfo t0908fc1c_9d7e61c __asm__("d_09d7e61c");
extern const char n0908fc1c_99915e4[] __asm__("s_099915e4");
extern const CHBTraceInfo t0908fc1c_9d7e610 __asm__("d_09d7e610");
extern const char n0908fc1c_9991620[] __asm__("s_09991620");
extern const CHBTraceInfo t0908fc1c_9d7e604 __asm__("d_09d7e604");
extern const char n0908fc1c_9991658[] __asm__("s_09991658");
extern const CHBTraceInfo t0908fc1c_9d7e5f8 __asm__("d_09d7e5f8");
extern const char n0908fc1c_9991688[] __asm__("s_09991688");
extern const CHBTraceInfo t0908fc1c_9d7e5ec __asm__("d_09d7e5ec");
extern const char n0908fc1c_99916bc[] __asm__("s_099916bc");
extern const CHBTraceInfo t0908fc1c_9d7e5e0 __asm__("d_09d7e5e0");
extern const char n0908fc1c_99916f4[] __asm__("s_099916f4");
extern const CHBTraceInfo t0908fc1c_9d7e5dc __asm__("d_09d7e5dc");
extern const char n0908fc1c_9991730[] __asm__("s_09991730");
void f0908fc1c(int initialize, int priority) __asm__("FUN_0908fc1c");

void f0908fc1c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e670, n0908fc1c_9991498);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e664, n0908fc1c_99914c4);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e658, n0908fc1c_99914f0);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e64c, n0908fc1c_9991518);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e640, n0908fc1c_9991544);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e634, n0908fc1c_9991574);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e628, n0908fc1c_99915a4);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e61c, n0908fc1c_99915e4);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e610, n0908fc1c_9991620);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e604, n0908fc1c_9991658);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e5f8, n0908fc1c_9991688);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e5ec, n0908fc1c_99916bc);
    if (int c = g)
        traceInfoInit(&t0908fc1c_9d7e5e0, n0908fc1c_99916f4);
    if (int c = g)
        traceInfoInitB(&t0908fc1c_9d7e5dc, n0908fc1c_9991730);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t0908fc1c_9d7e5dc);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e5e0);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e5ec);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e5f8);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e604);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e610);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e61c);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e628);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e634);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e640);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e64c);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e658);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e664);
    if (int c = g)
        traceInfoFini(&t0908fc1c_9d7e670);
}

extern const CHBTraceInfo t09092dd0_9d7e710 __asm__("d_09d7e710");
extern const char n09092dd0_9992978[] __asm__("s_09992978");
extern const CHBTraceInfo t09092dd0_9d7e704 __asm__("d_09d7e704");
extern const char n09092dd0_99929a0[] __asm__("s_099929a0");
extern const CHBTraceInfo t09092dd0_9d7e6f8 __asm__("d_09d7e6f8");
extern const char n09092dd0_99929c8[] __asm__("s_099929c8");
extern const CHBTraceInfo t09092dd0_9d7e6ec __asm__("d_09d7e6ec");
extern const char n09092dd0_99929f0[] __asm__("s_099929f0");
extern const CHBTraceInfo t09092dd0_9d7e6e0 __asm__("d_09d7e6e0");
extern const char n09092dd0_9992a1c[] __asm__("s_09992a1c");
extern const CHBTraceInfo t09092dd0_9d7e6d4 __asm__("d_09d7e6d4");
extern const char n09092dd0_9992a48[] __asm__("s_09992a48");
extern const CHBTraceInfo t09092dd0_9d7e6c8 __asm__("d_09d7e6c8");
extern const char n09092dd0_9992a78[] __asm__("s_09992a78");
extern const CHBTraceInfo t09092dd0_9d7e6bc __asm__("d_09d7e6bc");
extern const char n09092dd0_9992ab8[] __asm__("s_09992ab8");
extern const CHBTraceInfo t09092dd0_9d7e6b0 __asm__("d_09d7e6b0");
extern const char n09092dd0_9992af4[] __asm__("s_09992af4");
extern const CHBTraceInfo t09092dd0_9d7e6a4 __asm__("d_09d7e6a4");
extern const char n09092dd0_9992b2c[] __asm__("s_09992b2c");
extern const CHBTraceInfo t09092dd0_9d7e698 __asm__("d_09d7e698");
extern const char n09092dd0_9992b5c[] __asm__("s_09992b5c");
extern const CHBTraceInfo t09092dd0_9d7e68c __asm__("d_09d7e68c");
extern const char n09092dd0_9992b8c[] __asm__("s_09992b8c");
extern const CHBTraceInfo t09092dd0_9d7e680 __asm__("d_09d7e680");
extern const char n09092dd0_9992bc0[] __asm__("s_09992bc0");
extern const CHBTraceInfo t09092dd0_9d7e67c __asm__("d_09d7e67c");
extern const char n09092dd0_9992bfc[] __asm__("s_09992bfc");
void f09092dd0(int initialize, int priority) __asm__("FUN_09092dd0");

void f09092dd0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e710, n09092dd0_9992978);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e704, n09092dd0_99929a0);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e6f8, n09092dd0_99929c8);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e6ec, n09092dd0_99929f0);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e6e0, n09092dd0_9992a1c);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e6d4, n09092dd0_9992a48);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e6c8, n09092dd0_9992a78);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e6bc, n09092dd0_9992ab8);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e6b0, n09092dd0_9992af4);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e6a4, n09092dd0_9992b2c);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e698, n09092dd0_9992b5c);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e68c, n09092dd0_9992b8c);
    if (int c = g)
        traceInfoInit(&t09092dd0_9d7e680, n09092dd0_9992bc0);
    if (int c = g)
        traceInfoInitB(&t09092dd0_9d7e67c, n09092dd0_9992bfc);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t09092dd0_9d7e67c);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e680);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e68c);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e698);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e6a4);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e6b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e6bc);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e6c8);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e6d4);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e6e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e6ec);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e6f8);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e704);
    if (int c = g)
        traceInfoFini(&t09092dd0_9d7e710);
}

extern const CHBTraceInfo t090949ec_9d7e7b0 __asm__("d_09d7e7b0");
extern const char n090949ec_99938d8[] __asm__("s_099938d8");
extern const CHBTraceInfo t090949ec_9d7e7a4 __asm__("d_09d7e7a4");
extern const char n090949ec_9993908[] __asm__("s_09993908");
extern const CHBTraceInfo t090949ec_9d7e798 __asm__("d_09d7e798");
extern const char n090949ec_9993938[] __asm__("s_09993938");
extern const CHBTraceInfo t090949ec_9d7e78c __asm__("d_09d7e78c");
extern const char n090949ec_9993964[] __asm__("s_09993964");
extern const CHBTraceInfo t090949ec_9d7e780 __asm__("d_09d7e780");
extern const char n090949ec_9993994[] __asm__("s_09993994");
extern const CHBTraceInfo t090949ec_9d7e774 __asm__("d_09d7e774");
extern const char n090949ec_99939c8[] __asm__("s_099939c8");
extern const CHBTraceInfo t090949ec_9d7e768 __asm__("d_09d7e768");
extern const char n090949ec_99939fc[] __asm__("s_099939fc");
extern const CHBTraceInfo t090949ec_9d7e75c __asm__("d_09d7e75c");
extern const char n090949ec_9993a40[] __asm__("s_09993a40");
extern const CHBTraceInfo t090949ec_9d7e750 __asm__("d_09d7e750");
extern const char n090949ec_9993a80[] __asm__("s_09993a80");
extern const CHBTraceInfo t090949ec_9d7e744 __asm__("d_09d7e744");
extern const char n090949ec_9993abc[] __asm__("s_09993abc");
extern const CHBTraceInfo t090949ec_9d7e738 __asm__("d_09d7e738");
extern const char n090949ec_9993af0[] __asm__("s_09993af0");
extern const CHBTraceInfo t090949ec_9d7e72c __asm__("d_09d7e72c");
extern const char n090949ec_9993b28[] __asm__("s_09993b28");
extern const CHBTraceInfo t090949ec_9d7e720 __asm__("d_09d7e720");
extern const char n090949ec_9993b64[] __asm__("s_09993b64");
extern const CHBTraceInfo t090949ec_9d7e71c __asm__("d_09d7e71c");
extern const char n090949ec_9993ba4[] __asm__("s_09993ba4");
void f090949ec(int initialize, int priority) __asm__("FUN_090949ec");

void f090949ec(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e7b0, n090949ec_99938d8);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e7a4, n090949ec_9993908);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e798, n090949ec_9993938);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e78c, n090949ec_9993964);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e780, n090949ec_9993994);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e774, n090949ec_99939c8);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e768, n090949ec_99939fc);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e75c, n090949ec_9993a40);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e750, n090949ec_9993a80);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e744, n090949ec_9993abc);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e738, n090949ec_9993af0);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e72c, n090949ec_9993b28);
    if (int c = g)
        traceInfoInit(&t090949ec_9d7e720, n090949ec_9993b64);
    if (int c = g)
        traceInfoInitB(&t090949ec_9d7e71c, n090949ec_9993ba4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090949ec_9d7e71c);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e720);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e72c);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e738);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e744);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e750);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e75c);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e768);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e774);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e780);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e78c);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e798);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e7a4);
    if (int c = g)
        traceInfoFini(&t090949ec_9d7e7b0);
}

extern const CHBTraceInfo t09098c8c_9d7e850 __asm__("d_09d7e850");
extern const char n09098c8c_999559c[] __asm__("s_0999559c");
extern const CHBTraceInfo t09098c8c_9d7e844 __asm__("d_09d7e844");
extern const char n09098c8c_99955c4[] __asm__("s_099955c4");
extern const CHBTraceInfo t09098c8c_9d7e838 __asm__("d_09d7e838");
extern const char n09098c8c_99955ec[] __asm__("s_099955ec");
extern const CHBTraceInfo t09098c8c_9d7e82c __asm__("d_09d7e82c");
extern const char n09098c8c_9995614[] __asm__("s_09995614");
extern const CHBTraceInfo t09098c8c_9d7e820 __asm__("d_09d7e820");
extern const char n09098c8c_9995640[] __asm__("s_09995640");
extern const CHBTraceInfo t09098c8c_9d7e814 __asm__("d_09d7e814");
extern const char n09098c8c_999566c[] __asm__("s_0999566c");
extern const CHBTraceInfo t09098c8c_9d7e808 __asm__("d_09d7e808");
extern const char n09098c8c_999569c[] __asm__("s_0999569c");
extern const CHBTraceInfo t09098c8c_9d7e7fc __asm__("d_09d7e7fc");
extern const char n09098c8c_99956dc[] __asm__("s_099956dc");
extern const CHBTraceInfo t09098c8c_9d7e7f0 __asm__("d_09d7e7f0");
extern const char n09098c8c_9995718[] __asm__("s_09995718");
extern const CHBTraceInfo t09098c8c_9d7e7e4 __asm__("d_09d7e7e4");
extern const char n09098c8c_9995750[] __asm__("s_09995750");
extern const CHBTraceInfo t09098c8c_9d7e7d8 __asm__("d_09d7e7d8");
extern const char n09098c8c_9995780[] __asm__("s_09995780");
extern const CHBTraceInfo t09098c8c_9d7e7cc __asm__("d_09d7e7cc");
extern const char n09098c8c_99957b0[] __asm__("s_099957b0");
extern const CHBTraceInfo t09098c8c_9d7e7c0 __asm__("d_09d7e7c0");
extern const char n09098c8c_99957e4[] __asm__("s_099957e4");
extern const CHBTraceInfo t09098c8c_9d7e7bc __asm__("d_09d7e7bc");
extern const char n09098c8c_9995820[] __asm__("s_09995820");
void f09098c8c(int initialize, int priority) __asm__("FUN_09098c8c");

void f09098c8c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e850, n09098c8c_999559c);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e844, n09098c8c_99955c4);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e838, n09098c8c_99955ec);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e82c, n09098c8c_9995614);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e820, n09098c8c_9995640);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e814, n09098c8c_999566c);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e808, n09098c8c_999569c);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e7fc, n09098c8c_99956dc);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e7f0, n09098c8c_9995718);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e7e4, n09098c8c_9995750);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e7d8, n09098c8c_9995780);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e7cc, n09098c8c_99957b0);
    if (int c = g)
        traceInfoInit(&t09098c8c_9d7e7c0, n09098c8c_99957e4);
    if (int c = g)
        traceInfoInitB(&t09098c8c_9d7e7bc, n09098c8c_9995820);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t09098c8c_9d7e7bc);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e7c0);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e7cc);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e7d8);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e7e4);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e7f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e7fc);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e808);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e814);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e820);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e82c);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e838);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e844);
    if (int c = g)
        traceInfoFini(&t09098c8c_9d7e850);
}

extern const CHBTraceInfo t0909b7b8_9d7e8f0 __asm__("d_09d7e8f0");
extern const char n0909b7b8_9996930[] __asm__("s_09996930");
extern const CHBTraceInfo t0909b7b8_9d7e8e4 __asm__("d_09d7e8e4");
extern const char n0909b7b8_9996958[] __asm__("s_09996958");
extern const CHBTraceInfo t0909b7b8_9d7e8d8 __asm__("d_09d7e8d8");
extern const char n0909b7b8_9996980[] __asm__("s_09996980");
extern const CHBTraceInfo t0909b7b8_9d7e8cc __asm__("d_09d7e8cc");
extern const char n0909b7b8_99969a4[] __asm__("s_099969a4");
extern const CHBTraceInfo t0909b7b8_9d7e8c0 __asm__("d_09d7e8c0");
extern const char n0909b7b8_99969cc[] __asm__("s_099969cc");
extern const CHBTraceInfo t0909b7b8_9d7e8b4 __asm__("d_09d7e8b4");
extern const char n0909b7b8_99969f8[] __asm__("s_099969f8");
extern const CHBTraceInfo t0909b7b8_9d7e8a8 __asm__("d_09d7e8a8");
extern const char n0909b7b8_9996a24[] __asm__("s_09996a24");
extern const CHBTraceInfo t0909b7b8_9d7e89c __asm__("d_09d7e89c");
extern const char n0909b7b8_9996a60[] __asm__("s_09996a60");
extern const CHBTraceInfo t0909b7b8_9d7e890 __asm__("d_09d7e890");
extern const char n0909b7b8_9996a98[] __asm__("s_09996a98");
extern const CHBTraceInfo t0909b7b8_9d7e884 __asm__("d_09d7e884");
extern const char n0909b7b8_9996acc[] __asm__("s_09996acc");
extern const CHBTraceInfo t0909b7b8_9d7e878 __asm__("d_09d7e878");
extern const char n0909b7b8_9996af8[] __asm__("s_09996af8");
extern const CHBTraceInfo t0909b7b8_9d7e86c __asm__("d_09d7e86c");
extern const char n0909b7b8_9996b28[] __asm__("s_09996b28");
extern const CHBTraceInfo t0909b7b8_9d7e860 __asm__("d_09d7e860");
extern const char n0909b7b8_9996b5c[] __asm__("s_09996b5c");
extern const CHBTraceInfo t0909b7b8_9d7e85c __asm__("d_09d7e85c");
extern const char n0909b7b8_9996b94[] __asm__("s_09996b94");
void f0909b7b8(int initialize, int priority) __asm__("FUN_0909b7b8");

void f0909b7b8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e8f0, n0909b7b8_9996930);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e8e4, n0909b7b8_9996958);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e8d8, n0909b7b8_9996980);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e8cc, n0909b7b8_99969a4);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e8c0, n0909b7b8_99969cc);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e8b4, n0909b7b8_99969f8);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e8a8, n0909b7b8_9996a24);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e89c, n0909b7b8_9996a60);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e890, n0909b7b8_9996a98);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e884, n0909b7b8_9996acc);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e878, n0909b7b8_9996af8);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e86c, n0909b7b8_9996b28);
    if (int c = g)
        traceInfoInit(&t0909b7b8_9d7e860, n0909b7b8_9996b5c);
    if (int c = g)
        traceInfoInitB(&t0909b7b8_9d7e85c, n0909b7b8_9996b94);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t0909b7b8_9d7e85c);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e860);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e86c);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e878);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e884);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e890);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e89c);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e8a8);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e8b4);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e8c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e8cc);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e8d8);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e8e4);
    if (int c = g)
        traceInfoFini(&t0909b7b8_9d7e8f0);
}

extern const CHBTraceInfo t0909d7c0_9d7e990 __asm__("d_09d7e990");
extern const char n0909d7c0_9997710[] __asm__("s_09997710");
extern const CHBTraceInfo t0909d7c0_9d7e984 __asm__("d_09d7e984");
extern const char n0909d7c0_9997738[] __asm__("s_09997738");
extern const CHBTraceInfo t0909d7c0_9d7e978 __asm__("d_09d7e978");
extern const char n0909d7c0_9997760[] __asm__("s_09997760");
extern const CHBTraceInfo t0909d7c0_9d7e96c __asm__("d_09d7e96c");
extern const char n0909d7c0_9997788[] __asm__("s_09997788");
extern const CHBTraceInfo t0909d7c0_9d7e960 __asm__("d_09d7e960");
extern const char n0909d7c0_99977b4[] __asm__("s_099977b4");
extern const CHBTraceInfo t0909d7c0_9d7e954 __asm__("d_09d7e954");
extern const char n0909d7c0_99977e0[] __asm__("s_099977e0");
extern const CHBTraceInfo t0909d7c0_9d7e948 __asm__("d_09d7e948");
extern const char n0909d7c0_9997810[] __asm__("s_09997810");
extern const CHBTraceInfo t0909d7c0_9d7e93c __asm__("d_09d7e93c");
extern const char n0909d7c0_9997850[] __asm__("s_09997850");
extern const CHBTraceInfo t0909d7c0_9d7e930 __asm__("d_09d7e930");
extern const char n0909d7c0_999788c[] __asm__("s_0999788c");
extern const CHBTraceInfo t0909d7c0_9d7e924 __asm__("d_09d7e924");
extern const char n0909d7c0_99978c4[] __asm__("s_099978c4");
extern const CHBTraceInfo t0909d7c0_9d7e918 __asm__("d_09d7e918");
extern const char n0909d7c0_99978f4[] __asm__("s_099978f4");
extern const CHBTraceInfo t0909d7c0_9d7e90c __asm__("d_09d7e90c");
extern const char n0909d7c0_9997924[] __asm__("s_09997924");
extern const CHBTraceInfo t0909d7c0_9d7e900 __asm__("d_09d7e900");
extern const char n0909d7c0_9997958[] __asm__("s_09997958");
extern const CHBTraceInfo t0909d7c0_9d7e8fc __asm__("d_09d7e8fc");
extern const char n0909d7c0_9997994[] __asm__("s_09997994");
void f0909d7c0(int initialize, int priority) __asm__("FUN_0909d7c0");

void f0909d7c0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e990, n0909d7c0_9997710);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e984, n0909d7c0_9997738);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e978, n0909d7c0_9997760);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e96c, n0909d7c0_9997788);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e960, n0909d7c0_99977b4);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e954, n0909d7c0_99977e0);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e948, n0909d7c0_9997810);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e93c, n0909d7c0_9997850);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e930, n0909d7c0_999788c);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e924, n0909d7c0_99978c4);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e918, n0909d7c0_99978f4);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e90c, n0909d7c0_9997924);
    if (int c = g)
        traceInfoInit(&t0909d7c0_9d7e900, n0909d7c0_9997958);
    if (int c = g)
        traceInfoInitB(&t0909d7c0_9d7e8fc, n0909d7c0_9997994);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t0909d7c0_9d7e8fc);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e900);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e90c);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e918);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e924);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e930);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e93c);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e948);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e954);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e960);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e96c);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e978);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e984);
    if (int c = g)
        traceInfoFini(&t0909d7c0_9d7e990);
}

extern const CHBTraceInfo t090a46dc_9d7ea30 __asm__("d_09d7ea30");
extern const char n090a46dc_999ab58[] __asm__("s_0999ab58");
extern const CHBTraceInfo t090a46dc_9d7ea24 __asm__("d_09d7ea24");
extern const char n090a46dc_999ab84[] __asm__("s_0999ab84");
extern const CHBTraceInfo t090a46dc_9d7ea18 __asm__("d_09d7ea18");
extern const char n090a46dc_999abb0[] __asm__("s_0999abb0");
extern const CHBTraceInfo t090a46dc_9d7ea0c __asm__("d_09d7ea0c");
extern const char n090a46dc_999abd8[] __asm__("s_0999abd8");
extern const CHBTraceInfo t090a46dc_9d7ea00 __asm__("d_09d7ea00");
extern const char n090a46dc_999ac04[] __asm__("s_0999ac04");
extern const CHBTraceInfo t090a46dc_9d7e9f4 __asm__("d_09d7e9f4");
extern const char n090a46dc_999ac34[] __asm__("s_0999ac34");
extern const CHBTraceInfo t090a46dc_9d7e9e8 __asm__("d_09d7e9e8");
extern const char n090a46dc_999ac64[] __asm__("s_0999ac64");
extern const CHBTraceInfo t090a46dc_9d7e9dc __asm__("d_09d7e9dc");
extern const char n090a46dc_999aca4[] __asm__("s_0999aca4");
extern const CHBTraceInfo t090a46dc_9d7e9d0 __asm__("d_09d7e9d0");
extern const char n090a46dc_999ace0[] __asm__("s_0999ace0");
extern const CHBTraceInfo t090a46dc_9d7e9c4 __asm__("d_09d7e9c4");
extern const char n090a46dc_999ad18[] __asm__("s_0999ad18");
extern const CHBTraceInfo t090a46dc_9d7e9b8 __asm__("d_09d7e9b8");
extern const char n090a46dc_999ad48[] __asm__("s_0999ad48");
extern const CHBTraceInfo t090a46dc_9d7e9ac __asm__("d_09d7e9ac");
extern const char n090a46dc_999ad7c[] __asm__("s_0999ad7c");
extern const CHBTraceInfo t090a46dc_9d7e9a0 __asm__("d_09d7e9a0");
extern const char n090a46dc_999adb4[] __asm__("s_0999adb4");
extern const CHBTraceInfo t090a46dc_9d7e99c __asm__("d_09d7e99c");
extern const char n090a46dc_999adf0[] __asm__("s_0999adf0");
void f090a46dc(int initialize, int priority) __asm__("FUN_090a46dc");

void f090a46dc(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7ea30, n090a46dc_999ab58);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7ea24, n090a46dc_999ab84);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7ea18, n090a46dc_999abb0);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7ea0c, n090a46dc_999abd8);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7ea00, n090a46dc_999ac04);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7e9f4, n090a46dc_999ac34);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7e9e8, n090a46dc_999ac64);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7e9dc, n090a46dc_999aca4);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7e9d0, n090a46dc_999ace0);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7e9c4, n090a46dc_999ad18);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7e9b8, n090a46dc_999ad48);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7e9ac, n090a46dc_999ad7c);
    if (int c = g)
        traceInfoInit(&t090a46dc_9d7e9a0, n090a46dc_999adb4);
    if (int c = g)
        traceInfoInitB(&t090a46dc_9d7e99c, n090a46dc_999adf0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090a46dc_9d7e99c);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7e9a0);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7e9ac);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7e9b8);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7e9c4);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7e9d0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7e9dc);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7e9e8);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7e9f4);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7ea00);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7ea0c);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7ea18);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7ea24);
    if (int c = g)
        traceInfoFini(&t090a46dc_9d7ea30);
}

extern const CHBTraceInfo t090a9a5c_9d7ead0 __asm__("d_09d7ead0");
extern const char n090a9a5c_999d61c[] __asm__("s_0999d61c");
extern const CHBTraceInfo t090a9a5c_9d7eac4 __asm__("d_09d7eac4");
extern const char n090a9a5c_999d648[] __asm__("s_0999d648");
extern const CHBTraceInfo t090a9a5c_9d7eab8 __asm__("d_09d7eab8");
extern const char n090a9a5c_999d674[] __asm__("s_0999d674");
extern const CHBTraceInfo t090a9a5c_9d7eaac __asm__("d_09d7eaac");
extern const char n090a9a5c_999d69c[] __asm__("s_0999d69c");
extern const CHBTraceInfo t090a9a5c_9d7eaa0 __asm__("d_09d7eaa0");
extern const char n090a9a5c_999d6c8[] __asm__("s_0999d6c8");
extern const CHBTraceInfo t090a9a5c_9d7ea94 __asm__("d_09d7ea94");
extern const char n090a9a5c_999d6f8[] __asm__("s_0999d6f8");
extern const CHBTraceInfo t090a9a5c_9d7ea88 __asm__("d_09d7ea88");
extern const char n090a9a5c_999d728[] __asm__("s_0999d728");
extern const CHBTraceInfo t090a9a5c_9d7ea7c __asm__("d_09d7ea7c");
extern const char n090a9a5c_999d768[] __asm__("s_0999d768");
extern const CHBTraceInfo t090a9a5c_9d7ea70 __asm__("d_09d7ea70");
extern const char n090a9a5c_999d7a4[] __asm__("s_0999d7a4");
extern const CHBTraceInfo t090a9a5c_9d7ea64 __asm__("d_09d7ea64");
extern const char n090a9a5c_999d7dc[] __asm__("s_0999d7dc");
extern const CHBTraceInfo t090a9a5c_9d7ea58 __asm__("d_09d7ea58");
extern const char n090a9a5c_999d80c[] __asm__("s_0999d80c");
extern const CHBTraceInfo t090a9a5c_9d7ea4c __asm__("d_09d7ea4c");
extern const char n090a9a5c_999d840[] __asm__("s_0999d840");
extern const CHBTraceInfo t090a9a5c_9d7ea40 __asm__("d_09d7ea40");
extern const char n090a9a5c_999d878[] __asm__("s_0999d878");
extern const CHBTraceInfo t090a9a5c_9d7ea3c __asm__("d_09d7ea3c");
extern const char n090a9a5c_999d8b4[] __asm__("s_0999d8b4");
void f090a9a5c(int initialize, int priority) __asm__("FUN_090a9a5c");

void f090a9a5c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7ead0, n090a9a5c_999d61c);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7eac4, n090a9a5c_999d648);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7eab8, n090a9a5c_999d674);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7eaac, n090a9a5c_999d69c);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7eaa0, n090a9a5c_999d6c8);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7ea94, n090a9a5c_999d6f8);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7ea88, n090a9a5c_999d728);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7ea7c, n090a9a5c_999d768);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7ea70, n090a9a5c_999d7a4);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7ea64, n090a9a5c_999d7dc);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7ea58, n090a9a5c_999d80c);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7ea4c, n090a9a5c_999d840);
    if (int c = g)
        traceInfoInit(&t090a9a5c_9d7ea40, n090a9a5c_999d878);
    if (int c = g)
        traceInfoInitB(&t090a9a5c_9d7ea3c, n090a9a5c_999d8b4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090a9a5c_9d7ea3c);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7ea40);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7ea4c);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7ea58);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7ea64);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7ea70);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7ea7c);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7ea88);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7ea94);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7eaa0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7eaac);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7eab8);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7eac4);
    if (int c = g)
        traceInfoFini(&t090a9a5c_9d7ead0);
}

extern const CHBTraceInfo t090acc10_9d7eb70 __asm__("d_09d7eb70");
extern const char n090acc10_999f158[] __asm__("s_0999f158");
extern const CHBTraceInfo t090acc10_9d7eb64 __asm__("d_09d7eb64");
extern const char n090acc10_999f18c[] __asm__("s_0999f18c");
extern const CHBTraceInfo t090acc10_9d7eb58 __asm__("d_09d7eb58");
extern const char n090acc10_999f1c0[] __asm__("s_0999f1c0");
extern const CHBTraceInfo t090acc10_9d7eb4c __asm__("d_09d7eb4c");
extern const char n090acc10_999f1f0[] __asm__("s_0999f1f0");
extern const CHBTraceInfo t090acc10_9d7eb40 __asm__("d_09d7eb40");
extern const char n090acc10_999f224[] __asm__("s_0999f224");
extern const CHBTraceInfo t090acc10_9d7eb34 __asm__("d_09d7eb34");
extern const char n090acc10_999f25c[] __asm__("s_0999f25c");
extern const CHBTraceInfo t090acc10_9d7eb28 __asm__("d_09d7eb28");
extern const char n090acc10_999f294[] __asm__("s_0999f294");
extern const CHBTraceInfo t090acc10_9d7eb1c __asm__("d_09d7eb1c");
extern const char n090acc10_999f2dc[] __asm__("s_0999f2dc");
extern const CHBTraceInfo t090acc10_9d7eb10 __asm__("d_09d7eb10");
extern const char n090acc10_999f320[] __asm__("s_0999f320");
extern const CHBTraceInfo t090acc10_9d7eb04 __asm__("d_09d7eb04");
extern const char n090acc10_999f360[] __asm__("s_0999f360");
extern const CHBTraceInfo t090acc10_9d7eaf8 __asm__("d_09d7eaf8");
extern const char n090acc10_999f398[] __asm__("s_0999f398");
extern const CHBTraceInfo t090acc10_9d7eaec __asm__("d_09d7eaec");
extern const char n090acc10_999f3d4[] __asm__("s_0999f3d4");
extern const CHBTraceInfo t090acc10_9d7eae0 __asm__("d_09d7eae0");
extern const char n090acc10_999f414[] __asm__("s_0999f414");
extern const CHBTraceInfo t090acc10_9d7eadc __asm__("d_09d7eadc");
extern const char n090acc10_999f458[] __asm__("s_0999f458");
void f090acc10(int initialize, int priority) __asm__("FUN_090acc10");

void f090acc10(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eb70, n090acc10_999f158);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eb64, n090acc10_999f18c);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eb58, n090acc10_999f1c0);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eb4c, n090acc10_999f1f0);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eb40, n090acc10_999f224);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eb34, n090acc10_999f25c);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eb28, n090acc10_999f294);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eb1c, n090acc10_999f2dc);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eb10, n090acc10_999f320);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eb04, n090acc10_999f360);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eaf8, n090acc10_999f398);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eaec, n090acc10_999f3d4);
    if (int c = g)
        traceInfoInit(&t090acc10_9d7eae0, n090acc10_999f414);
    if (int c = g)
        traceInfoInitB(&t090acc10_9d7eadc, n090acc10_999f458);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090acc10_9d7eadc);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eae0);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eaec);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eaf8);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eb04);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eb10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eb1c);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eb28);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eb34);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eb40);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eb4c);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eb58);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eb64);
    if (int c = g)
        traceInfoFini(&t090acc10_9d7eb70);
}

extern const CHBTraceInfo t090b1264_9d7ec10 __asm__("d_09d7ec10");
extern const char n090b1264_99a0c10[] __asm__("s_099a0c10");
extern const CHBTraceInfo t090b1264_9d7ec04 __asm__("d_09d7ec04");
extern const char n090b1264_99a0c38[] __asm__("s_099a0c38");
extern const CHBTraceInfo t090b1264_9d7ebf8 __asm__("d_09d7ebf8");
extern const char n090b1264_99a0c60[] __asm__("s_099a0c60");
extern const CHBTraceInfo t090b1264_9d7ebec __asm__("d_09d7ebec");
extern const char n090b1264_99a0c88[] __asm__("s_099a0c88");
extern const CHBTraceInfo t090b1264_9d7ebe0 __asm__("d_09d7ebe0");
extern const char n090b1264_99a0cb4[] __asm__("s_099a0cb4");
extern const CHBTraceInfo t090b1264_9d7ebd4 __asm__("d_09d7ebd4");
extern const char n090b1264_99a0ce0[] __asm__("s_099a0ce0");
extern const CHBTraceInfo t090b1264_9d7ebc8 __asm__("d_09d7ebc8");
extern const char n090b1264_99a0d10[] __asm__("s_099a0d10");
extern const CHBTraceInfo t090b1264_9d7ebbc __asm__("d_09d7ebbc");
extern const char n090b1264_99a0d4c[] __asm__("s_099a0d4c");
extern const CHBTraceInfo t090b1264_9d7ebb0 __asm__("d_09d7ebb0");
extern const char n090b1264_99a0d84[] __asm__("s_099a0d84");
extern const CHBTraceInfo t090b1264_9d7eba4 __asm__("d_09d7eba4");
extern const char n090b1264_99a0dbc[] __asm__("s_099a0dbc");
extern const CHBTraceInfo t090b1264_9d7eb98 __asm__("d_09d7eb98");
extern const char n090b1264_99a0dec[] __asm__("s_099a0dec");
extern const CHBTraceInfo t090b1264_9d7eb8c __asm__("d_09d7eb8c");
extern const char n090b1264_99a0e1c[] __asm__("s_099a0e1c");
extern const CHBTraceInfo t090b1264_9d7eb80 __asm__("d_09d7eb80");
extern const char n090b1264_99a0e50[] __asm__("s_099a0e50");
extern const CHBTraceInfo t090b1264_9d7eb7c __asm__("d_09d7eb7c");
extern const char n090b1264_99a0e8c[] __asm__("s_099a0e8c");
void f090b1264(int initialize, int priority) __asm__("FUN_090b1264");

void f090b1264(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090b1264_9d7ec10, n090b1264_99a0c10);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7ec04, n090b1264_99a0c38);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7ebf8, n090b1264_99a0c60);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7ebec, n090b1264_99a0c88);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7ebe0, n090b1264_99a0cb4);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7ebd4, n090b1264_99a0ce0);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7ebc8, n090b1264_99a0d10);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7ebbc, n090b1264_99a0d4c);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7ebb0, n090b1264_99a0d84);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7eba4, n090b1264_99a0dbc);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090b1264_9d7eb98, n090b1264_99a0dec);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7eb8c, n090b1264_99a0e1c);
    if (int c = g)
        traceInfoInit(&t090b1264_9d7eb80, n090b1264_99a0e50);
    if (int c = g)
        traceInfoInitB(&t090b1264_9d7eb7c, n090b1264_99a0e8c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090b1264_9d7eb7c);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7eb80);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7eb8c);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7eb98);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7eba4);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7ebb0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090b1264_9d7ebbc);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7ebc8);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7ebd4);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7ebe0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090b1264_9d7ebec);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7ebf8);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7ec04);
    if (int c = g)
        traceInfoFini(&t090b1264_9d7ec10);
}

extern const CHBTraceInfo t090b3e38_9d7ecb0 __asm__("d_09d7ecb0");
extern const char n090b3e38_99a23e8[] __asm__("s_099a23e8");
extern const CHBTraceInfo t090b3e38_9d7eca4 __asm__("d_09d7eca4");
extern const char n090b3e38_99a2410[] __asm__("s_099a2410");
extern const CHBTraceInfo t090b3e38_9d7ec98 __asm__("d_09d7ec98");
extern const char n090b3e38_99a2438[] __asm__("s_099a2438");
extern const CHBTraceInfo t090b3e38_9d7ec8c __asm__("d_09d7ec8c");
extern const char n090b3e38_99a2460[] __asm__("s_099a2460");
extern const CHBTraceInfo t090b3e38_9d7ec80 __asm__("d_09d7ec80");
extern const char n090b3e38_99a248c[] __asm__("s_099a248c");
extern const CHBTraceInfo t090b3e38_9d7ec74 __asm__("d_09d7ec74");
extern const char n090b3e38_99a24b8[] __asm__("s_099a24b8");
extern const CHBTraceInfo t090b3e38_9d7ec68 __asm__("d_09d7ec68");
extern const char n090b3e38_99a24e8[] __asm__("s_099a24e8");
extern const CHBTraceInfo t090b3e38_9d7ec5c __asm__("d_09d7ec5c");
extern const char n090b3e38_99a2524[] __asm__("s_099a2524");
extern const CHBTraceInfo t090b3e38_9d7ec50 __asm__("d_09d7ec50");
extern const char n090b3e38_99a255c[] __asm__("s_099a255c");
extern const CHBTraceInfo t090b3e38_9d7ec44 __asm__("d_09d7ec44");
extern const char n090b3e38_99a2594[] __asm__("s_099a2594");
extern const CHBTraceInfo t090b3e38_9d7ec38 __asm__("d_09d7ec38");
extern const char n090b3e38_99a25c4[] __asm__("s_099a25c4");
extern const CHBTraceInfo t090b3e38_9d7ec2c __asm__("d_09d7ec2c");
extern const char n090b3e38_99a25f4[] __asm__("s_099a25f4");
extern const CHBTraceInfo t090b3e38_9d7ec20 __asm__("d_09d7ec20");
extern const char n090b3e38_99a2628[] __asm__("s_099a2628");
extern const CHBTraceInfo t090b3e38_9d7ec1c __asm__("d_09d7ec1c");
extern const char n090b3e38_99a2664[] __asm__("s_099a2664");
void f090b3e38(int initialize, int priority) __asm__("FUN_090b3e38");

void f090b3e38(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ecb0, n090b3e38_99a23e8);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7eca4, n090b3e38_99a2410);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec98, n090b3e38_99a2438);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec8c, n090b3e38_99a2460);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec80, n090b3e38_99a248c);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec74, n090b3e38_99a24b8);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec68, n090b3e38_99a24e8);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec5c, n090b3e38_99a2524);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec50, n090b3e38_99a255c);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec44, n090b3e38_99a2594);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec38, n090b3e38_99a25c4);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec2c, n090b3e38_99a25f4);
    if (int c = g)
        traceInfoInit(&t090b3e38_9d7ec20, n090b3e38_99a2628);
    if (int c = g)
        traceInfoInitB(&t090b3e38_9d7ec1c, n090b3e38_99a2664);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090b3e38_9d7ec1c);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec20);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec2c);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec38);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec44);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec50);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec5c);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec68);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec74);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec80);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec8c);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ec98);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7eca4);
    if (int c = g)
        traceInfoFini(&t090b3e38_9d7ecb0);
}

extern const CHBTraceInfo t090b6e5c_9d7ed50 __asm__("d_09d7ed50");
extern const char n090b6e5c_99a3c80[] __asm__("s_099a3c80");
extern const CHBTraceInfo t090b6e5c_9d7ed44 __asm__("d_09d7ed44");
extern const char n090b6e5c_99a3cb0[] __asm__("s_099a3cb0");
extern const CHBTraceInfo t090b6e5c_9d7ed38 __asm__("d_09d7ed38");
extern const char n090b6e5c_99a3ce0[] __asm__("s_099a3ce0");
extern const CHBTraceInfo t090b6e5c_9d7ed2c __asm__("d_09d7ed2c");
extern const char n090b6e5c_99a3d10[] __asm__("s_099a3d10");
extern const CHBTraceInfo t090b6e5c_9d7ed20 __asm__("d_09d7ed20");
extern const char n090b6e5c_99a3d44[] __asm__("s_099a3d44");
extern const CHBTraceInfo t090b6e5c_9d7ed14 __asm__("d_09d7ed14");
extern const char n090b6e5c_99a3d78[] __asm__("s_099a3d78");
extern const CHBTraceInfo t090b6e5c_9d7ed08 __asm__("d_09d7ed08");
extern const char n090b6e5c_99a3db0[] __asm__("s_099a3db0");
extern const CHBTraceInfo t090b6e5c_9d7ecfc __asm__("d_09d7ecfc");
extern const char n090b6e5c_99a3df4[] __asm__("s_099a3df4");
extern const CHBTraceInfo t090b6e5c_9d7ecf0 __asm__("d_09d7ecf0");
extern const char n090b6e5c_99a3e34[] __asm__("s_099a3e34");
extern const CHBTraceInfo t090b6e5c_9d7ece4 __asm__("d_09d7ece4");
extern const char n090b6e5c_99a3e74[] __asm__("s_099a3e74");
extern const CHBTraceInfo t090b6e5c_9d7ecd8 __asm__("d_09d7ecd8");
extern const char n090b6e5c_99a3eac[] __asm__("s_099a3eac");
extern const CHBTraceInfo t090b6e5c_9d7eccc __asm__("d_09d7eccc");
extern const char n090b6e5c_99a3ee4[] __asm__("s_099a3ee4");
extern const CHBTraceInfo t090b6e5c_9d7ecc0 __asm__("d_09d7ecc0");
extern const char n090b6e5c_99a3f20[] __asm__("s_099a3f20");
extern const CHBTraceInfo t090b6e5c_9d7ecbc __asm__("d_09d7ecbc");
extern const char n090b6e5c_99a3f64[] __asm__("s_099a3f64");
void f090b6e5c(int initialize, int priority) __asm__("FUN_090b6e5c");

void f090b6e5c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ed50, n090b6e5c_99a3c80);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ed44, n090b6e5c_99a3cb0);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ed38, n090b6e5c_99a3ce0);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ed2c, n090b6e5c_99a3d10);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ed20, n090b6e5c_99a3d44);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ed14, n090b6e5c_99a3d78);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ed08, n090b6e5c_99a3db0);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ecfc, n090b6e5c_99a3df4);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ecf0, n090b6e5c_99a3e34);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ece4, n090b6e5c_99a3e74);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ecd8, n090b6e5c_99a3eac);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7eccc, n090b6e5c_99a3ee4);
    if (int c = g)
        traceInfoInit(&t090b6e5c_9d7ecc0, n090b6e5c_99a3f20);
    if (int c = g)
        traceInfoInitB(&t090b6e5c_9d7ecbc, n090b6e5c_99a3f64);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090b6e5c_9d7ecbc);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ecc0);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7eccc);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ecd8);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ece4);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ecf0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ecfc);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ed08);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ed14);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ed20);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ed2c);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ed38);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ed44);
    if (int c = g)
        traceInfoFini(&t090b6e5c_9d7ed50);
}

extern const CHBTraceInfo t090b9c00_9d7edf0 __asm__("d_09d7edf0");
extern const char n090b9c00_99a51dc[] __asm__("s_099a51dc");
extern const CHBTraceInfo t090b9c00_9d7ede4 __asm__("d_09d7ede4");
extern const char n090b9c00_99a5208[] __asm__("s_099a5208");
extern const CHBTraceInfo t090b9c00_9d7edd8 __asm__("d_09d7edd8");
extern const char n090b9c00_99a5234[] __asm__("s_099a5234");
extern const CHBTraceInfo t090b9c00_9d7edcc __asm__("d_09d7edcc");
extern const char n090b9c00_99a525c[] __asm__("s_099a525c");
extern const CHBTraceInfo t090b9c00_9d7edc0 __asm__("d_09d7edc0");
extern const char n090b9c00_99a5288[] __asm__("s_099a5288");
extern const CHBTraceInfo t090b9c00_9d7edb4 __asm__("d_09d7edb4");
extern const char n090b9c00_99a52b8[] __asm__("s_099a52b8");
extern const CHBTraceInfo t090b9c00_9d7eda8 __asm__("d_09d7eda8");
extern const char n090b9c00_99a52e8[] __asm__("s_099a52e8");
extern const CHBTraceInfo t090b9c00_9d7ed9c __asm__("d_09d7ed9c");
extern const char n090b9c00_99a5328[] __asm__("s_099a5328");
extern const CHBTraceInfo t090b9c00_9d7ed90 __asm__("d_09d7ed90");
extern const char n090b9c00_99a5364[] __asm__("s_099a5364");
extern const CHBTraceInfo t090b9c00_9d7ed84 __asm__("d_09d7ed84");
extern const char n090b9c00_99a539c[] __asm__("s_099a539c");
extern const CHBTraceInfo t090b9c00_9d7ed78 __asm__("d_09d7ed78");
extern const char n090b9c00_99a53cc[] __asm__("s_099a53cc");
extern const CHBTraceInfo t090b9c00_9d7ed6c __asm__("d_09d7ed6c");
extern const char n090b9c00_99a5400[] __asm__("s_099a5400");
extern const CHBTraceInfo t090b9c00_9d7ed60 __asm__("d_09d7ed60");
extern const char n090b9c00_99a5438[] __asm__("s_099a5438");
extern const CHBTraceInfo t090b9c00_9d7ed5c __asm__("d_09d7ed5c");
extern const char n090b9c00_99a5474[] __asm__("s_099a5474");
void f090b9c00(int initialize, int priority) __asm__("FUN_090b9c00");

void f090b9c00(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7edf0, n090b9c00_99a51dc);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7ede4, n090b9c00_99a5208);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7edd8, n090b9c00_99a5234);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7edcc, n090b9c00_99a525c);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7edc0, n090b9c00_99a5288);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7edb4, n090b9c00_99a52b8);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7eda8, n090b9c00_99a52e8);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7ed9c, n090b9c00_99a5328);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7ed90, n090b9c00_99a5364);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7ed84, n090b9c00_99a539c);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7ed78, n090b9c00_99a53cc);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7ed6c, n090b9c00_99a5400);
    if (int c = g)
        traceInfoInit(&t090b9c00_9d7ed60, n090b9c00_99a5438);
    if (int c = g)
        traceInfoInitB(&t090b9c00_9d7ed5c, n090b9c00_99a5474);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090b9c00_9d7ed5c);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7ed60);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7ed6c);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7ed78);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7ed84);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7ed90);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7ed9c);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7eda8);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7edb4);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7edc0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7edcc);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7edd8);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7ede4);
    if (int c = g)
        traceInfoFini(&t090b9c00_9d7edf0);
}

extern const CHBTraceInfo t090bce4c_9d7ee90 __asm__("d_09d7ee90");
extern const char n090bce4c_99a6ebc[] __asm__("s_099a6ebc");
extern const CHBTraceInfo t090bce4c_9d7ee84 __asm__("d_09d7ee84");
extern const char n090bce4c_99a6ef0[] __asm__("s_099a6ef0");
extern const CHBTraceInfo t090bce4c_9d7ee78 __asm__("d_09d7ee78");
extern const char n090bce4c_99a6f24[] __asm__("s_099a6f24");
extern const CHBTraceInfo t090bce4c_9d7ee6c __asm__("d_09d7ee6c");
extern const char n090bce4c_99a6f58[] __asm__("s_099a6f58");
extern const CHBTraceInfo t090bce4c_9d7ee60 __asm__("d_09d7ee60");
extern const char n090bce4c_99a6f90[] __asm__("s_099a6f90");
extern const CHBTraceInfo t090bce4c_9d7ee54 __asm__("d_09d7ee54");
extern const char n090bce4c_99a6fc8[] __asm__("s_099a6fc8");
extern const CHBTraceInfo t090bce4c_9d7ee48 __asm__("d_09d7ee48");
extern const char n090bce4c_99a7004[] __asm__("s_099a7004");
extern const CHBTraceInfo t090bce4c_9d7ee3c __asm__("d_09d7ee3c");
extern const char n090bce4c_99a704c[] __asm__("s_099a704c");
extern const CHBTraceInfo t090bce4c_9d7ee30 __asm__("d_09d7ee30");
extern const char n090bce4c_99a7090[] __asm__("s_099a7090");
extern const CHBTraceInfo t090bce4c_9d7ee24 __asm__("d_09d7ee24");
extern const char n090bce4c_99a70d4[] __asm__("s_099a70d4");
extern const CHBTraceInfo t090bce4c_9d7ee18 __asm__("d_09d7ee18");
extern const char n090bce4c_99a7110[] __asm__("s_099a7110");
extern const CHBTraceInfo t090bce4c_9d7ee0c __asm__("d_09d7ee0c");
extern const char n090bce4c_99a714c[] __asm__("s_099a714c");
extern const CHBTraceInfo t090bce4c_9d7ee00 __asm__("d_09d7ee00");
extern const char n090bce4c_99a718c[] __asm__("s_099a718c");
extern const CHBTraceInfo t090bce4c_9d7edfc __asm__("d_09d7edfc");
extern const char n090bce4c_99a71d4[] __asm__("s_099a71d4");
void f090bce4c(int initialize, int priority) __asm__("FUN_090bce4c");

void f090bce4c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee90, n090bce4c_99a6ebc);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee84, n090bce4c_99a6ef0);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee78, n090bce4c_99a6f24);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee6c, n090bce4c_99a6f58);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee60, n090bce4c_99a6f90);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee54, n090bce4c_99a6fc8);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee48, n090bce4c_99a7004);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee3c, n090bce4c_99a704c);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee30, n090bce4c_99a7090);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee24, n090bce4c_99a70d4);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee18, n090bce4c_99a7110);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee0c, n090bce4c_99a714c);
    if (int c = g)
        traceInfoInit(&t090bce4c_9d7ee00, n090bce4c_99a718c);
    if (int c = g)
        traceInfoInitB(&t090bce4c_9d7edfc, n090bce4c_99a71d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090bce4c_9d7edfc);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee00);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee0c);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee18);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee24);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee30);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee3c);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee48);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee54);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee60);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee6c);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee78);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee84);
    if (int c = g)
        traceInfoFini(&t090bce4c_9d7ee90);
}

extern const CHBTraceInfo t090c0d20_9d7ef30 __asm__("d_09d7ef30");
extern const char n090c0d20_99a8838[] __asm__("s_099a8838");
extern const CHBTraceInfo t090c0d20_9d7ef24 __asm__("d_09d7ef24");
extern const char n090c0d20_99a8860[] __asm__("s_099a8860");
extern const CHBTraceInfo t090c0d20_9d7ef18 __asm__("d_09d7ef18");
extern const char n090c0d20_99a8888[] __asm__("s_099a8888");
extern const CHBTraceInfo t090c0d20_9d7ef0c __asm__("d_09d7ef0c");
extern const char n090c0d20_99a88b0[] __asm__("s_099a88b0");
extern const CHBTraceInfo t090c0d20_9d7ef00 __asm__("d_09d7ef00");
extern const char n090c0d20_99a88dc[] __asm__("s_099a88dc");
extern const CHBTraceInfo t090c0d20_9d7eef4 __asm__("d_09d7eef4");
extern const char n090c0d20_99a8908[] __asm__("s_099a8908");
extern const CHBTraceInfo t090c0d20_9d7eee8 __asm__("d_09d7eee8");
extern const char n090c0d20_99a8938[] __asm__("s_099a8938");
extern const CHBTraceInfo t090c0d20_9d7eedc __asm__("d_09d7eedc");
extern const char n090c0d20_99a8974[] __asm__("s_099a8974");
extern const CHBTraceInfo t090c0d20_9d7eed0 __asm__("d_09d7eed0");
extern const char n090c0d20_99a89ac[] __asm__("s_099a89ac");
extern const CHBTraceInfo t090c0d20_9d7eec4 __asm__("d_09d7eec4");
extern const char n090c0d20_99a89e4[] __asm__("s_099a89e4");
extern const CHBTraceInfo t090c0d20_9d7eeb8 __asm__("d_09d7eeb8");
extern const char n090c0d20_99a8a14[] __asm__("s_099a8a14");
extern const CHBTraceInfo t090c0d20_9d7eeac __asm__("d_09d7eeac");
extern const char n090c0d20_99a8a44[] __asm__("s_099a8a44");
extern const CHBTraceInfo t090c0d20_9d7eea0 __asm__("d_09d7eea0");
extern const char n090c0d20_99a8a78[] __asm__("s_099a8a78");
extern const CHBTraceInfo t090c0d20_9d7ee9c __asm__("d_09d7ee9c");
extern const char n090c0d20_99a8ab4[] __asm__("s_099a8ab4");
void f090c0d20(int initialize, int priority) __asm__("FUN_090c0d20");

void f090c0d20(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7ef30, n090c0d20_99a8838);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7ef24, n090c0d20_99a8860);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7ef18, n090c0d20_99a8888);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7ef0c, n090c0d20_99a88b0);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7ef00, n090c0d20_99a88dc);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7eef4, n090c0d20_99a8908);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7eee8, n090c0d20_99a8938);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7eedc, n090c0d20_99a8974);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7eed0, n090c0d20_99a89ac);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7eec4, n090c0d20_99a89e4);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7eeb8, n090c0d20_99a8a14);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7eeac, n090c0d20_99a8a44);
    if (int c = g)
        traceInfoInit(&t090c0d20_9d7eea0, n090c0d20_99a8a78);
    if (int c = g)
        traceInfoInitB(&t090c0d20_9d7ee9c, n090c0d20_99a8ab4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090c0d20_9d7ee9c);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7eea0);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7eeac);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7eeb8);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7eec4);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7eed0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7eedc);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7eee8);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7eef4);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7ef00);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7ef0c);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7ef18);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7ef24);
    if (int c = g)
        traceInfoFini(&t090c0d20_9d7ef30);
}

extern const CHBTraceInfo t090c3924_9d7efd0 __asm__("d_09d7efd0");
extern const char n090c3924_99a99a0[] __asm__("s_099a99a0");
extern const CHBTraceInfo t090c3924_9d7efc4 __asm__("d_09d7efc4");
extern const char n090c3924_99a99cc[] __asm__("s_099a99cc");
extern const CHBTraceInfo t090c3924_9d7efb8 __asm__("d_09d7efb8");
extern const char n090c3924_99a99f8[] __asm__("s_099a99f8");
extern const CHBTraceInfo t090c3924_9d7efac __asm__("d_09d7efac");
extern const char n090c3924_99a9a20[] __asm__("s_099a9a20");
extern const CHBTraceInfo t090c3924_9d7efa0 __asm__("d_09d7efa0");
extern const char n090c3924_99a9a4c[] __asm__("s_099a9a4c");
extern const CHBTraceInfo t090c3924_9d7ef94 __asm__("d_09d7ef94");
extern const char n090c3924_99a9a7c[] __asm__("s_099a9a7c");
extern const CHBTraceInfo t090c3924_9d7ef88 __asm__("d_09d7ef88");
extern const char n090c3924_99a9aac[] __asm__("s_099a9aac");
extern const CHBTraceInfo t090c3924_9d7ef7c __asm__("d_09d7ef7c");
extern const char n090c3924_99a9aec[] __asm__("s_099a9aec");
extern const CHBTraceInfo t090c3924_9d7ef70 __asm__("d_09d7ef70");
extern const char n090c3924_99a9b28[] __asm__("s_099a9b28");
extern const CHBTraceInfo t090c3924_9d7ef64 __asm__("d_09d7ef64");
extern const char n090c3924_99a9b60[] __asm__("s_099a9b60");
extern const CHBTraceInfo t090c3924_9d7ef58 __asm__("d_09d7ef58");
extern const char n090c3924_99a9b90[] __asm__("s_099a9b90");
extern const CHBTraceInfo t090c3924_9d7ef4c __asm__("d_09d7ef4c");
extern const char n090c3924_99a9bc4[] __asm__("s_099a9bc4");
extern const CHBTraceInfo t090c3924_9d7ef40 __asm__("d_09d7ef40");
extern const char n090c3924_99a9bfc[] __asm__("s_099a9bfc");
extern const CHBTraceInfo t090c3924_9d7ef3c __asm__("d_09d7ef3c");
extern const char n090c3924_99a9c38[] __asm__("s_099a9c38");
void f090c3924(int initialize, int priority) __asm__("FUN_090c3924");

void f090c3924(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090c3924_9d7efd0, n090c3924_99a99a0);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7efc4, n090c3924_99a99cc);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7efb8, n090c3924_99a99f8);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7efac, n090c3924_99a9a20);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7efa0, n090c3924_99a9a4c);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7ef94, n090c3924_99a9a7c);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7ef88, n090c3924_99a9aac);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7ef7c, n090c3924_99a9aec);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7ef70, n090c3924_99a9b28);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7ef64, n090c3924_99a9b60);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090c3924_9d7ef58, n090c3924_99a9b90);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7ef4c, n090c3924_99a9bc4);
    if (int c = g)
        traceInfoInit(&t090c3924_9d7ef40, n090c3924_99a9bfc);
    if (int c = g)
        traceInfoInitB(&t090c3924_9d7ef3c, n090c3924_99a9c38);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090c3924_9d7ef3c);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7ef40);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7ef4c);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7ef58);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7ef64);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7ef70);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090c3924_9d7ef7c);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7ef88);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7ef94);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7efa0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090c3924_9d7efac);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7efb8);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7efc4);
    if (int c = g)
        traceInfoFini(&t090c3924_9d7efd0);
}

extern const CHBTraceInfo t090c5770_9d7f070 __asm__("d_09d7f070");
extern const char n090c5770_99aa794[] __asm__("s_099aa794");
extern const CHBTraceInfo t090c5770_9d7f064 __asm__("d_09d7f064");
extern const char n090c5770_99aa7c4[] __asm__("s_099aa7c4");
extern const CHBTraceInfo t090c5770_9d7f058 __asm__("d_09d7f058");
extern const char n090c5770_99aa7f4[] __asm__("s_099aa7f4");
extern const CHBTraceInfo t090c5770_9d7f04c __asm__("d_09d7f04c");
extern const char n090c5770_99aa820[] __asm__("s_099aa820");
extern const CHBTraceInfo t090c5770_9d7f040 __asm__("d_09d7f040");
extern const char n090c5770_99aa850[] __asm__("s_099aa850");
extern const CHBTraceInfo t090c5770_9d7f034 __asm__("d_09d7f034");
extern const char n090c5770_99aa884[] __asm__("s_099aa884");
extern const CHBTraceInfo t090c5770_9d7f028 __asm__("d_09d7f028");
extern const char n090c5770_99aa8b8[] __asm__("s_099aa8b8");
extern const CHBTraceInfo t090c5770_9d7f01c __asm__("d_09d7f01c");
extern const char n090c5770_99aa8fc[] __asm__("s_099aa8fc");
extern const CHBTraceInfo t090c5770_9d7f010 __asm__("d_09d7f010");
extern const char n090c5770_99aa93c[] __asm__("s_099aa93c");
extern const CHBTraceInfo t090c5770_9d7f004 __asm__("d_09d7f004");
extern const char n090c5770_99aa978[] __asm__("s_099aa978");
extern const CHBTraceInfo t090c5770_9d7eff8 __asm__("d_09d7eff8");
extern const char n090c5770_99aa9ac[] __asm__("s_099aa9ac");
extern const CHBTraceInfo t090c5770_9d7efec __asm__("d_09d7efec");
extern const char n090c5770_99aa9e4[] __asm__("s_099aa9e4");
extern const CHBTraceInfo t090c5770_9d7efe0 __asm__("d_09d7efe0");
extern const char n090c5770_99aaa20[] __asm__("s_099aaa20");
extern const CHBTraceInfo t090c5770_9d7efdc __asm__("d_09d7efdc");
extern const char n090c5770_99aaa60[] __asm__("s_099aaa60");
void f090c5770(int initialize, int priority) __asm__("FUN_090c5770");

void f090c5770(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090c5770_9d7f070, n090c5770_99aa794);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7f064, n090c5770_99aa7c4);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7f058, n090c5770_99aa7f4);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7f04c, n090c5770_99aa820);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7f040, n090c5770_99aa850);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7f034, n090c5770_99aa884);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7f028, n090c5770_99aa8b8);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7f01c, n090c5770_99aa8fc);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7f010, n090c5770_99aa93c);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7f004, n090c5770_99aa978);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090c5770_9d7eff8, n090c5770_99aa9ac);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7efec, n090c5770_99aa9e4);
    if (int c = g)
        traceInfoInit(&t090c5770_9d7efe0, n090c5770_99aaa20);
    if (int c = g)
        traceInfoInitB(&t090c5770_9d7efdc, n090c5770_99aaa60);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090c5770_9d7efdc);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7efe0);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7efec);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7eff8);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7f004);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7f010);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090c5770_9d7f01c);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7f028);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7f034);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7f040);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090c5770_9d7f04c);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7f058);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7f064);
    if (int c = g)
        traceInfoFini(&t090c5770_9d7f070);
}

extern const CHBTraceInfo t090c885c_9d7f110 __asm__("d_09d7f110");
extern const char n090c885c_99abcd0[] __asm__("s_099abcd0");
extern const CHBTraceInfo t090c885c_9d7f104 __asm__("d_09d7f104");
extern const char n090c885c_99abd00[] __asm__("s_099abd00");
extern const CHBTraceInfo t090c885c_9d7f0f8 __asm__("d_09d7f0f8");
extern const char n090c885c_99abd30[] __asm__("s_099abd30");
extern const CHBTraceInfo t090c885c_9d7f0ec __asm__("d_09d7f0ec");
extern const char n090c885c_99abd60[] __asm__("s_099abd60");
extern const CHBTraceInfo t090c885c_9d7f0e0 __asm__("d_09d7f0e0");
extern const char n090c885c_99abd94[] __asm__("s_099abd94");
extern const CHBTraceInfo t090c885c_9d7f0d4 __asm__("d_09d7f0d4");
extern const char n090c885c_99abdc8[] __asm__("s_099abdc8");
extern const CHBTraceInfo t090c885c_9d7f0c8 __asm__("d_09d7f0c8");
extern const char n090c885c_99abe00[] __asm__("s_099abe00");
extern const CHBTraceInfo t090c885c_9d7f0bc __asm__("d_09d7f0bc");
extern const char n090c885c_99abe48[] __asm__("s_099abe48");
extern const CHBTraceInfo t090c885c_9d7f0b0 __asm__("d_09d7f0b0");
extern const char n090c885c_99abe8c[] __asm__("s_099abe8c");
extern const CHBTraceInfo t090c885c_9d7f0a4 __asm__("d_09d7f0a4");
extern const char n090c885c_99abecc[] __asm__("s_099abecc");
extern const CHBTraceInfo t090c885c_9d7f098 __asm__("d_09d7f098");
extern const char n090c885c_99abf04[] __asm__("s_099abf04");
extern const CHBTraceInfo t090c885c_9d7f08c __asm__("d_09d7f08c");
extern const char n090c885c_99abf3c[] __asm__("s_099abf3c");
extern const CHBTraceInfo t090c885c_9d7f080 __asm__("d_09d7f080");
extern const char n090c885c_99abf78[] __asm__("s_099abf78");
extern const CHBTraceInfo t090c885c_9d7f07c __asm__("d_09d7f07c");
extern const char n090c885c_99abfbc[] __asm__("s_099abfbc");
void f090c885c(int initialize, int priority) __asm__("FUN_090c885c");

void f090c885c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f110, n090c885c_99abcd0);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f104, n090c885c_99abd00);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f0f8, n090c885c_99abd30);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f0ec, n090c885c_99abd60);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f0e0, n090c885c_99abd94);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f0d4, n090c885c_99abdc8);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f0c8, n090c885c_99abe00);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f0bc, n090c885c_99abe48);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f0b0, n090c885c_99abe8c);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f0a4, n090c885c_99abecc);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f098, n090c885c_99abf04);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f08c, n090c885c_99abf3c);
    if (int c = g)
        traceInfoInit(&t090c885c_9d7f080, n090c885c_99abf78);
    if (int c = g)
        traceInfoInitB(&t090c885c_9d7f07c, n090c885c_99abfbc);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090c885c_9d7f07c);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f080);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f08c);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f098);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f0a4);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f0b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f0bc);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f0c8);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f0d4);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f0e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f0ec);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f0f8);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f104);
    if (int c = g)
        traceInfoFini(&t090c885c_9d7f110);
}

extern const CHBTraceInfo t090caf64_9d7f1b0 __asm__("d_09d7f1b0");
extern const char n090caf64_99acfd0[] __asm__("s_099acfd0");
extern const CHBTraceInfo t090caf64_9d7f1a4 __asm__("d_09d7f1a4");
extern const char n090caf64_99ad004[] __asm__("s_099ad004");
extern const CHBTraceInfo t090caf64_9d7f198 __asm__("d_09d7f198");
extern const char n090caf64_99ad038[] __asm__("s_099ad038");
extern const CHBTraceInfo t090caf64_9d7f18c __asm__("d_09d7f18c");
extern const char n090caf64_99ad06c[] __asm__("s_099ad06c");
extern const CHBTraceInfo t090caf64_9d7f180 __asm__("d_09d7f180");
extern const char n090caf64_99ad0a4[] __asm__("s_099ad0a4");
extern const CHBTraceInfo t090caf64_9d7f174 __asm__("d_09d7f174");
extern const char n090caf64_99ad0dc[] __asm__("s_099ad0dc");
extern const CHBTraceInfo t090caf64_9d7f168 __asm__("d_09d7f168");
extern const char n090caf64_99ad118[] __asm__("s_099ad118");
extern const CHBTraceInfo t090caf64_9d7f15c __asm__("d_09d7f15c");
extern const char n090caf64_99ad160[] __asm__("s_099ad160");
extern const CHBTraceInfo t090caf64_9d7f150 __asm__("d_09d7f150");
extern const char n090caf64_99ad1a4[] __asm__("s_099ad1a4");
extern const CHBTraceInfo t090caf64_9d7f144 __asm__("d_09d7f144");
extern const char n090caf64_99ad1e8[] __asm__("s_099ad1e8");
extern const CHBTraceInfo t090caf64_9d7f138 __asm__("d_09d7f138");
extern const char n090caf64_99ad224[] __asm__("s_099ad224");
extern const CHBTraceInfo t090caf64_9d7f12c __asm__("d_09d7f12c");
extern const char n090caf64_99ad260[] __asm__("s_099ad260");
extern const CHBTraceInfo t090caf64_9d7f120 __asm__("d_09d7f120");
extern const char n090caf64_99ad2a0[] __asm__("s_099ad2a0");
extern const CHBTraceInfo t090caf64_9d7f11c __asm__("d_09d7f11c");
extern const char n090caf64_99ad2e8[] __asm__("s_099ad2e8");
void f090caf64(int initialize, int priority) __asm__("FUN_090caf64");

void f090caf64(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f1b0, n090caf64_99acfd0);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f1a4, n090caf64_99ad004);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f198, n090caf64_99ad038);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f18c, n090caf64_99ad06c);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f180, n090caf64_99ad0a4);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f174, n090caf64_99ad0dc);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f168, n090caf64_99ad118);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f15c, n090caf64_99ad160);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f150, n090caf64_99ad1a4);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f144, n090caf64_99ad1e8);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f138, n090caf64_99ad224);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f12c, n090caf64_99ad260);
    if (int c = g)
        traceInfoInit(&t090caf64_9d7f120, n090caf64_99ad2a0);
    if (int c = g)
        traceInfoInitB(&t090caf64_9d7f11c, n090caf64_99ad2e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090caf64_9d7f11c);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f120);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f12c);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f138);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f144);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f150);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f15c);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f168);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f174);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f180);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f18c);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f198);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f1a4);
    if (int c = g)
        traceInfoFini(&t090caf64_9d7f1b0);
}

extern const CHBTraceInfo t090cc590_9d7f250 __asm__("d_09d7f250");
extern const char n090cc590_99ad968[] __asm__("s_099ad968");
extern const CHBTraceInfo t090cc590_9d7f244 __asm__("d_09d7f244");
extern const char n090cc590_99ad990[] __asm__("s_099ad990");
extern const CHBTraceInfo t090cc590_9d7f238 __asm__("d_09d7f238");
extern const char n090cc590_99ad9b8[] __asm__("s_099ad9b8");
extern const CHBTraceInfo t090cc590_9d7f22c __asm__("d_09d7f22c");
extern const char n090cc590_99ad9e0[] __asm__("s_099ad9e0");
extern const CHBTraceInfo t090cc590_9d7f220 __asm__("d_09d7f220");
extern const char n090cc590_99ada0c[] __asm__("s_099ada0c");
extern const CHBTraceInfo t090cc590_9d7f214 __asm__("d_09d7f214");
extern const char n090cc590_99ada38[] __asm__("s_099ada38");
extern const CHBTraceInfo t090cc590_9d7f208 __asm__("d_09d7f208");
extern const char n090cc590_99ada68[] __asm__("s_099ada68");
extern const CHBTraceInfo t090cc590_9d7f1fc __asm__("d_09d7f1fc");
extern const char n090cc590_99adaa4[] __asm__("s_099adaa4");
extern const CHBTraceInfo t090cc590_9d7f1f0 __asm__("d_09d7f1f0");
extern const char n090cc590_99adadc[] __asm__("s_099adadc");
extern const CHBTraceInfo t090cc590_9d7f1e4 __asm__("d_09d7f1e4");
extern const char n090cc590_99adb14[] __asm__("s_099adb14");
extern const CHBTraceInfo t090cc590_9d7f1d8 __asm__("d_09d7f1d8");
extern const char n090cc590_99adb44[] __asm__("s_099adb44");
extern const CHBTraceInfo t090cc590_9d7f1cc __asm__("d_09d7f1cc");
extern const char n090cc590_99adb74[] __asm__("s_099adb74");
extern const CHBTraceInfo t090cc590_9d7f1c0 __asm__("d_09d7f1c0");
extern const char n090cc590_99adba8[] __asm__("s_099adba8");
extern const CHBTraceInfo t090cc590_9d7f1bc __asm__("d_09d7f1bc");
extern const char n090cc590_99adbe4[] __asm__("s_099adbe4");
void f090cc590(int initialize, int priority) __asm__("FUN_090cc590");

void f090cc590(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f250, n090cc590_99ad968);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f244, n090cc590_99ad990);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f238, n090cc590_99ad9b8);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f22c, n090cc590_99ad9e0);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f220, n090cc590_99ada0c);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f214, n090cc590_99ada38);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f208, n090cc590_99ada68);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f1fc, n090cc590_99adaa4);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f1f0, n090cc590_99adadc);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f1e4, n090cc590_99adb14);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f1d8, n090cc590_99adb44);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f1cc, n090cc590_99adb74);
    if (int c = g)
        traceInfoInit(&t090cc590_9d7f1c0, n090cc590_99adba8);
    if (int c = g)
        traceInfoInitB(&t090cc590_9d7f1bc, n090cc590_99adbe4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090cc590_9d7f1bc);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f1c0);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f1cc);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f1d8);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f1e4);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f1f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f1fc);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f208);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f214);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f220);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f22c);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f238);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f244);
    if (int c = g)
        traceInfoFini(&t090cc590_9d7f250);
}

extern const CHBTraceInfo t090d1bac_9d7f2f0 __asm__("d_09d7f2f0");
extern const char n090d1bac_99afb2c[] __asm__("s_099afb2c");
extern const CHBTraceInfo t090d1bac_9d7f2e4 __asm__("d_09d7f2e4");
extern const char n090d1bac_99afb50[] __asm__("s_099afb50");
extern const CHBTraceInfo t090d1bac_9d7f2d8 __asm__("d_09d7f2d8");
extern const char n090d1bac_99afb74[] __asm__("s_099afb74");
extern const CHBTraceInfo t090d1bac_9d7f2cc __asm__("d_09d7f2cc");
extern const char n090d1bac_99afb98[] __asm__("s_099afb98");
extern const CHBTraceInfo t090d1bac_9d7f2c0 __asm__("d_09d7f2c0");
extern const char n090d1bac_99afbc0[] __asm__("s_099afbc0");
extern const CHBTraceInfo t090d1bac_9d7f2b4 __asm__("d_09d7f2b4");
extern const char n090d1bac_99afbe8[] __asm__("s_099afbe8");
extern const CHBTraceInfo t090d1bac_9d7f2a8 __asm__("d_09d7f2a8");
extern const char n090d1bac_99afc14[] __asm__("s_099afc14");
extern const CHBTraceInfo t090d1bac_9d7f29c __asm__("d_09d7f29c");
extern const char n090d1bac_99afc50[] __asm__("s_099afc50");
extern const CHBTraceInfo t090d1bac_9d7f290 __asm__("d_09d7f290");
extern const char n090d1bac_99afc88[] __asm__("s_099afc88");
extern const CHBTraceInfo t090d1bac_9d7f284 __asm__("d_09d7f284");
extern const char n090d1bac_99afcbc[] __asm__("s_099afcbc");
extern const CHBTraceInfo t090d1bac_9d7f278 __asm__("d_09d7f278");
extern const char n090d1bac_99afce8[] __asm__("s_099afce8");
extern const CHBTraceInfo t090d1bac_9d7f26c __asm__("d_09d7f26c");
extern const char n090d1bac_99afd14[] __asm__("s_099afd14");
extern const CHBTraceInfo t090d1bac_9d7f260 __asm__("d_09d7f260");
extern const char n090d1bac_99afd44[] __asm__("s_099afd44");
extern const CHBTraceInfo t090d1bac_9d7f25c __asm__("d_09d7f25c");
extern const char n090d1bac_99afd7c[] __asm__("s_099afd7c");
void f090d1bac(int initialize, int priority) __asm__("FUN_090d1bac");

void f090d1bac(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f2f0, n090d1bac_99afb2c);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f2e4, n090d1bac_99afb50);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f2d8, n090d1bac_99afb74);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f2cc, n090d1bac_99afb98);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f2c0, n090d1bac_99afbc0);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f2b4, n090d1bac_99afbe8);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f2a8, n090d1bac_99afc14);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f29c, n090d1bac_99afc50);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f290, n090d1bac_99afc88);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f284, n090d1bac_99afcbc);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f278, n090d1bac_99afce8);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f26c, n090d1bac_99afd14);
    if (int c = g)
        traceInfoInit(&t090d1bac_9d7f260, n090d1bac_99afd44);
    if (int c = g)
        traceInfoInitB(&t090d1bac_9d7f25c, n090d1bac_99afd7c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090d1bac_9d7f25c);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f260);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f26c);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f278);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f284);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f290);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f29c);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f2a8);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f2b4);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f2c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f2cc);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f2d8);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f2e4);
    if (int c = g)
        traceInfoFini(&t090d1bac_9d7f2f0);
}

extern const CHBTraceInfo t090d57a0_9d7f390 __asm__("d_09d7f390");
extern const char n090d57a0_99b1354[] __asm__("s_099b1354");
extern const CHBTraceInfo t090d57a0_9d7f384 __asm__("d_09d7f384");
extern const char n090d57a0_99b1380[] __asm__("s_099b1380");
extern const CHBTraceInfo t090d57a0_9d7f378 __asm__("d_09d7f378");
extern const char n090d57a0_99b13ac[] __asm__("s_099b13ac");
extern const CHBTraceInfo t090d57a0_9d7f36c __asm__("d_09d7f36c");
extern const char n090d57a0_99b13d8[] __asm__("s_099b13d8");
extern const CHBTraceInfo t090d57a0_9d7f360 __asm__("d_09d7f360");
extern const char n090d57a0_99b1408[] __asm__("s_099b1408");
extern const CHBTraceInfo t090d57a0_9d7f354 __asm__("d_09d7f354");
extern const char n090d57a0_99b1438[] __asm__("s_099b1438");
extern const CHBTraceInfo t090d57a0_9d7f348 __asm__("d_09d7f348");
extern const char n090d57a0_99b146c[] __asm__("s_099b146c");
extern const CHBTraceInfo t090d57a0_9d7f33c __asm__("d_09d7f33c");
extern const char n090d57a0_99b14b0[] __asm__("s_099b14b0");
extern const CHBTraceInfo t090d57a0_9d7f330 __asm__("d_09d7f330");
extern const char n090d57a0_99b14f0[] __asm__("s_099b14f0");
extern const CHBTraceInfo t090d57a0_9d7f324 __asm__("d_09d7f324");
extern const char n090d57a0_99b152c[] __asm__("s_099b152c");
extern const CHBTraceInfo t090d57a0_9d7f318 __asm__("d_09d7f318");
extern const char n090d57a0_99b1560[] __asm__("s_099b1560");
extern const CHBTraceInfo t090d57a0_9d7f30c __asm__("d_09d7f30c");
extern const char n090d57a0_99b1594[] __asm__("s_099b1594");
extern const CHBTraceInfo t090d57a0_9d7f300 __asm__("d_09d7f300");
extern const char n090d57a0_99b15cc[] __asm__("s_099b15cc");
extern const CHBTraceInfo t090d57a0_9d7f2fc __asm__("d_09d7f2fc");
extern const char n090d57a0_99b160c[] __asm__("s_099b160c");
void f090d57a0(int initialize, int priority) __asm__("FUN_090d57a0");

void f090d57a0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f390, n090d57a0_99b1354);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f384, n090d57a0_99b1380);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f378, n090d57a0_99b13ac);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f36c, n090d57a0_99b13d8);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f360, n090d57a0_99b1408);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f354, n090d57a0_99b1438);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f348, n090d57a0_99b146c);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f33c, n090d57a0_99b14b0);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f330, n090d57a0_99b14f0);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f324, n090d57a0_99b152c);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f318, n090d57a0_99b1560);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f30c, n090d57a0_99b1594);
    if (int c = g)
        traceInfoInit(&t090d57a0_9d7f300, n090d57a0_99b15cc);
    if (int c = g)
        traceInfoInitB(&t090d57a0_9d7f2fc, n090d57a0_99b160c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090d57a0_9d7f2fc);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f300);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f30c);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f318);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f324);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f330);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f33c);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f348);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f354);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f360);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f36c);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f378);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f384);
    if (int c = g)
        traceInfoFini(&t090d57a0_9d7f390);
}

extern const CHBTraceInfo t090d7318_9d7f430 __asm__("d_09d7f430");
extern const char n090d7318_99b1f50[] __asm__("s_099b1f50");
extern const CHBTraceInfo t090d7318_9d7f424 __asm__("d_09d7f424");
extern const char n090d7318_99b1f78[] __asm__("s_099b1f78");
extern const CHBTraceInfo t090d7318_9d7f418 __asm__("d_09d7f418");
extern const char n090d7318_99b1fa0[] __asm__("s_099b1fa0");
extern const CHBTraceInfo t090d7318_9d7f40c __asm__("d_09d7f40c");
extern const char n090d7318_99b1fc8[] __asm__("s_099b1fc8");
extern const CHBTraceInfo t090d7318_9d7f400 __asm__("d_09d7f400");
extern const char n090d7318_99b1ff4[] __asm__("s_099b1ff4");
extern const CHBTraceInfo t090d7318_9d7f3f4 __asm__("d_09d7f3f4");
extern const char n090d7318_99b2020[] __asm__("s_099b2020");
extern const CHBTraceInfo t090d7318_9d7f3e8 __asm__("d_09d7f3e8");
extern const char n090d7318_99b2050[] __asm__("s_099b2050");
extern const CHBTraceInfo t090d7318_9d7f3dc __asm__("d_09d7f3dc");
extern const char n090d7318_99b208c[] __asm__("s_099b208c");
extern const CHBTraceInfo t090d7318_9d7f3d0 __asm__("d_09d7f3d0");
extern const char n090d7318_99b20c4[] __asm__("s_099b20c4");
extern const CHBTraceInfo t090d7318_9d7f3c4 __asm__("d_09d7f3c4");
extern const char n090d7318_99b20fc[] __asm__("s_099b20fc");
extern const CHBTraceInfo t090d7318_9d7f3b8 __asm__("d_09d7f3b8");
extern const char n090d7318_99b212c[] __asm__("s_099b212c");
extern const CHBTraceInfo t090d7318_9d7f3ac __asm__("d_09d7f3ac");
extern const char n090d7318_99b215c[] __asm__("s_099b215c");
extern const CHBTraceInfo t090d7318_9d7f3a0 __asm__("d_09d7f3a0");
extern const char n090d7318_99b2190[] __asm__("s_099b2190");
extern const CHBTraceInfo t090d7318_9d7f39c __asm__("d_09d7f39c");
extern const char n090d7318_99b21cc[] __asm__("s_099b21cc");
void f090d7318(int initialize, int priority) __asm__("FUN_090d7318");

void f090d7318(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f430, n090d7318_99b1f50);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f424, n090d7318_99b1f78);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f418, n090d7318_99b1fa0);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f40c, n090d7318_99b1fc8);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f400, n090d7318_99b1ff4);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f3f4, n090d7318_99b2020);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f3e8, n090d7318_99b2050);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f3dc, n090d7318_99b208c);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f3d0, n090d7318_99b20c4);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f3c4, n090d7318_99b20fc);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f3b8, n090d7318_99b212c);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f3ac, n090d7318_99b215c);
    if (int c = g)
        traceInfoInit(&t090d7318_9d7f3a0, n090d7318_99b2190);
    if (int c = g)
        traceInfoInitB(&t090d7318_9d7f39c, n090d7318_99b21cc);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090d7318_9d7f39c);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f3a0);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f3ac);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f3b8);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f3c4);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f3d0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f3dc);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f3e8);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f3f4);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f400);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f40c);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f418);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f424);
    if (int c = g)
        traceInfoFini(&t090d7318_9d7f430);
}

extern const CHBTraceInfo t090e7720_9d7f4d0 __asm__("d_09d7f4d0");
extern const char n090e7720_99b8744[] __asm__("s_099b8744");
extern const CHBTraceInfo t090e7720_9d7f4c4 __asm__("d_09d7f4c4");
extern const char n090e7720_99b8770[] __asm__("s_099b8770");
extern const CHBTraceInfo t090e7720_9d7f4b8 __asm__("d_09d7f4b8");
extern const char n090e7720_99b879c[] __asm__("s_099b879c");
extern const CHBTraceInfo t090e7720_9d7f4ac __asm__("d_09d7f4ac");
extern const char n090e7720_99b87c4[] __asm__("s_099b87c4");
extern const CHBTraceInfo t090e7720_9d7f4a0 __asm__("d_09d7f4a0");
extern const char n090e7720_99b87f0[] __asm__("s_099b87f0");
extern const CHBTraceInfo t090e7720_9d7f494 __asm__("d_09d7f494");
extern const char n090e7720_99b8820[] __asm__("s_099b8820");
extern const CHBTraceInfo t090e7720_9d7f488 __asm__("d_09d7f488");
extern const char n090e7720_99b8850[] __asm__("s_099b8850");
extern const CHBTraceInfo t090e7720_9d7f47c __asm__("d_09d7f47c");
extern const char n090e7720_99b8890[] __asm__("s_099b8890");
extern const CHBTraceInfo t090e7720_9d7f470 __asm__("d_09d7f470");
extern const char n090e7720_99b88cc[] __asm__("s_099b88cc");
extern const CHBTraceInfo t090e7720_9d7f464 __asm__("d_09d7f464");
extern const char n090e7720_99b8904[] __asm__("s_099b8904");
extern const CHBTraceInfo t090e7720_9d7f458 __asm__("d_09d7f458");
extern const char n090e7720_99b8934[] __asm__("s_099b8934");
extern const CHBTraceInfo t090e7720_9d7f44c __asm__("d_09d7f44c");
extern const char n090e7720_99b8968[] __asm__("s_099b8968");
extern const CHBTraceInfo t090e7720_9d7f440 __asm__("d_09d7f440");
extern const char n090e7720_99b89a0[] __asm__("s_099b89a0");
extern const CHBTraceInfo t090e7720_9d7f43c __asm__("d_09d7f43c");
extern const char n090e7720_99b89dc[] __asm__("s_099b89dc");
void f090e7720(int initialize, int priority) __asm__("FUN_090e7720");

void f090e7720(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f4d0, n090e7720_99b8744);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f4c4, n090e7720_99b8770);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f4b8, n090e7720_99b879c);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f4ac, n090e7720_99b87c4);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f4a0, n090e7720_99b87f0);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f494, n090e7720_99b8820);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f488, n090e7720_99b8850);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f47c, n090e7720_99b8890);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f470, n090e7720_99b88cc);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f464, n090e7720_99b8904);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f458, n090e7720_99b8934);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f44c, n090e7720_99b8968);
    if (int c = g)
        traceInfoInit(&t090e7720_9d7f440, n090e7720_99b89a0);
    if (int c = g)
        traceInfoInitB(&t090e7720_9d7f43c, n090e7720_99b89dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090e7720_9d7f43c);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f440);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f44c);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f458);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f464);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f470);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f47c);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f488);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f494);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f4a0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f4ac);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f4b8);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f4c4);
    if (int c = g)
        traceInfoFini(&t090e7720_9d7f4d0);
}

extern const CHBTraceInfo t090e8cc8_9d7f570 __asm__("d_09d7f570");
extern const char n090e8cc8_99b90fc[] __asm__("s_099b90fc");
extern const CHBTraceInfo t090e8cc8_9d7f564 __asm__("d_09d7f564");
extern const char n090e8cc8_99b9130[] __asm__("s_099b9130");
extern const CHBTraceInfo t090e8cc8_9d7f558 __asm__("d_09d7f558");
extern const char n090e8cc8_99b9164[] __asm__("s_099b9164");
extern const CHBTraceInfo t090e8cc8_9d7f54c __asm__("d_09d7f54c");
extern const char n090e8cc8_99b9194[] __asm__("s_099b9194");
extern const CHBTraceInfo t090e8cc8_9d7f540 __asm__("d_09d7f540");
extern const char n090e8cc8_99b91c8[] __asm__("s_099b91c8");
extern const CHBTraceInfo t090e8cc8_9d7f534 __asm__("d_09d7f534");
extern const char n090e8cc8_99b9200[] __asm__("s_099b9200");
extern const CHBTraceInfo t090e8cc8_9d7f528 __asm__("d_09d7f528");
extern const char n090e8cc8_99b9238[] __asm__("s_099b9238");
extern const CHBTraceInfo t090e8cc8_9d7f51c __asm__("d_09d7f51c");
extern const char n090e8cc8_99b9280[] __asm__("s_099b9280");
extern const CHBTraceInfo t090e8cc8_9d7f510 __asm__("d_09d7f510");
extern const char n090e8cc8_99b92c4[] __asm__("s_099b92c4");
extern const CHBTraceInfo t090e8cc8_9d7f504 __asm__("d_09d7f504");
extern const char n090e8cc8_99b9304[] __asm__("s_099b9304");
extern const CHBTraceInfo t090e8cc8_9d7f4f8 __asm__("d_09d7f4f8");
extern const char n090e8cc8_99b933c[] __asm__("s_099b933c");
extern const CHBTraceInfo t090e8cc8_9d7f4ec __asm__("d_09d7f4ec");
extern const char n090e8cc8_99b9378[] __asm__("s_099b9378");
extern const CHBTraceInfo t090e8cc8_9d7f4e0 __asm__("d_09d7f4e0");
extern const char n090e8cc8_99b93b8[] __asm__("s_099b93b8");
extern const CHBTraceInfo t090e8cc8_9d7f4dc __asm__("d_09d7f4dc");
extern const char n090e8cc8_99b93fc[] __asm__("s_099b93fc");
void f090e8cc8(int initialize, int priority) __asm__("FUN_090e8cc8");

void f090e8cc8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f570, n090e8cc8_99b90fc);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f564, n090e8cc8_99b9130);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f558, n090e8cc8_99b9164);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f54c, n090e8cc8_99b9194);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f540, n090e8cc8_99b91c8);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f534, n090e8cc8_99b9200);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f528, n090e8cc8_99b9238);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f51c, n090e8cc8_99b9280);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f510, n090e8cc8_99b92c4);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f504, n090e8cc8_99b9304);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f4f8, n090e8cc8_99b933c);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f4ec, n090e8cc8_99b9378);
    if (int c = g)
        traceInfoInit(&t090e8cc8_9d7f4e0, n090e8cc8_99b93b8);
    if (int c = g)
        traceInfoInitB(&t090e8cc8_9d7f4dc, n090e8cc8_99b93fc);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090e8cc8_9d7f4dc);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f4e0);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f4ec);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f4f8);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f504);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f510);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f51c);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f528);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f534);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f540);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f54c);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f558);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f564);
    if (int c = g)
        traceInfoFini(&t090e8cc8_9d7f570);
}

extern const CHBTraceInfo t090ea138_9d7f610 __asm__("d_09d7f610");
extern const char n090ea138_99b9a50[] __asm__("s_099b9a50");
extern const CHBTraceInfo t090ea138_9d7f604 __asm__("d_09d7f604");
extern const char n090ea138_99b9a78[] __asm__("s_099b9a78");
extern const CHBTraceInfo t090ea138_9d7f5f8 __asm__("d_09d7f5f8");
extern const char n090ea138_99b9aa0[] __asm__("s_099b9aa0");
extern const CHBTraceInfo t090ea138_9d7f5ec __asm__("d_09d7f5ec");
extern const char n090ea138_99b9ac8[] __asm__("s_099b9ac8");
extern const CHBTraceInfo t090ea138_9d7f5e0 __asm__("d_09d7f5e0");
extern const char n090ea138_99b9af4[] __asm__("s_099b9af4");
extern const CHBTraceInfo t090ea138_9d7f5d4 __asm__("d_09d7f5d4");
extern const char n090ea138_99b9b20[] __asm__("s_099b9b20");
extern const CHBTraceInfo t090ea138_9d7f5c8 __asm__("d_09d7f5c8");
extern const char n090ea138_99b9b50[] __asm__("s_099b9b50");
extern const CHBTraceInfo t090ea138_9d7f5bc __asm__("d_09d7f5bc");
extern const char n090ea138_99b9b90[] __asm__("s_099b9b90");
extern const CHBTraceInfo t090ea138_9d7f5b0 __asm__("d_09d7f5b0");
extern const char n090ea138_99b9bcc[] __asm__("s_099b9bcc");
extern const CHBTraceInfo t090ea138_9d7f5a4 __asm__("d_09d7f5a4");
extern const char n090ea138_99b9c04[] __asm__("s_099b9c04");
extern const CHBTraceInfo t090ea138_9d7f598 __asm__("d_09d7f598");
extern const char n090ea138_99b9c34[] __asm__("s_099b9c34");
extern const CHBTraceInfo t090ea138_9d7f58c __asm__("d_09d7f58c");
extern const char n090ea138_99b9c64[] __asm__("s_099b9c64");
extern const CHBTraceInfo t090ea138_9d7f580 __asm__("d_09d7f580");
extern const char n090ea138_99b9c98[] __asm__("s_099b9c98");
extern const CHBTraceInfo t090ea138_9d7f57c __asm__("d_09d7f57c");
extern const char n090ea138_99b9cd4[] __asm__("s_099b9cd4");
void f090ea138(int initialize, int priority) __asm__("FUN_090ea138");

void f090ea138(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f610, n090ea138_99b9a50);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f604, n090ea138_99b9a78);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f5f8, n090ea138_99b9aa0);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f5ec, n090ea138_99b9ac8);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f5e0, n090ea138_99b9af4);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f5d4, n090ea138_99b9b20);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f5c8, n090ea138_99b9b50);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f5bc, n090ea138_99b9b90);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f5b0, n090ea138_99b9bcc);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f5a4, n090ea138_99b9c04);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f598, n090ea138_99b9c34);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f58c, n090ea138_99b9c64);
    if (int c = g)
        traceInfoInit(&t090ea138_9d7f580, n090ea138_99b9c98);
    if (int c = g)
        traceInfoInitB(&t090ea138_9d7f57c, n090ea138_99b9cd4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090ea138_9d7f57c);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f580);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f58c);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f598);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f5a4);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f5b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f5bc);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f5c8);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f5d4);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f5e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f5ec);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f5f8);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f604);
    if (int c = g)
        traceInfoFini(&t090ea138_9d7f610);
}

extern const CHBTraceInfo t090ed860_9d7f6b0 __asm__("d_09d7f6b0");
extern const char n090ed860_99bb098[] __asm__("s_099bb098");
extern const CHBTraceInfo t090ed860_9d7f6a4 __asm__("d_09d7f6a4");
extern const char n090ed860_99bb0c4[] __asm__("s_099bb0c4");
extern const CHBTraceInfo t090ed860_9d7f698 __asm__("d_09d7f698");
extern const char n090ed860_99bb0f0[] __asm__("s_099bb0f0");
extern const CHBTraceInfo t090ed860_9d7f68c __asm__("d_09d7f68c");
extern const char n090ed860_99bb118[] __asm__("s_099bb118");
extern const CHBTraceInfo t090ed860_9d7f680 __asm__("d_09d7f680");
extern const char n090ed860_99bb144[] __asm__("s_099bb144");
extern const CHBTraceInfo t090ed860_9d7f674 __asm__("d_09d7f674");
extern const char n090ed860_99bb174[] __asm__("s_099bb174");
extern const CHBTraceInfo t090ed860_9d7f668 __asm__("d_09d7f668");
extern const char n090ed860_99bb1a4[] __asm__("s_099bb1a4");
extern const CHBTraceInfo t090ed860_9d7f65c __asm__("d_09d7f65c");
extern const char n090ed860_99bb1e4[] __asm__("s_099bb1e4");
extern const CHBTraceInfo t090ed860_9d7f650 __asm__("d_09d7f650");
extern const char n090ed860_99bb220[] __asm__("s_099bb220");
extern const CHBTraceInfo t090ed860_9d7f644 __asm__("d_09d7f644");
extern const char n090ed860_99bb258[] __asm__("s_099bb258");
extern const CHBTraceInfo t090ed860_9d7f638 __asm__("d_09d7f638");
extern const char n090ed860_99bb288[] __asm__("s_099bb288");
extern const CHBTraceInfo t090ed860_9d7f62c __asm__("d_09d7f62c");
extern const char n090ed860_99bb2bc[] __asm__("s_099bb2bc");
extern const CHBTraceInfo t090ed860_9d7f620 __asm__("d_09d7f620");
extern const char n090ed860_99bb2f4[] __asm__("s_099bb2f4");
extern const CHBTraceInfo t090ed860_9d7f61c __asm__("d_09d7f61c");
extern const char n090ed860_99bb330[] __asm__("s_099bb330");
void f090ed860(int initialize, int priority) __asm__("FUN_090ed860");

void f090ed860(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f6b0, n090ed860_99bb098);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f6a4, n090ed860_99bb0c4);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f698, n090ed860_99bb0f0);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f68c, n090ed860_99bb118);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f680, n090ed860_99bb144);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f674, n090ed860_99bb174);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f668, n090ed860_99bb1a4);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f65c, n090ed860_99bb1e4);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f650, n090ed860_99bb220);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f644, n090ed860_99bb258);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f638, n090ed860_99bb288);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f62c, n090ed860_99bb2bc);
    if (int c = g)
        traceInfoInit(&t090ed860_9d7f620, n090ed860_99bb2f4);
    if (int c = g)
        traceInfoInitB(&t090ed860_9d7f61c, n090ed860_99bb330);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090ed860_9d7f61c);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f620);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f62c);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f638);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f644);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f650);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f65c);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f668);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f674);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f680);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f68c);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f698);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f6a4);
    if (int c = g)
        traceInfoFini(&t090ed860_9d7f6b0);
}

extern const CHBTraceInfo t090eed00_9d7f750 __asm__("d_09d7f750");
extern const char n090eed00_99bba64[] __asm__("s_099bba64");
extern const CHBTraceInfo t090eed00_9d7f744 __asm__("d_09d7f744");
extern const char n090eed00_99bba94[] __asm__("s_099bba94");
extern const CHBTraceInfo t090eed00_9d7f738 __asm__("d_09d7f738");
extern const char n090eed00_99bbac4[] __asm__("s_099bbac4");
extern const CHBTraceInfo t090eed00_9d7f72c __asm__("d_09d7f72c");
extern const char n090eed00_99bbaf0[] __asm__("s_099bbaf0");
extern const CHBTraceInfo t090eed00_9d7f720 __asm__("d_09d7f720");
extern const char n090eed00_99bbb20[] __asm__("s_099bbb20");
extern const CHBTraceInfo t090eed00_9d7f714 __asm__("d_09d7f714");
extern const char n090eed00_99bbb54[] __asm__("s_099bbb54");
extern const CHBTraceInfo t090eed00_9d7f708 __asm__("d_09d7f708");
extern const char n090eed00_99bbb88[] __asm__("s_099bbb88");
extern const CHBTraceInfo t090eed00_9d7f6fc __asm__("d_09d7f6fc");
extern const char n090eed00_99bbbcc[] __asm__("s_099bbbcc");
extern const CHBTraceInfo t090eed00_9d7f6f0 __asm__("d_09d7f6f0");
extern const char n090eed00_99bbc0c[] __asm__("s_099bbc0c");
extern const CHBTraceInfo t090eed00_9d7f6e4 __asm__("d_09d7f6e4");
extern const char n090eed00_99bbc48[] __asm__("s_099bbc48");
extern const CHBTraceInfo t090eed00_9d7f6d8 __asm__("d_09d7f6d8");
extern const char n090eed00_99bbc7c[] __asm__("s_099bbc7c");
extern const CHBTraceInfo t090eed00_9d7f6cc __asm__("d_09d7f6cc");
extern const char n090eed00_99bbcb4[] __asm__("s_099bbcb4");
extern const CHBTraceInfo t090eed00_9d7f6c0 __asm__("d_09d7f6c0");
extern const char n090eed00_99bbcf0[] __asm__("s_099bbcf0");
extern const CHBTraceInfo t090eed00_9d7f6bc __asm__("d_09d7f6bc");
extern const char n090eed00_99bbd30[] __asm__("s_099bbd30");
void f090eed00(int initialize, int priority) __asm__("FUN_090eed00");

void f090eed00(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f750, n090eed00_99bba64);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f744, n090eed00_99bba94);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f738, n090eed00_99bbac4);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f72c, n090eed00_99bbaf0);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f720, n090eed00_99bbb20);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f714, n090eed00_99bbb54);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f708, n090eed00_99bbb88);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f6fc, n090eed00_99bbbcc);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f6f0, n090eed00_99bbc0c);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f6e4, n090eed00_99bbc48);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f6d8, n090eed00_99bbc7c);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f6cc, n090eed00_99bbcb4);
    if (int c = g)
        traceInfoInit(&t090eed00_9d7f6c0, n090eed00_99bbcf0);
    if (int c = g)
        traceInfoInitB(&t090eed00_9d7f6bc, n090eed00_99bbd30);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090eed00_9d7f6bc);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f6c0);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f6cc);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f6d8);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f6e4);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f6f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f6fc);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f708);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f714);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f720);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f72c);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f738);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f744);
    if (int c = g)
        traceInfoFini(&t090eed00_9d7f750);
}

extern const CHBTraceInfo t090f1e64_9d7f7f0 __asm__("d_09d7f7f0");
extern const char n090f1e64_99bd37c[] __asm__("s_099bd37c");
extern const CHBTraceInfo t090f1e64_9d7f7e4 __asm__("d_09d7f7e4");
extern const char n090f1e64_99bd3ac[] __asm__("s_099bd3ac");
extern const CHBTraceInfo t090f1e64_9d7f7d8 __asm__("d_09d7f7d8");
extern const char n090f1e64_99bd3dc[] __asm__("s_099bd3dc");
extern const CHBTraceInfo t090f1e64_9d7f7cc __asm__("d_09d7f7cc");
extern const char n090f1e64_99bd408[] __asm__("s_099bd408");
extern const CHBTraceInfo t090f1e64_9d7f7c0 __asm__("d_09d7f7c0");
extern const char n090f1e64_99bd438[] __asm__("s_099bd438");
extern const CHBTraceInfo t090f1e64_9d7f7b4 __asm__("d_09d7f7b4");
extern const char n090f1e64_99bd46c[] __asm__("s_099bd46c");
extern const CHBTraceInfo t090f1e64_9d7f7a8 __asm__("d_09d7f7a8");
extern const char n090f1e64_99bd4a0[] __asm__("s_099bd4a0");
extern const CHBTraceInfo t090f1e64_9d7f79c __asm__("d_09d7f79c");
extern const char n090f1e64_99bd4e4[] __asm__("s_099bd4e4");
extern const CHBTraceInfo t090f1e64_9d7f790 __asm__("d_09d7f790");
extern const char n090f1e64_99bd524[] __asm__("s_099bd524");
extern const CHBTraceInfo t090f1e64_9d7f784 __asm__("d_09d7f784");
extern const char n090f1e64_99bd560[] __asm__("s_099bd560");
extern const CHBTraceInfo t090f1e64_9d7f778 __asm__("d_09d7f778");
extern const char n090f1e64_99bd594[] __asm__("s_099bd594");
extern const CHBTraceInfo t090f1e64_9d7f76c __asm__("d_09d7f76c");
extern const char n090f1e64_99bd5cc[] __asm__("s_099bd5cc");
extern const CHBTraceInfo t090f1e64_9d7f760 __asm__("d_09d7f760");
extern const char n090f1e64_99bd608[] __asm__("s_099bd608");
extern const CHBTraceInfo t090f1e64_9d7f75c __asm__("d_09d7f75c");
extern const char n090f1e64_99bd648[] __asm__("s_099bd648");
void f090f1e64(int initialize, int priority) __asm__("FUN_090f1e64");

void f090f1e64(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f7f0, n090f1e64_99bd37c);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f7e4, n090f1e64_99bd3ac);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f7d8, n090f1e64_99bd3dc);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f7cc, n090f1e64_99bd408);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f7c0, n090f1e64_99bd438);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f7b4, n090f1e64_99bd46c);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f7a8, n090f1e64_99bd4a0);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f79c, n090f1e64_99bd4e4);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f790, n090f1e64_99bd524);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f784, n090f1e64_99bd560);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f778, n090f1e64_99bd594);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f76c, n090f1e64_99bd5cc);
    if (int c = g)
        traceInfoInit(&t090f1e64_9d7f760, n090f1e64_99bd608);
    if (int c = g)
        traceInfoInitB(&t090f1e64_9d7f75c, n090f1e64_99bd648);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090f1e64_9d7f75c);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f760);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f76c);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f778);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f784);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f790);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f79c);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f7a8);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f7b4);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f7c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f7cc);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f7d8);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f7e4);
    if (int c = g)
        traceInfoFini(&t090f1e64_9d7f7f0);
}

extern const CHBTraceInfo t090f44ac_9d7f890 __asm__("d_09d7f890");
extern const char n090f44ac_99be298[] __asm__("s_099be298");
extern const CHBTraceInfo t090f44ac_9d7f884 __asm__("d_09d7f884");
extern const char n090f44ac_99be2c4[] __asm__("s_099be2c4");
extern const CHBTraceInfo t090f44ac_9d7f878 __asm__("d_09d7f878");
extern const char n090f44ac_99be2f0[] __asm__("s_099be2f0");
extern const CHBTraceInfo t090f44ac_9d7f86c __asm__("d_09d7f86c");
extern const char n090f44ac_99be318[] __asm__("s_099be318");
extern const CHBTraceInfo t090f44ac_9d7f860 __asm__("d_09d7f860");
extern const char n090f44ac_99be344[] __asm__("s_099be344");
extern const CHBTraceInfo t090f44ac_9d7f854 __asm__("d_09d7f854");
extern const char n090f44ac_99be374[] __asm__("s_099be374");
extern const CHBTraceInfo t090f44ac_9d7f848 __asm__("d_09d7f848");
extern const char n090f44ac_99be3a4[] __asm__("s_099be3a4");
extern const CHBTraceInfo t090f44ac_9d7f83c __asm__("d_09d7f83c");
extern const char n090f44ac_99be3e4[] __asm__("s_099be3e4");
extern const CHBTraceInfo t090f44ac_9d7f830 __asm__("d_09d7f830");
extern const char n090f44ac_99be420[] __asm__("s_099be420");
extern const CHBTraceInfo t090f44ac_9d7f824 __asm__("d_09d7f824");
extern const char n090f44ac_99be458[] __asm__("s_099be458");
extern const CHBTraceInfo t090f44ac_9d7f818 __asm__("d_09d7f818");
extern const char n090f44ac_99be488[] __asm__("s_099be488");
extern const CHBTraceInfo t090f44ac_9d7f80c __asm__("d_09d7f80c");
extern const char n090f44ac_99be4bc[] __asm__("s_099be4bc");
extern const CHBTraceInfo t090f44ac_9d7f800 __asm__("d_09d7f800");
extern const char n090f44ac_99be4f4[] __asm__("s_099be4f4");
extern const CHBTraceInfo t090f44ac_9d7f7fc __asm__("d_09d7f7fc");
extern const char n090f44ac_99be530[] __asm__("s_099be530");
void f090f44ac(int initialize, int priority) __asm__("FUN_090f44ac");

void f090f44ac(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f890, n090f44ac_99be298);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f884, n090f44ac_99be2c4);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f878, n090f44ac_99be2f0);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f86c, n090f44ac_99be318);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f860, n090f44ac_99be344);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f854, n090f44ac_99be374);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f848, n090f44ac_99be3a4);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f83c, n090f44ac_99be3e4);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f830, n090f44ac_99be420);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f824, n090f44ac_99be458);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f818, n090f44ac_99be488);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f80c, n090f44ac_99be4bc);
    if (int c = g)
        traceInfoInit(&t090f44ac_9d7f800, n090f44ac_99be4f4);
    if (int c = g)
        traceInfoInitB(&t090f44ac_9d7f7fc, n090f44ac_99be530);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090f44ac_9d7f7fc);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f800);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f80c);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f818);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f824);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f830);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f83c);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f848);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f854);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f860);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f86c);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f878);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f884);
    if (int c = g)
        traceInfoFini(&t090f44ac_9d7f890);
}

extern const CHBTraceInfo t090f7724_9d7f930 __asm__("d_09d7f930");
extern const char n090f7724_99bf6ec[] __asm__("s_099bf6ec");
extern const CHBTraceInfo t090f7724_9d7f924 __asm__("d_09d7f924");
extern const char n090f7724_99bf710[] __asm__("s_099bf710");
extern const CHBTraceInfo t090f7724_9d7f918 __asm__("d_09d7f918");
extern const char n090f7724_99bf734[] __asm__("s_099bf734");
extern const CHBTraceInfo t090f7724_9d7f90c __asm__("d_09d7f90c");
extern const char n090f7724_99bf754[] __asm__("s_099bf754");
extern const CHBTraceInfo t090f7724_9d7f900 __asm__("d_09d7f900");
extern const char n090f7724_99bf778[] __asm__("s_099bf778");
extern const CHBTraceInfo t090f7724_9d7f8f4 __asm__("d_09d7f8f4");
extern const char n090f7724_99bf7a0[] __asm__("s_099bf7a0");
extern const CHBTraceInfo t090f7724_9d7f8e8 __asm__("d_09d7f8e8");
extern const char n090f7724_99bf7c8[] __asm__("s_099bf7c8");
extern const CHBTraceInfo t090f7724_9d7f8dc __asm__("d_09d7f8dc");
extern const char n090f7724_99bf800[] __asm__("s_099bf800");
extern const CHBTraceInfo t090f7724_9d7f8d0 __asm__("d_09d7f8d0");
extern const char n090f7724_99bf834[] __asm__("s_099bf834");
extern const CHBTraceInfo t090f7724_9d7f8c4 __asm__("d_09d7f8c4");
extern const char n090f7724_99bf864[] __asm__("s_099bf864");
extern const CHBTraceInfo t090f7724_9d7f8b8 __asm__("d_09d7f8b8");
extern const char n090f7724_99bf88c[] __asm__("s_099bf88c");
extern const CHBTraceInfo t090f7724_9d7f8ac __asm__("d_09d7f8ac");
extern const char n090f7724_99bf8b8[] __asm__("s_099bf8b8");
extern const CHBTraceInfo t090f7724_9d7f8a0 __asm__("d_09d7f8a0");
extern const char n090f7724_99bf8e8[] __asm__("s_099bf8e8");
extern const CHBTraceInfo t090f7724_9d7f89c __asm__("d_09d7f89c");
extern const char n090f7724_99bf91c[] __asm__("s_099bf91c");
void f090f7724(int initialize, int priority) __asm__("FUN_090f7724");

void f090f7724(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f930, n090f7724_99bf6ec);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f924, n090f7724_99bf710);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f918, n090f7724_99bf734);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f90c, n090f7724_99bf754);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f900, n090f7724_99bf778);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f8f4, n090f7724_99bf7a0);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f8e8, n090f7724_99bf7c8);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f8dc, n090f7724_99bf800);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f8d0, n090f7724_99bf834);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f8c4, n090f7724_99bf864);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f8b8, n090f7724_99bf88c);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f8ac, n090f7724_99bf8b8);
    if (int c = g)
        traceInfoInit(&t090f7724_9d7f8a0, n090f7724_99bf8e8);
    if (int c = g)
        traceInfoInitB(&t090f7724_9d7f89c, n090f7724_99bf91c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090f7724_9d7f89c);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f8a0);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f8ac);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f8b8);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f8c4);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f8d0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f8dc);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f8e8);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f8f4);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f900);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f90c);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f918);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f924);
    if (int c = g)
        traceInfoFini(&t090f7724_9d7f930);
}

extern const CHBTraceInfo t090fd5f8_9d7f9d0 __asm__("d_09d7f9d0");
extern const char n090fd5f8_99c1c0c[] __asm__("s_099c1c0c");
extern const CHBTraceInfo t090fd5f8_9d7f9c4 __asm__("d_09d7f9c4");
extern const char n090fd5f8_99c1c30[] __asm__("s_099c1c30");
extern const CHBTraceInfo t090fd5f8_9d7f9b8 __asm__("d_09d7f9b8");
extern const char n090fd5f8_99c1c54[] __asm__("s_099c1c54");
extern const CHBTraceInfo t090fd5f8_9d7f9ac __asm__("d_09d7f9ac");
extern const char n090fd5f8_99c1c78[] __asm__("s_099c1c78");
extern const CHBTraceInfo t090fd5f8_9d7f9a0 __asm__("d_09d7f9a0");
extern const char n090fd5f8_99c1ca0[] __asm__("s_099c1ca0");
extern const CHBTraceInfo t090fd5f8_9d7f994 __asm__("d_09d7f994");
extern const char n090fd5f8_99c1cc8[] __asm__("s_099c1cc8");
extern const CHBTraceInfo t090fd5f8_9d7f988 __asm__("d_09d7f988");
extern const char n090fd5f8_99c1cf4[] __asm__("s_099c1cf4");
extern const CHBTraceInfo t090fd5f8_9d7f97c __asm__("d_09d7f97c");
extern const char n090fd5f8_99c1d30[] __asm__("s_099c1d30");
extern const CHBTraceInfo t090fd5f8_9d7f970 __asm__("d_09d7f970");
extern const char n090fd5f8_99c1d68[] __asm__("s_099c1d68");
extern const CHBTraceInfo t090fd5f8_9d7f964 __asm__("d_09d7f964");
extern const char n090fd5f8_99c1d9c[] __asm__("s_099c1d9c");
extern const CHBTraceInfo t090fd5f8_9d7f958 __asm__("d_09d7f958");
extern const char n090fd5f8_99c1dc8[] __asm__("s_099c1dc8");
extern const CHBTraceInfo t090fd5f8_9d7f94c __asm__("d_09d7f94c");
extern const char n090fd5f8_99c1df4[] __asm__("s_099c1df4");
extern const CHBTraceInfo t090fd5f8_9d7f940 __asm__("d_09d7f940");
extern const char n090fd5f8_99c1e24[] __asm__("s_099c1e24");
extern const CHBTraceInfo t090fd5f8_9d7f93c __asm__("d_09d7f93c");
extern const char n090fd5f8_99c1e5c[] __asm__("s_099c1e5c");
void f090fd5f8(int initialize, int priority) __asm__("FUN_090fd5f8");

void f090fd5f8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f9d0, n090fd5f8_99c1c0c);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f9c4, n090fd5f8_99c1c30);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f9b8, n090fd5f8_99c1c54);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f9ac, n090fd5f8_99c1c78);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f9a0, n090fd5f8_99c1ca0);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f994, n090fd5f8_99c1cc8);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f988, n090fd5f8_99c1cf4);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f97c, n090fd5f8_99c1d30);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f970, n090fd5f8_99c1d68);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f964, n090fd5f8_99c1d9c);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f958, n090fd5f8_99c1dc8);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f94c, n090fd5f8_99c1df4);
    if (int c = g)
        traceInfoInit(&t090fd5f8_9d7f940, n090fd5f8_99c1e24);
    if (int c = g)
        traceInfoInitB(&t090fd5f8_9d7f93c, n090fd5f8_99c1e5c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090fd5f8_9d7f93c);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f940);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f94c);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f958);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f964);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f970);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f97c);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f988);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f994);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f9a0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f9ac);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f9b8);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f9c4);
    if (int c = g)
        traceInfoFini(&t090fd5f8_9d7f9d0);
}

extern const CHBTraceInfo t090fee84_9d7fa70 __asm__("d_09d7fa70");
extern const char n090fee84_99c2608[] __asm__("s_099c2608");
extern const CHBTraceInfo t090fee84_9d7fa64 __asm__("d_09d7fa64");
extern const char n090fee84_99c262c[] __asm__("s_099c262c");
extern const CHBTraceInfo t090fee84_9d7fa58 __asm__("d_09d7fa58");
extern const char n090fee84_99c2650[] __asm__("s_099c2650");
extern const CHBTraceInfo t090fee84_9d7fa4c __asm__("d_09d7fa4c");
extern const char n090fee84_99c2670[] __asm__("s_099c2670");
extern const CHBTraceInfo t090fee84_9d7fa40 __asm__("d_09d7fa40");
extern const char n090fee84_99c2694[] __asm__("s_099c2694");
extern const CHBTraceInfo t090fee84_9d7fa34 __asm__("d_09d7fa34");
extern const char n090fee84_99c26bc[] __asm__("s_099c26bc");
extern const CHBTraceInfo t090fee84_9d7fa28 __asm__("d_09d7fa28");
extern const char n090fee84_99c26e4[] __asm__("s_099c26e4");
extern const CHBTraceInfo t090fee84_9d7fa1c __asm__("d_09d7fa1c");
extern const char n090fee84_99c271c[] __asm__("s_099c271c");
extern const CHBTraceInfo t090fee84_9d7fa10 __asm__("d_09d7fa10");
extern const char n090fee84_99c2750[] __asm__("s_099c2750");
extern const CHBTraceInfo t090fee84_9d7fa04 __asm__("d_09d7fa04");
extern const char n090fee84_99c2780[] __asm__("s_099c2780");
extern const CHBTraceInfo t090fee84_9d7f9f8 __asm__("d_09d7f9f8");
extern const char n090fee84_99c27a8[] __asm__("s_099c27a8");
extern const CHBTraceInfo t090fee84_9d7f9ec __asm__("d_09d7f9ec");
extern const char n090fee84_99c27d4[] __asm__("s_099c27d4");
extern const CHBTraceInfo t090fee84_9d7f9e0 __asm__("d_09d7f9e0");
extern const char n090fee84_99c2804[] __asm__("s_099c2804");
extern const CHBTraceInfo t090fee84_9d7f9dc __asm__("d_09d7f9dc");
extern const char n090fee84_99c2838[] __asm__("s_099c2838");
void f090fee84(int initialize, int priority) __asm__("FUN_090fee84");

void f090fee84(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090fee84_9d7fa70, n090fee84_99c2608);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7fa64, n090fee84_99c262c);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7fa58, n090fee84_99c2650);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7fa4c, n090fee84_99c2670);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7fa40, n090fee84_99c2694);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7fa34, n090fee84_99c26bc);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7fa28, n090fee84_99c26e4);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7fa1c, n090fee84_99c271c);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7fa10, n090fee84_99c2750);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7fa04, n090fee84_99c2780);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090fee84_9d7f9f8, n090fee84_99c27a8);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7f9ec, n090fee84_99c27d4);
    if (int c = g)
        traceInfoInit(&t090fee84_9d7f9e0, n090fee84_99c2804);
    if (int c = g)
        traceInfoInitB(&t090fee84_9d7f9dc, n090fee84_99c2838);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t090fee84_9d7f9dc);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7f9e0);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7f9ec);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7f9f8);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7fa04);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7fa10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090fee84_9d7fa1c);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7fa28);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7fa34);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7fa40);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090fee84_9d7fa4c);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7fa58);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7fa64);
    if (int c = g)
        traceInfoFini(&t090fee84_9d7fa70);
}

extern const CHBTraceInfo t09100df8_9d7fb10 __asm__("d_09d7fb10");
extern const char n09100df8_99c34d0[] __asm__("s_099c34d0");
extern const CHBTraceInfo t09100df8_9d7fb04 __asm__("d_09d7fb04");
extern const char n09100df8_99c34f8[] __asm__("s_099c34f8");
extern const CHBTraceInfo t09100df8_9d7faf8 __asm__("d_09d7faf8");
extern const char n09100df8_99c3520[] __asm__("s_099c3520");
extern const CHBTraceInfo t09100df8_9d7faec __asm__("d_09d7faec");
extern const char n09100df8_99c3544[] __asm__("s_099c3544");
extern const CHBTraceInfo t09100df8_9d7fae0 __asm__("d_09d7fae0");
extern const char n09100df8_99c356c[] __asm__("s_099c356c");
extern const CHBTraceInfo t09100df8_9d7fad4 __asm__("d_09d7fad4");
extern const char n09100df8_99c3598[] __asm__("s_099c3598");
extern const CHBTraceInfo t09100df8_9d7fac8 __asm__("d_09d7fac8");
extern const char n09100df8_99c35c4[] __asm__("s_099c35c4");
extern const CHBTraceInfo t09100df8_9d7fabc __asm__("d_09d7fabc");
extern const char n09100df8_99c3600[] __asm__("s_099c3600");
extern const CHBTraceInfo t09100df8_9d7fab0 __asm__("d_09d7fab0");
extern const char n09100df8_99c3638[] __asm__("s_099c3638");
extern const CHBTraceInfo t09100df8_9d7faa4 __asm__("d_09d7faa4");
extern const char n09100df8_99c366c[] __asm__("s_099c366c");
extern const CHBTraceInfo t09100df8_9d7fa98 __asm__("d_09d7fa98");
extern const char n09100df8_99c3698[] __asm__("s_099c3698");
extern const CHBTraceInfo t09100df8_9d7fa8c __asm__("d_09d7fa8c");
extern const char n09100df8_99c36c8[] __asm__("s_099c36c8");
extern const CHBTraceInfo t09100df8_9d7fa80 __asm__("d_09d7fa80");
extern const char n09100df8_99c36fc[] __asm__("s_099c36fc");
extern const CHBTraceInfo t09100df8_9d7fa7c __asm__("d_09d7fa7c");
extern const char n09100df8_99c3734[] __asm__("s_099c3734");
void f09100df8(int initialize, int priority) __asm__("FUN_09100df8");

void f09100df8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09100df8_9d7fb10, n09100df8_99c34d0);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7fb04, n09100df8_99c34f8);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7faf8, n09100df8_99c3520);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7faec, n09100df8_99c3544);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7fae0, n09100df8_99c356c);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7fad4, n09100df8_99c3598);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7fac8, n09100df8_99c35c4);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7fabc, n09100df8_99c3600);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7fab0, n09100df8_99c3638);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7faa4, n09100df8_99c366c);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09100df8_9d7fa98, n09100df8_99c3698);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7fa8c, n09100df8_99c36c8);
    if (int c = g)
        traceInfoInit(&t09100df8_9d7fa80, n09100df8_99c36fc);
    if (int c = g)
        traceInfoInitB(&t09100df8_9d7fa7c, n09100df8_99c3734);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t09100df8_9d7fa7c);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7fa80);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7fa8c);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7fa98);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7faa4);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7fab0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09100df8_9d7fabc);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7fac8);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7fad4);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7fae0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09100df8_9d7faec);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7faf8);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7fb04);
    if (int c = g)
        traceInfoFini(&t09100df8_9d7fb10);
}

extern const CHBTraceInfo t09103738_9d7fbb0 __asm__("d_09d7fbb0");
extern const char n09103738_99c49ec[] __asm__("s_099c49ec");
extern const CHBTraceInfo t09103738_9d7fba4 __asm__("d_09d7fba4");
extern const char n09103738_99c4a1c[] __asm__("s_099c4a1c");
extern const CHBTraceInfo t09103738_9d7fb98 __asm__("d_09d7fb98");
extern const char n09103738_99c4a4c[] __asm__("s_099c4a4c");
extern const CHBTraceInfo t09103738_9d7fb8c __asm__("d_09d7fb8c");
extern const char n09103738_99c4a78[] __asm__("s_099c4a78");
extern const CHBTraceInfo t09103738_9d7fb80 __asm__("d_09d7fb80");
extern const char n09103738_99c4aa8[] __asm__("s_099c4aa8");
extern const CHBTraceInfo t09103738_9d7fb74 __asm__("d_09d7fb74");
extern const char n09103738_99c4adc[] __asm__("s_099c4adc");
extern const CHBTraceInfo t09103738_9d7fb68 __asm__("d_09d7fb68");
extern const char n09103738_99c4b10[] __asm__("s_099c4b10");
extern const CHBTraceInfo t09103738_9d7fb5c __asm__("d_09d7fb5c");
extern const char n09103738_99c4b54[] __asm__("s_099c4b54");
extern const CHBTraceInfo t09103738_9d7fb50 __asm__("d_09d7fb50");
extern const char n09103738_99c4b94[] __asm__("s_099c4b94");
extern const CHBTraceInfo t09103738_9d7fb44 __asm__("d_09d7fb44");
extern const char n09103738_99c4bd0[] __asm__("s_099c4bd0");
extern const CHBTraceInfo t09103738_9d7fb38 __asm__("d_09d7fb38");
extern const char n09103738_99c4c04[] __asm__("s_099c4c04");
extern const CHBTraceInfo t09103738_9d7fb2c __asm__("d_09d7fb2c");
extern const char n09103738_99c4c3c[] __asm__("s_099c4c3c");
extern const CHBTraceInfo t09103738_9d7fb20 __asm__("d_09d7fb20");
extern const char n09103738_99c4c78[] __asm__("s_099c4c78");
extern const CHBTraceInfo t09103738_9d7fb1c __asm__("d_09d7fb1c");
extern const char n09103738_99c4cb8[] __asm__("s_099c4cb8");
void f09103738(int initialize, int priority) __asm__("FUN_09103738");

void f09103738(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09103738_9d7fbb0, n09103738_99c49ec);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fba4, n09103738_99c4a1c);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb98, n09103738_99c4a4c);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb8c, n09103738_99c4a78);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb80, n09103738_99c4aa8);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb74, n09103738_99c4adc);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb68, n09103738_99c4b10);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb5c, n09103738_99c4b54);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb50, n09103738_99c4b94);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb44, n09103738_99c4bd0);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb38, n09103738_99c4c04);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb2c, n09103738_99c4c3c);
    if (int c = g)
        traceInfoInit(&t09103738_9d7fb20, n09103738_99c4c78);
    if (int c = g)
        traceInfoInitB(&t09103738_9d7fb1c, n09103738_99c4cb8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t09103738_9d7fb1c);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb20);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb2c);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb38);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb44);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb50);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb5c);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb68);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb74);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb80);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb8c);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fb98);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fba4);
    if (int c = g)
        traceInfoFini(&t09103738_9d7fbb0);
}

extern const CHBTraceInfo t091054d4_9d7fc50 __asm__("d_09d7fc50");
extern const char n091054d4_99c5730[] __asm__("s_099c5730");
extern const CHBTraceInfo t091054d4_9d7fc44 __asm__("d_09d7fc44");
extern const char n091054d4_99c575c[] __asm__("s_099c575c");
extern const CHBTraceInfo t091054d4_9d7fc38 __asm__("d_09d7fc38");
extern const char n091054d4_99c5788[] __asm__("s_099c5788");
extern const CHBTraceInfo t091054d4_9d7fc2c __asm__("d_09d7fc2c");
extern const char n091054d4_99c57b0[] __asm__("s_099c57b0");
extern const CHBTraceInfo t091054d4_9d7fc20 __asm__("d_09d7fc20");
extern const char n091054d4_99c57dc[] __asm__("s_099c57dc");
extern const CHBTraceInfo t091054d4_9d7fc14 __asm__("d_09d7fc14");
extern const char n091054d4_99c580c[] __asm__("s_099c580c");
extern const CHBTraceInfo t091054d4_9d7fc08 __asm__("d_09d7fc08");
extern const char n091054d4_99c583c[] __asm__("s_099c583c");
extern const CHBTraceInfo t091054d4_9d7fbfc __asm__("d_09d7fbfc");
extern const char n091054d4_99c587c[] __asm__("s_099c587c");
extern const CHBTraceInfo t091054d4_9d7fbf0 __asm__("d_09d7fbf0");
extern const char n091054d4_99c58b8[] __asm__("s_099c58b8");
extern const CHBTraceInfo t091054d4_9d7fbe4 __asm__("d_09d7fbe4");
extern const char n091054d4_99c58f0[] __asm__("s_099c58f0");
extern const CHBTraceInfo t091054d4_9d7fbd8 __asm__("d_09d7fbd8");
extern const char n091054d4_99c5920[] __asm__("s_099c5920");
extern const CHBTraceInfo t091054d4_9d7fbcc __asm__("d_09d7fbcc");
extern const char n091054d4_99c5954[] __asm__("s_099c5954");
extern const CHBTraceInfo t091054d4_9d7fbc0 __asm__("d_09d7fbc0");
extern const char n091054d4_99c598c[] __asm__("s_099c598c");
extern const CHBTraceInfo t091054d4_9d7fbbc __asm__("d_09d7fbbc");
extern const char n091054d4_99c59c8[] __asm__("s_099c59c8");
void f091054d4(int initialize, int priority) __asm__("FUN_091054d4");

void f091054d4(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fc50, n091054d4_99c5730);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fc44, n091054d4_99c575c);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fc38, n091054d4_99c5788);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fc2c, n091054d4_99c57b0);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fc20, n091054d4_99c57dc);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fc14, n091054d4_99c580c);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fc08, n091054d4_99c583c);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fbfc, n091054d4_99c587c);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fbf0, n091054d4_99c58b8);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fbe4, n091054d4_99c58f0);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fbd8, n091054d4_99c5920);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fbcc, n091054d4_99c5954);
    if (int c = g)
        traceInfoInit(&t091054d4_9d7fbc0, n091054d4_99c598c);
    if (int c = g)
        traceInfoInitB(&t091054d4_9d7fbbc, n091054d4_99c59c8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t091054d4_9d7fbbc);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fbc0);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fbcc);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fbd8);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fbe4);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fbf0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fbfc);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fc08);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fc14);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fc20);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fc2c);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fc38);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fc44);
    if (int c = g)
        traceInfoFini(&t091054d4_9d7fc50);
}

extern const CHBTraceInfo t091075d8_9d7fcf0 __asm__("d_09d7fcf0");
extern const char n091075d8_99c6548[] __asm__("s_099c6548");
extern const CHBTraceInfo t091075d8_9d7fce4 __asm__("d_09d7fce4");
extern const char n091075d8_99c6574[] __asm__("s_099c6574");
extern const CHBTraceInfo t091075d8_9d7fcd8 __asm__("d_09d7fcd8");
extern const char n091075d8_99c65a0[] __asm__("s_099c65a0");
extern const CHBTraceInfo t091075d8_9d7fccc __asm__("d_09d7fccc");
extern const char n091075d8_99c65cc[] __asm__("s_099c65cc");
extern const CHBTraceInfo t091075d8_9d7fcc0 __asm__("d_09d7fcc0");
extern const char n091075d8_99c65fc[] __asm__("s_099c65fc");
extern const CHBTraceInfo t091075d8_9d7fcb4 __asm__("d_09d7fcb4");
extern const char n091075d8_99c662c[] __asm__("s_099c662c");
extern const CHBTraceInfo t091075d8_9d7fca8 __asm__("d_09d7fca8");
extern const char n091075d8_99c6660[] __asm__("s_099c6660");
extern const CHBTraceInfo t091075d8_9d7fc9c __asm__("d_09d7fc9c");
extern const char n091075d8_99c66a0[] __asm__("s_099c66a0");
extern const CHBTraceInfo t091075d8_9d7fc90 __asm__("d_09d7fc90");
extern const char n091075d8_99c66dc[] __asm__("s_099c66dc");
extern const CHBTraceInfo t091075d8_9d7fc84 __asm__("d_09d7fc84");
extern const char n091075d8_99c6718[] __asm__("s_099c6718");
extern const CHBTraceInfo t091075d8_9d7fc78 __asm__("d_09d7fc78");
extern const char n091075d8_99c674c[] __asm__("s_099c674c");
extern const CHBTraceInfo t091075d8_9d7fc6c __asm__("d_09d7fc6c");
extern const char n091075d8_99c6780[] __asm__("s_099c6780");
extern const CHBTraceInfo t091075d8_9d7fc60 __asm__("d_09d7fc60");
extern const char n091075d8_99c67b8[] __asm__("s_099c67b8");
extern const CHBTraceInfo t091075d8_9d7fc5c __asm__("d_09d7fc5c");
extern const char n091075d8_99c67f8[] __asm__("s_099c67f8");
void f091075d8(int initialize, int priority) __asm__("FUN_091075d8");

void f091075d8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fcf0, n091075d8_99c6548);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fce4, n091075d8_99c6574);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fcd8, n091075d8_99c65a0);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fccc, n091075d8_99c65cc);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fcc0, n091075d8_99c65fc);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fcb4, n091075d8_99c662c);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fca8, n091075d8_99c6660);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fc9c, n091075d8_99c66a0);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fc90, n091075d8_99c66dc);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fc84, n091075d8_99c6718);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fc78, n091075d8_99c674c);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fc6c, n091075d8_99c6780);
    if (int c = g)
        traceInfoInit(&t091075d8_9d7fc60, n091075d8_99c67b8);
    if (int c = g)
        traceInfoInitB(&t091075d8_9d7fc5c, n091075d8_99c67f8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t091075d8_9d7fc5c);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fc60);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fc6c);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fc78);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fc84);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fc90);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fc9c);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fca8);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fcb4);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fcc0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fccc);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fcd8);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fce4);
    if (int c = g)
        traceInfoFini(&t091075d8_9d7fcf0);
}

extern const CHBTraceInfo t0910c3e8_9d7fd90 __asm__("d_09d7fd90");
extern const char n0910c3e8_99c8b58[] __asm__("s_099c8b58");
extern const CHBTraceInfo t0910c3e8_9d7fd84 __asm__("d_09d7fd84");
extern const char n0910c3e8_99c8b84[] __asm__("s_099c8b84");
extern const CHBTraceInfo t0910c3e8_9d7fd78 __asm__("d_09d7fd78");
extern const char n0910c3e8_99c8bb0[] __asm__("s_099c8bb0");
extern const CHBTraceInfo t0910c3e8_9d7fd6c __asm__("d_09d7fd6c");
extern const char n0910c3e8_99c8bdc[] __asm__("s_099c8bdc");
extern const CHBTraceInfo t0910c3e8_9d7fd60 __asm__("d_09d7fd60");
extern const char n0910c3e8_99c8c0c[] __asm__("s_099c8c0c");
extern const CHBTraceInfo t0910c3e8_9d7fd54 __asm__("d_09d7fd54");
extern const char n0910c3e8_99c8c3c[] __asm__("s_099c8c3c");
extern const CHBTraceInfo t0910c3e8_9d7fd48 __asm__("d_09d7fd48");
extern const char n0910c3e8_99c8c70[] __asm__("s_099c8c70");
extern const CHBTraceInfo t0910c3e8_9d7fd3c __asm__("d_09d7fd3c");
extern const char n0910c3e8_99c8cb4[] __asm__("s_099c8cb4");
extern const CHBTraceInfo t0910c3e8_9d7fd30 __asm__("d_09d7fd30");
extern const char n0910c3e8_99c8cf4[] __asm__("s_099c8cf4");
extern const CHBTraceInfo t0910c3e8_9d7fd24 __asm__("d_09d7fd24");
extern const char n0910c3e8_99c8d30[] __asm__("s_099c8d30");
extern const CHBTraceInfo t0910c3e8_9d7fd18 __asm__("d_09d7fd18");
extern const char n0910c3e8_99c8d64[] __asm__("s_099c8d64");
extern const CHBTraceInfo t0910c3e8_9d7fd0c __asm__("d_09d7fd0c");
extern const char n0910c3e8_99c8d98[] __asm__("s_099c8d98");
extern const CHBTraceInfo t0910c3e8_9d7fd00 __asm__("d_09d7fd00");
extern const char n0910c3e8_99c8dd0[] __asm__("s_099c8dd0");
extern const CHBTraceInfo t0910c3e8_9d7fcfc __asm__("d_09d7fcfc");
extern const char n0910c3e8_99c8e10[] __asm__("s_099c8e10");
void f0910c3e8(int initialize, int priority) __asm__("FUN_0910c3e8");

void f0910c3e8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd90, n0910c3e8_99c8b58);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd84, n0910c3e8_99c8b84);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd78, n0910c3e8_99c8bb0);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd6c, n0910c3e8_99c8bdc);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd60, n0910c3e8_99c8c0c);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd54, n0910c3e8_99c8c3c);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd48, n0910c3e8_99c8c70);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd3c, n0910c3e8_99c8cb4);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd30, n0910c3e8_99c8cf4);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd24, n0910c3e8_99c8d30);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd18, n0910c3e8_99c8d64);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd0c, n0910c3e8_99c8d98);
    if (int c = g)
        traceInfoInit(&t0910c3e8_9d7fd00, n0910c3e8_99c8dd0);
    if (int c = g)
        traceInfoInitB(&t0910c3e8_9d7fcfc, n0910c3e8_99c8e10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t0910c3e8_9d7fcfc);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd00);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd0c);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd18);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd24);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd30);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd3c);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd48);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd54);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd60);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd6c);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd78);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd84);
    if (int c = g)
        traceInfoFini(&t0910c3e8_9d7fd90);
}

extern const CHBTraceInfo t091120c0_9d7fe30 __asm__("d_09d7fe30");
extern const char n091120c0_99cb138[] __asm__("s_099cb138");
extern const CHBTraceInfo t091120c0_9d7fe24 __asm__("d_09d7fe24");
extern const char n091120c0_99cb160[] __asm__("s_099cb160");
extern const CHBTraceInfo t091120c0_9d7fe18 __asm__("d_09d7fe18");
extern const char n091120c0_99cb188[] __asm__("s_099cb188");
extern const CHBTraceInfo t091120c0_9d7fe0c __asm__("d_09d7fe0c");
extern const char n091120c0_99cb1b0[] __asm__("s_099cb1b0");
extern const CHBTraceInfo t091120c0_9d7fe00 __asm__("d_09d7fe00");
extern const char n091120c0_99cb1dc[] __asm__("s_099cb1dc");
extern const CHBTraceInfo t091120c0_9d7fdf4 __asm__("d_09d7fdf4");
extern const char n091120c0_99cb208[] __asm__("s_099cb208");
extern const CHBTraceInfo t091120c0_9d7fde8 __asm__("d_09d7fde8");
extern const char n091120c0_99cb238[] __asm__("s_099cb238");
extern const CHBTraceInfo t091120c0_9d7fddc __asm__("d_09d7fddc");
extern const char n091120c0_99cb278[] __asm__("s_099cb278");
extern const CHBTraceInfo t091120c0_9d7fdd0 __asm__("d_09d7fdd0");
extern const char n091120c0_99cb2b4[] __asm__("s_099cb2b4");
extern const CHBTraceInfo t091120c0_9d7fdc4 __asm__("d_09d7fdc4");
extern const char n091120c0_99cb2ec[] __asm__("s_099cb2ec");
extern const CHBTraceInfo t091120c0_9d7fdb8 __asm__("d_09d7fdb8");
extern const char n091120c0_99cb31c[] __asm__("s_099cb31c");
extern const CHBTraceInfo t091120c0_9d7fdac __asm__("d_09d7fdac");
extern const char n091120c0_99cb34c[] __asm__("s_099cb34c");
extern const CHBTraceInfo t091120c0_9d7fda0 __asm__("d_09d7fda0");
extern const char n091120c0_99cb380[] __asm__("s_099cb380");
extern const CHBTraceInfo t091120c0_9d7fd9c __asm__("d_09d7fd9c");
extern const char n091120c0_99cb3bc[] __asm__("s_099cb3bc");
void f091120c0(int initialize, int priority) __asm__("FUN_091120c0");

void f091120c0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fe30, n091120c0_99cb138);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fe24, n091120c0_99cb160);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fe18, n091120c0_99cb188);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fe0c, n091120c0_99cb1b0);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fe00, n091120c0_99cb1dc);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fdf4, n091120c0_99cb208);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fde8, n091120c0_99cb238);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fddc, n091120c0_99cb278);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fdd0, n091120c0_99cb2b4);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fdc4, n091120c0_99cb2ec);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fdb8, n091120c0_99cb31c);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fdac, n091120c0_99cb34c);
    if (int c = g)
        traceInfoInit(&t091120c0_9d7fda0, n091120c0_99cb380);
    if (int c = g)
        traceInfoInitB(&t091120c0_9d7fd9c, n091120c0_99cb3bc);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t091120c0_9d7fd9c);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fda0);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fdac);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fdb8);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fdc4);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fdd0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fddc);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fde8);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fdf4);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fe00);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fe0c);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fe18);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fe24);
    if (int c = g)
        traceInfoFini(&t091120c0_9d7fe30);
}

extern const CHBTraceInfo t09114038_9d7fed0 __asm__("d_09d7fed0");
extern const char n09114038_99cbd10[] __asm__("s_099cbd10");
extern const CHBTraceInfo t09114038_9d7fec4 __asm__("d_09d7fec4");
extern const char n09114038_99cbd38[] __asm__("s_099cbd38");
extern const CHBTraceInfo t09114038_9d7feb8 __asm__("d_09d7feb8");
extern const char n09114038_99cbd60[] __asm__("s_099cbd60");
extern const CHBTraceInfo t09114038_9d7feac __asm__("d_09d7feac");
extern const char n09114038_99cbd88[] __asm__("s_099cbd88");
extern const CHBTraceInfo t09114038_9d7fea0 __asm__("d_09d7fea0");
extern const char n09114038_99cbdb4[] __asm__("s_099cbdb4");
extern const CHBTraceInfo t09114038_9d7fe94 __asm__("d_09d7fe94");
extern const char n09114038_99cbde0[] __asm__("s_099cbde0");
extern const CHBTraceInfo t09114038_9d7fe88 __asm__("d_09d7fe88");
extern const char n09114038_99cbe10[] __asm__("s_099cbe10");
extern const CHBTraceInfo t09114038_9d7fe7c __asm__("d_09d7fe7c");
extern const char n09114038_99cbe4c[] __asm__("s_099cbe4c");
extern const CHBTraceInfo t09114038_9d7fe70 __asm__("d_09d7fe70");
extern const char n09114038_99cbe84[] __asm__("s_099cbe84");
extern const CHBTraceInfo t09114038_9d7fe64 __asm__("d_09d7fe64");
extern const char n09114038_99cbebc[] __asm__("s_099cbebc");
extern const CHBTraceInfo t09114038_9d7fe58 __asm__("d_09d7fe58");
extern const char n09114038_99cbeec[] __asm__("s_099cbeec");
extern const CHBTraceInfo t09114038_9d7fe4c __asm__("d_09d7fe4c");
extern const char n09114038_99cbf1c[] __asm__("s_099cbf1c");
extern const CHBTraceInfo t09114038_9d7fe40 __asm__("d_09d7fe40");
extern const char n09114038_99cbf50[] __asm__("s_099cbf50");
extern const CHBTraceInfo t09114038_9d7fe3c __asm__("d_09d7fe3c");
extern const char n09114038_99cbf8c[] __asm__("s_099cbf8c");
void f09114038(int initialize, int priority) __asm__("FUN_09114038");

void f09114038(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09114038_9d7fed0, n09114038_99cbd10);
    if (int c = g)
        traceInfoInit(&t09114038_9d7fec4, n09114038_99cbd38);
    if (int c = g)
        traceInfoInit(&t09114038_9d7feb8, n09114038_99cbd60);
    if (int c = g)
        traceInfoInit(&t09114038_9d7feac, n09114038_99cbd88);
    if (int c = g)
        traceInfoInit(&t09114038_9d7fea0, n09114038_99cbdb4);
    if (int c = g)
        traceInfoInit(&t09114038_9d7fe94, n09114038_99cbde0);
    if (int c = g)
        traceInfoInit(&t09114038_9d7fe88, n09114038_99cbe10);
    if (int c = g)
        traceInfoInit(&t09114038_9d7fe7c, n09114038_99cbe4c);
    if (int c = g)
        traceInfoInit(&t09114038_9d7fe70, n09114038_99cbe84);
    if (int c = g)
        traceInfoInit(&t09114038_9d7fe64, n09114038_99cbebc);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09114038_9d7fe58, n09114038_99cbeec);
    if (int c = g)
        traceInfoInit(&t09114038_9d7fe4c, n09114038_99cbf1c);
    if (int c = g)
        traceInfoInit(&t09114038_9d7fe40, n09114038_99cbf50);
    if (int c = g)
        traceInfoInitB(&t09114038_9d7fe3c, n09114038_99cbf8c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t09114038_9d7fe3c);
    if (int c = g)
        traceInfoFini(&t09114038_9d7fe40);
    if (int c = g)
        traceInfoFini(&t09114038_9d7fe4c);
    if (int c = g)
        traceInfoFini(&t09114038_9d7fe58);
    if (int c = g)
        traceInfoFini(&t09114038_9d7fe64);
    if (int c = g)
        traceInfoFini(&t09114038_9d7fe70);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09114038_9d7fe7c);
    if (int c = g)
        traceInfoFini(&t09114038_9d7fe88);
    if (int c = g)
        traceInfoFini(&t09114038_9d7fe94);
    if (int c = g)
        traceInfoFini(&t09114038_9d7fea0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09114038_9d7feac);
    if (int c = g)
        traceInfoFini(&t09114038_9d7feb8);
    if (int c = g)
        traceInfoFini(&t09114038_9d7fec4);
    if (int c = g)
        traceInfoFini(&t09114038_9d7fed0);
}

extern const CHBTraceInfo t09116d58_9d7ff70 __asm__("d_09d7ff70");
extern const char n09116d58_99ccf2c[] __asm__("s_099ccf2c");
extern const CHBTraceInfo t09116d58_9d7ff64 __asm__("d_09d7ff64");
extern const char n09116d58_99ccf50[] __asm__("s_099ccf50");
extern const CHBTraceInfo t09116d58_9d7ff58 __asm__("d_09d7ff58");
extern const char n09116d58_99ccf74[] __asm__("s_099ccf74");
extern const CHBTraceInfo t09116d58_9d7ff4c __asm__("d_09d7ff4c");
extern const char n09116d58_99ccf94[] __asm__("s_099ccf94");
extern const CHBTraceInfo t09116d58_9d7ff40 __asm__("d_09d7ff40");
extern const char n09116d58_99ccfb8[] __asm__("s_099ccfb8");
extern const CHBTraceInfo t09116d58_9d7ff34 __asm__("d_09d7ff34");
extern const char n09116d58_99ccfe0[] __asm__("s_099ccfe0");
extern const CHBTraceInfo t09116d58_9d7ff28 __asm__("d_09d7ff28");
extern const char n09116d58_99cd008[] __asm__("s_099cd008");
extern const CHBTraceInfo t09116d58_9d7ff1c __asm__("d_09d7ff1c");
extern const char n09116d58_99cd040[] __asm__("s_099cd040");
extern const CHBTraceInfo t09116d58_9d7ff10 __asm__("d_09d7ff10");
extern const char n09116d58_99cd074[] __asm__("s_099cd074");
extern const CHBTraceInfo t09116d58_9d7ff04 __asm__("d_09d7ff04");
extern const char n09116d58_99cd0a4[] __asm__("s_099cd0a4");
extern const CHBTraceInfo t09116d58_9d7fef8 __asm__("d_09d7fef8");
extern const char n09116d58_99cd0cc[] __asm__("s_099cd0cc");
extern const CHBTraceInfo t09116d58_9d7feec __asm__("d_09d7feec");
extern const char n09116d58_99cd0f8[] __asm__("s_099cd0f8");
extern const CHBTraceInfo t09116d58_9d7fee0 __asm__("d_09d7fee0");
extern const char n09116d58_99cd128[] __asm__("s_099cd128");
extern const CHBTraceInfo t09116d58_9d7fedc __asm__("d_09d7fedc");
extern const char n09116d58_99cd15c[] __asm__("s_099cd15c");
void f09116d58(int initialize, int priority) __asm__("FUN_09116d58");

void f09116d58(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09116d58_9d7ff70, n09116d58_99ccf2c);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7ff64, n09116d58_99ccf50);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7ff58, n09116d58_99ccf74);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7ff4c, n09116d58_99ccf94);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7ff40, n09116d58_99ccfb8);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7ff34, n09116d58_99ccfe0);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7ff28, n09116d58_99cd008);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7ff1c, n09116d58_99cd040);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7ff10, n09116d58_99cd074);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7ff04, n09116d58_99cd0a4);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t09116d58_9d7fef8, n09116d58_99cd0cc);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7feec, n09116d58_99cd0f8);
    if (int c = g)
        traceInfoInit(&t09116d58_9d7fee0, n09116d58_99cd128);
    if (int c = g)
        traceInfoInitB(&t09116d58_9d7fedc, n09116d58_99cd15c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t09116d58_9d7fedc);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7fee0);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7feec);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7fef8);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7ff04);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7ff10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09116d58_9d7ff1c);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7ff28);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7ff34);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7ff40);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t09116d58_9d7ff4c);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7ff58);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7ff64);
    if (int c = g)
        traceInfoFini(&t09116d58_9d7ff70);
}

extern const CHBTraceInfo t091184e4_9d80010 __asm__("d_09d80010");
extern const char n091184e4_99cd928[] __asm__("s_099cd928");
extern const CHBTraceInfo t091184e4_9d80004 __asm__("d_09d80004");
extern const char n091184e4_99cd958[] __asm__("s_099cd958");
extern const CHBTraceInfo t091184e4_9d7fff8 __asm__("d_09d7fff8");
extern const char n091184e4_99cd988[] __asm__("s_099cd988");
extern const CHBTraceInfo t091184e4_9d7ffec __asm__("d_09d7ffec");
extern const char n091184e4_99cd9b8[] __asm__("s_099cd9b8");
extern const CHBTraceInfo t091184e4_9d7ffe0 __asm__("d_09d7ffe0");
extern const char n091184e4_99cd9ec[] __asm__("s_099cd9ec");
extern const CHBTraceInfo t091184e4_9d7ffd4 __asm__("d_09d7ffd4");
extern const char n091184e4_99cda20[] __asm__("s_099cda20");
extern const CHBTraceInfo t091184e4_9d7ffc8 __asm__("d_09d7ffc8");
extern const char n091184e4_99cda58[] __asm__("s_099cda58");
extern const CHBTraceInfo t091184e4_9d7ffbc __asm__("d_09d7ffbc");
extern const char n091184e4_99cdaa0[] __asm__("s_099cdaa0");
extern const CHBTraceInfo t091184e4_9d7ffb0 __asm__("d_09d7ffb0");
extern const char n091184e4_99cdae4[] __asm__("s_099cdae4");
extern const CHBTraceInfo t091184e4_9d7ffa4 __asm__("d_09d7ffa4");
extern const char n091184e4_99cdb24[] __asm__("s_099cdb24");
extern const CHBTraceInfo t091184e4_9d7ff98 __asm__("d_09d7ff98");
extern const char n091184e4_99cdb5c[] __asm__("s_099cdb5c");
extern const CHBTraceInfo t091184e4_9d7ff8c __asm__("d_09d7ff8c");
extern const char n091184e4_99cdb94[] __asm__("s_099cdb94");
extern const CHBTraceInfo t091184e4_9d7ff80 __asm__("d_09d7ff80");
extern const char n091184e4_99cdbd0[] __asm__("s_099cdbd0");
extern const CHBTraceInfo t091184e4_9d7ff7c __asm__("d_09d7ff7c");
extern const char n091184e4_99cdc14[] __asm__("s_099cdc14");
void f091184e4(int initialize, int priority) __asm__("FUN_091184e4");

void f091184e4(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t091184e4_9d80010, n091184e4_99cd928);
    if (int c = g)
        traceInfoInit(&t091184e4_9d80004, n091184e4_99cd958);
    if (int c = g)
        traceInfoInit(&t091184e4_9d7fff8, n091184e4_99cd988);
    if (int c = g)
        traceInfoInit(&t091184e4_9d7ffec, n091184e4_99cd9b8);
    if (int c = g)
        traceInfoInit(&t091184e4_9d7ffe0, n091184e4_99cd9ec);
    if (int c = g)
        traceInfoInit(&t091184e4_9d7ffd4, n091184e4_99cda20);
    if (int c = g)
        traceInfoInit(&t091184e4_9d7ffc8, n091184e4_99cda58);
    if (int c = g)
        traceInfoInit(&t091184e4_9d7ffbc, n091184e4_99cdaa0);
    if (int c = g)
        traceInfoInit(&t091184e4_9d7ffb0, n091184e4_99cdae4);
    if (int c = g)
        traceInfoInit(&t091184e4_9d7ffa4, n091184e4_99cdb24);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t091184e4_9d7ff98, n091184e4_99cdb5c);
    if (int c = g)
        traceInfoInit(&t091184e4_9d7ff8c, n091184e4_99cdb94);
    if (int c = g)
        traceInfoInit(&t091184e4_9d7ff80, n091184e4_99cdbd0);
    if (int c = g)
        traceInfoInitB(&t091184e4_9d7ff7c, n091184e4_99cdc14);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t091184e4_9d7ff7c);
    if (int c = g)
        traceInfoFini(&t091184e4_9d7ff80);
    if (int c = g)
        traceInfoFini(&t091184e4_9d7ff8c);
    if (int c = g)
        traceInfoFini(&t091184e4_9d7ff98);
    if (int c = g)
        traceInfoFini(&t091184e4_9d7ffa4);
    if (int c = g)
        traceInfoFini(&t091184e4_9d7ffb0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t091184e4_9d7ffbc);
    if (int c = g)
        traceInfoFini(&t091184e4_9d7ffc8);
    if (int c = g)
        traceInfoFini(&t091184e4_9d7ffd4);
    if (int c = g)
        traceInfoFini(&t091184e4_9d7ffe0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t091184e4_9d7ffec);
    if (int c = g)
        traceInfoFini(&t091184e4_9d7fff8);
    if (int c = g)
        traceInfoFini(&t091184e4_9d80004);
    if (int c = g)
        traceInfoFini(&t091184e4_9d80010);
}

extern const CHBTraceInfo t0911cec4_9d800b0 __asm__("d_09d800b0");
extern const char n0911cec4_99cf6a0[] __asm__("s_099cf6a0");
extern const CHBTraceInfo t0911cec4_9d800a4 __asm__("d_09d800a4");
extern const char n0911cec4_99cf6c8[] __asm__("s_099cf6c8");
extern const CHBTraceInfo t0911cec4_9d80098 __asm__("d_09d80098");
extern const char n0911cec4_99cf6f0[] __asm__("s_099cf6f0");
extern const CHBTraceInfo t0911cec4_9d8008c __asm__("d_09d8008c");
extern const char n0911cec4_99cf714[] __asm__("s_099cf714");
extern const CHBTraceInfo t0911cec4_9d80080 __asm__("d_09d80080");
extern const char n0911cec4_99cf73c[] __asm__("s_099cf73c");
extern const CHBTraceInfo t0911cec4_9d80074 __asm__("d_09d80074");
extern const char n0911cec4_99cf768[] __asm__("s_099cf768");
extern const CHBTraceInfo t0911cec4_9d80068 __asm__("d_09d80068");
extern const char n0911cec4_99cf794[] __asm__("s_099cf794");
extern const CHBTraceInfo t0911cec4_9d8005c __asm__("d_09d8005c");
extern const char n0911cec4_99cf7d0[] __asm__("s_099cf7d0");
extern const CHBTraceInfo t0911cec4_9d80050 __asm__("d_09d80050");
extern const char n0911cec4_99cf808[] __asm__("s_099cf808");
extern const CHBTraceInfo t0911cec4_9d80044 __asm__("d_09d80044");
extern const char n0911cec4_99cf83c[] __asm__("s_099cf83c");
extern const CHBTraceInfo t0911cec4_9d80038 __asm__("d_09d80038");
extern const char n0911cec4_99cf868[] __asm__("s_099cf868");
extern const CHBTraceInfo t0911cec4_9d8002c __asm__("d_09d8002c");
extern const char n0911cec4_99cf898[] __asm__("s_099cf898");
extern const CHBTraceInfo t0911cec4_9d80020 __asm__("d_09d80020");
extern const char n0911cec4_99cf8cc[] __asm__("s_099cf8cc");
extern const CHBTraceInfo t0911cec4_9d8001c __asm__("d_09d8001c");
extern const char n0911cec4_99cf904[] __asm__("s_099cf904");
void f0911cec4(int initialize, int priority) __asm__("FUN_0911cec4");

void f0911cec4(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0911cec4_9d800b0, n0911cec4_99cf6a0);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d800a4, n0911cec4_99cf6c8);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d80098, n0911cec4_99cf6f0);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d8008c, n0911cec4_99cf714);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d80080, n0911cec4_99cf73c);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d80074, n0911cec4_99cf768);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d80068, n0911cec4_99cf794);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d8005c, n0911cec4_99cf7d0);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d80050, n0911cec4_99cf808);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d80044, n0911cec4_99cf83c);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0911cec4_9d80038, n0911cec4_99cf868);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d8002c, n0911cec4_99cf898);
    if (int c = g)
        traceInfoInit(&t0911cec4_9d80020, n0911cec4_99cf8cc);
    if (int c = g)
        traceInfoInitB(&t0911cec4_9d8001c, n0911cec4_99cf904);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t0911cec4_9d8001c);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d80020);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d8002c);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d80038);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d80044);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d80050);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0911cec4_9d8005c);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d80068);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d80074);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d80080);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0911cec4_9d8008c);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d80098);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d800a4);
    if (int c = g)
        traceInfoFini(&t0911cec4_9d800b0);
}

extern const CHBTraceInfo t0911fb3c_9d80150 __asm__("d_09d80150");
extern const char n0911fb3c_99d0968[] __asm__("s_099d0968");
extern const CHBTraceInfo t0911fb3c_9d80144 __asm__("d_09d80144");
extern const char n0911fb3c_99d0994[] __asm__("s_099d0994");
extern const CHBTraceInfo t0911fb3c_9d80138 __asm__("d_09d80138");
extern const char n0911fb3c_99d09c0[] __asm__("s_099d09c0");
extern const CHBTraceInfo t0911fb3c_9d8012c __asm__("d_09d8012c");
extern const char n0911fb3c_99d09ec[] __asm__("s_099d09ec");
extern const CHBTraceInfo t0911fb3c_9d80120 __asm__("d_09d80120");
extern const char n0911fb3c_99d0a1c[] __asm__("s_099d0a1c");
extern const CHBTraceInfo t0911fb3c_9d80114 __asm__("d_09d80114");
extern const char n0911fb3c_99d0a4c[] __asm__("s_099d0a4c");
extern const CHBTraceInfo t0911fb3c_9d80108 __asm__("d_09d80108");
extern const char n0911fb3c_99d0a80[] __asm__("s_099d0a80");
extern const CHBTraceInfo t0911fb3c_9d800fc __asm__("d_09d800fc");
extern const char n0911fb3c_99d0ac4[] __asm__("s_099d0ac4");
extern const CHBTraceInfo t0911fb3c_9d800f0 __asm__("d_09d800f0");
extern const char n0911fb3c_99d0b04[] __asm__("s_099d0b04");
extern const CHBTraceInfo t0911fb3c_9d800e4 __asm__("d_09d800e4");
extern const char n0911fb3c_99d0b40[] __asm__("s_099d0b40");
extern const CHBTraceInfo t0911fb3c_9d800d8 __asm__("d_09d800d8");
extern const char n0911fb3c_99d0b74[] __asm__("s_099d0b74");
extern const CHBTraceInfo t0911fb3c_9d800cc __asm__("d_09d800cc");
extern const char n0911fb3c_99d0ba8[] __asm__("s_099d0ba8");
extern const CHBTraceInfo t0911fb3c_9d800c0 __asm__("d_09d800c0");
extern const char n0911fb3c_99d0be0[] __asm__("s_099d0be0");
extern const CHBTraceInfo t0911fb3c_9d800bc __asm__("d_09d800bc");
extern const char n0911fb3c_99d0c20[] __asm__("s_099d0c20");
void f0911fb3c(int initialize, int priority) __asm__("FUN_0911fb3c");

void f0911fb3c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d80150, n0911fb3c_99d0968);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d80144, n0911fb3c_99d0994);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d80138, n0911fb3c_99d09c0);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d8012c, n0911fb3c_99d09ec);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d80120, n0911fb3c_99d0a1c);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d80114, n0911fb3c_99d0a4c);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d80108, n0911fb3c_99d0a80);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d800fc, n0911fb3c_99d0ac4);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d800f0, n0911fb3c_99d0b04);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d800e4, n0911fb3c_99d0b40);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d800d8, n0911fb3c_99d0b74);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d800cc, n0911fb3c_99d0ba8);
    if (int c = g)
        traceInfoInit(&t0911fb3c_9d800c0, n0911fb3c_99d0be0);
    if (int c = g)
        traceInfoInitB(&t0911fb3c_9d800bc, n0911fb3c_99d0c20);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t0911fb3c_9d800bc);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d800c0);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d800cc);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d800d8);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d800e4);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d800f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d800fc);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d80108);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d80114);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d80120);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d8012c);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d80138);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d80144);
    if (int c = g)
        traceInfoFini(&t0911fb3c_9d80150);
}

extern const CHBTraceInfo t091212fc_9d801f0 __asm__("d_09d801f0");
extern const char n091212fc_99d149c[] __asm__("s_099d149c");
extern const CHBTraceInfo t091212fc_9d801e4 __asm__("d_09d801e4");
extern const char n091212fc_99d14c8[] __asm__("s_099d14c8");
extern const CHBTraceInfo t091212fc_9d801d8 __asm__("d_09d801d8");
extern const char n091212fc_99d14f4[] __asm__("s_099d14f4");
extern const CHBTraceInfo t091212fc_9d801cc __asm__("d_09d801cc");
extern const char n091212fc_99d151c[] __asm__("s_099d151c");
extern const CHBTraceInfo t091212fc_9d801c0 __asm__("d_09d801c0");
extern const char n091212fc_99d1548[] __asm__("s_099d1548");
extern const CHBTraceInfo t091212fc_9d801b4 __asm__("d_09d801b4");
extern const char n091212fc_99d1578[] __asm__("s_099d1578");
extern const CHBTraceInfo t091212fc_9d801a8 __asm__("d_09d801a8");
extern const char n091212fc_99d15a8[] __asm__("s_099d15a8");
extern const CHBTraceInfo t091212fc_9d8019c __asm__("d_09d8019c");
extern const char n091212fc_99d15e8[] __asm__("s_099d15e8");
extern const CHBTraceInfo t091212fc_9d80190 __asm__("d_09d80190");
extern const char n091212fc_99d1624[] __asm__("s_099d1624");
extern const CHBTraceInfo t091212fc_9d80184 __asm__("d_09d80184");
extern const char n091212fc_99d165c[] __asm__("s_099d165c");
extern const CHBTraceInfo t091212fc_9d80178 __asm__("d_09d80178");
extern const char n091212fc_99d168c[] __asm__("s_099d168c");
extern const CHBTraceInfo t091212fc_9d8016c __asm__("d_09d8016c");
extern const char n091212fc_99d16c0[] __asm__("s_099d16c0");
extern const CHBTraceInfo t091212fc_9d80160 __asm__("d_09d80160");
extern const char n091212fc_99d16f8[] __asm__("s_099d16f8");
extern const CHBTraceInfo t091212fc_9d8015c __asm__("d_09d8015c");
extern const char n091212fc_99d1734[] __asm__("s_099d1734");
void f091212fc(int initialize, int priority) __asm__("FUN_091212fc");

void f091212fc(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t091212fc_9d801f0, n091212fc_99d149c);
    if (int c = g)
        traceInfoInit(&t091212fc_9d801e4, n091212fc_99d14c8);
    if (int c = g)
        traceInfoInit(&t091212fc_9d801d8, n091212fc_99d14f4);
    if (int c = g)
        traceInfoInit(&t091212fc_9d801cc, n091212fc_99d151c);
    if (int c = g)
        traceInfoInit(&t091212fc_9d801c0, n091212fc_99d1548);
    if (int c = g)
        traceInfoInit(&t091212fc_9d801b4, n091212fc_99d1578);
    if (int c = g)
        traceInfoInit(&t091212fc_9d801a8, n091212fc_99d15a8);
    if (int c = g)
        traceInfoInit(&t091212fc_9d8019c, n091212fc_99d15e8);
    if (int c = g)
        traceInfoInit(&t091212fc_9d80190, n091212fc_99d1624);
    if (int c = g)
        traceInfoInit(&t091212fc_9d80184, n091212fc_99d165c);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t091212fc_9d80178, n091212fc_99d168c);
    if (int c = g)
        traceInfoInit(&t091212fc_9d8016c, n091212fc_99d16c0);
    if (int c = g)
        traceInfoInit(&t091212fc_9d80160, n091212fc_99d16f8);
    if (int c = g)
        traceInfoInitB(&t091212fc_9d8015c, n091212fc_99d1734);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t091212fc_9d8015c);
    if (int c = g)
        traceInfoFini(&t091212fc_9d80160);
    if (int c = g)
        traceInfoFini(&t091212fc_9d8016c);
    if (int c = g)
        traceInfoFini(&t091212fc_9d80178);
    if (int c = g)
        traceInfoFini(&t091212fc_9d80184);
    if (int c = g)
        traceInfoFini(&t091212fc_9d80190);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t091212fc_9d8019c);
    if (int c = g)
        traceInfoFini(&t091212fc_9d801a8);
    if (int c = g)
        traceInfoFini(&t091212fc_9d801b4);
    if (int c = g)
        traceInfoFini(&t091212fc_9d801c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t091212fc_9d801cc);
    if (int c = g)
        traceInfoFini(&t091212fc_9d801d8);
    if (int c = g)
        traceInfoFini(&t091212fc_9d801e4);
    if (int c = g)
        traceInfoFini(&t091212fc_9d801f0);
}

