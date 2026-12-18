/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");
void eventCreatorInit(const CHBTraceInfo *info, const char *name, void *creator) __asm__("FUN_0807c900");
void eventCreatorFini(const CHBTraceInfo *info) __asm__("FUN_0807c94c");

extern const CHBTraceInfo traceE08062240A __asm__("d_09a6af4c");
extern const CHBTraceInfo traceE08062240B __asm__("d_09a6af40");
extern const char nameE08062240[] __asm__("s_093d3708");
extern char creatorE08062240[] __asm__("FUN_080621c8");
void staticInitE08062240(int initialize, int priority) __asm__("FUN_08062240");

void staticInitE08062240(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08062240A, nameE08062240);
    if (int c = g)
        eventCreatorInit(&traceE08062240B, nameE08062240, creatorE08062240);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08062240B);
    if (int c = g)
        eventInfoFini(&traceE08062240A);
}

extern const CHBTraceInfo traceE080629e4A __asm__("d_09a6af5c");
extern const CHBTraceInfo traceE080629e4B __asm__("d_09a6af50");
extern const char nameE080629e4[] __asm__("s_093d3778");
extern char creatorE080629e4[] __asm__("FUN_080629ac");
void staticInitE080629e4(int initialize, int priority) __asm__("FUN_080629e4");

void staticInitE080629e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080629e4A, nameE080629e4);
    if (int c = g)
        eventCreatorInit(&traceE080629e4B, nameE080629e4, creatorE080629e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080629e4B);
    if (int c = g)
        eventInfoFini(&traceE080629e4A);
}

extern const CHBTraceInfo traceE0806c398A __asm__("d_09a6b184");
extern const CHBTraceInfo traceE0806c398B __asm__("d_09a6b178");
extern const char nameE0806c398[] __asm__("s_093d4610");
extern char creatorE0806c398[] __asm__("FUN_0806c360");
void staticInitE0806c398(int initialize, int priority) __asm__("FUN_0806c398");

void staticInitE0806c398(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0806c398A, nameE0806c398);
    if (int c = g)
        eventCreatorInit(&traceE0806c398B, nameE0806c398, creatorE0806c398);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0806c398B);
    if (int c = g)
        eventInfoFini(&traceE0806c398A);
}

extern const CHBTraceInfo traceE0806eac0A __asm__("d_09a6b1c8");
extern const CHBTraceInfo traceE0806eac0B __asm__("d_09a6b1bc");
extern const char nameE0806eac0[] __asm__("s_093d4a78");
extern char creatorE0806eac0[] __asm__("FUN_0806ea48");
void staticInitE0806eac0(int initialize, int priority) __asm__("FUN_0806eac0");

void staticInitE0806eac0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0806eac0A, nameE0806eac0);
    if (int c = g)
        eventCreatorInit(&traceE0806eac0B, nameE0806eac0, creatorE0806eac0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0806eac0B);
    if (int c = g)
        eventInfoFini(&traceE0806eac0A);
}

extern const CHBTraceInfo traceE0806fd90A __asm__("d_09a6b1d8");
extern const CHBTraceInfo traceE0806fd90B __asm__("d_09a6b1cc");
extern const char nameE0806fd90[] __asm__("s_093d4ae0");
extern char creatorE0806fd90[] __asm__("FUN_0806fd58");
void staticInitE0806fd90(int initialize, int priority) __asm__("FUN_0806fd90");

void staticInitE0806fd90(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0806fd90A, nameE0806fd90);
    if (int c = g)
        eventCreatorInit(&traceE0806fd90B, nameE0806fd90, creatorE0806fd90);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0806fd90B);
    if (int c = g)
        eventInfoFini(&traceE0806fd90A);
}

extern const CHBTraceInfo traceE0808531cA __asm__("d_09a6b604");
extern const CHBTraceInfo traceE0808531cB __asm__("d_09a6b5f8");
extern const char nameE0808531c[] __asm__("s_093d6638");
extern char creatorE0808531c[] __asm__("FUN_080852a4");
void staticInitE0808531c(int initialize, int priority) __asm__("FUN_0808531c");

void staticInitE0808531c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0808531cA, nameE0808531c);
    if (int c = g)
        eventCreatorInit(&traceE0808531cB, nameE0808531c, creatorE0808531c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0808531cB);
    if (int c = g)
        eventInfoFini(&traceE0808531cA);
}

extern const CHBTraceInfo traceE08085510A __asm__("d_09a6b614");
extern const CHBTraceInfo traceE08085510B __asm__("d_09a6b608");
extern const char nameE08085510[] __asm__("s_093d6680");
extern char creatorE08085510[] __asm__("FUN_080854d8");
void staticInitE08085510(int initialize, int priority) __asm__("FUN_08085510");

void staticInitE08085510(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08085510A, nameE08085510);
    if (int c = g)
        eventCreatorInit(&traceE08085510B, nameE08085510, creatorE08085510);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08085510B);
    if (int c = g)
        eventInfoFini(&traceE08085510A);
}

extern const CHBTraceInfo traceE080891c0A __asm__("d_09a6b6e8");
extern const CHBTraceInfo traceE080891c0B __asm__("d_09a6b6dc");
extern const char nameE080891c0[] __asm__("s_093d6dbc");
extern char creatorE080891c0[] __asm__("FUN_08089148");
void staticInitE080891c0(int initialize, int priority) __asm__("FUN_080891c0");

void staticInitE080891c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080891c0A, nameE080891c0);
    if (int c = g)
        eventCreatorInit(&traceE080891c0B, nameE080891c0, creatorE080891c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080891c0B);
    if (int c = g)
        eventInfoFini(&traceE080891c0A);
}

extern const CHBTraceInfo traceE080894a0A __asm__("d_09a6b6f8");
extern const CHBTraceInfo traceE080894a0B __asm__("d_09a6b6ec");
extern const char nameE080894a0[] __asm__("s_093d6e04");
extern char creatorE080894a0[] __asm__("FUN_08089468");
void staticInitE080894a0(int initialize, int priority) __asm__("FUN_080894a0");

void staticInitE080894a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080894a0A, nameE080894a0);
    if (int c = g)
        eventCreatorInit(&traceE080894a0B, nameE080894a0, creatorE080894a0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080894a0B);
    if (int c = g)
        eventInfoFini(&traceE080894a0A);
}

extern const CHBTraceInfo traceE0808d038A __asm__("d_09a6b810");
extern const CHBTraceInfo traceE0808d038B __asm__("d_09a6b804");
extern const char nameE0808d038[] __asm__("s_093d73b0");
extern char creatorE0808d038[] __asm__("FUN_0808d008");
void staticInitE0808d038(int initialize, int priority) __asm__("FUN_0808d038");

void staticInitE0808d038(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0808d038A, nameE0808d038);
    if (int c = g)
        eventCreatorInit(&traceE0808d038B, nameE0808d038, creatorE0808d038);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0808d038B);
    if (int c = g)
        eventInfoFini(&traceE0808d038A);
}

extern const CHBTraceInfo traceE08092574A __asm__("d_09a6b850");
extern const CHBTraceInfo traceE08092574B __asm__("d_09a6b844");
extern const char nameE08092574[] __asm__("s_093d77d8");
extern char creatorE08092574[] __asm__("FUN_0809253c");
void staticInitE08092574(int initialize, int priority) __asm__("FUN_08092574");

void staticInitE08092574(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08092574A, nameE08092574);
    if (int c = g)
        eventCreatorInit(&traceE08092574B, nameE08092574, creatorE08092574);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08092574B);
    if (int c = g)
        eventInfoFini(&traceE08092574A);
}

extern const CHBTraceInfo traceE08092964A __asm__("d_09a6b860");
extern const CHBTraceInfo traceE08092964B __asm__("d_09a6b854");
extern const char nameE08092964[] __asm__("s_093d7834");
extern char creatorE08092964[] __asm__("FUN_0809292c");
void staticInitE08092964(int initialize, int priority) __asm__("FUN_08092964");

void staticInitE08092964(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08092964A, nameE08092964);
    if (int c = g)
        eventCreatorInit(&traceE08092964B, nameE08092964, creatorE08092964);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08092964B);
    if (int c = g)
        eventInfoFini(&traceE08092964A);
}

extern const CHBTraceInfo traceE08092e14A __asm__("d_09a6b870");
extern const CHBTraceInfo traceE08092e14B __asm__("d_09a6b864");
extern const char nameE08092e14[] __asm__("s_093d7890");
extern char creatorE08092e14[] __asm__("FUN_08092ddc");
void staticInitE08092e14(int initialize, int priority) __asm__("FUN_08092e14");

void staticInitE08092e14(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08092e14A, nameE08092e14);
    if (int c = g)
        eventCreatorInit(&traceE08092e14B, nameE08092e14, creatorE08092e14);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08092e14B);
    if (int c = g)
        eventInfoFini(&traceE08092e14A);
}

extern const CHBTraceInfo traceE080d2aecA __asm__("d_09a6c780");
extern const CHBTraceInfo traceE080d2aecB __asm__("d_09a6c774");
extern const char nameE080d2aec[] __asm__("s_093e2350");
extern char creatorE080d2aec[] __asm__("FUN_080d2ab4");
void staticInitE080d2aec(int initialize, int priority) __asm__("FUN_080d2aec");

void staticInitE080d2aec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080d2aecA, nameE080d2aec);
    if (int c = g)
        eventCreatorInit(&traceE080d2aecB, nameE080d2aec, creatorE080d2aec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080d2aecB);
    if (int c = g)
        eventInfoFini(&traceE080d2aecA);
}

extern const CHBTraceInfo traceE080ecb14A __asm__("d_09a6ca6c");
extern const CHBTraceInfo traceE080ecb14B __asm__("d_09a6ca60");
extern const char nameE080ecb14[] __asm__("s_093e6638");
extern char creatorE080ecb14[] __asm__("FUN_080ecadc");
void staticInitE080ecb14(int initialize, int priority) __asm__("FUN_080ecb14");

void staticInitE080ecb14(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080ecb14A, nameE080ecb14);
    if (int c = g)
        eventCreatorInit(&traceE080ecb14B, nameE080ecb14, creatorE080ecb14);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080ecb14B);
    if (int c = g)
        eventInfoFini(&traceE080ecb14A);
}

extern const CHBTraceInfo traceE080ed2b8A __asm__("d_09a6ca7c");
extern const CHBTraceInfo traceE080ed2b8B __asm__("d_09a6ca70");
extern const char nameE080ed2b8[] __asm__("s_093e66a4");
extern char creatorE080ed2b8[] __asm__("FUN_080ed280");
void staticInitE080ed2b8(int initialize, int priority) __asm__("FUN_080ed2b8");

void staticInitE080ed2b8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080ed2b8A, nameE080ed2b8);
    if (int c = g)
        eventCreatorInit(&traceE080ed2b8B, nameE080ed2b8, creatorE080ed2b8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080ed2b8B);
    if (int c = g)
        eventInfoFini(&traceE080ed2b8A);
}

extern const CHBTraceInfo traceE080eed2cA __asm__("d_09a6ca94");
extern const CHBTraceInfo traceE080eed2cB __asm__("d_09a6ca88");
extern const char nameE080eed2c[] __asm__("s_093e6794");
extern char creatorE080eed2c[] __asm__("FUN_080eeba8");
void staticInitE080eed2c(int initialize, int priority) __asm__("FUN_080eed2c");

void staticInitE080eed2c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080eed2cA, nameE080eed2c);
    if (int c = g)
        eventCreatorInit(&traceE080eed2cB, nameE080eed2c, creatorE080eed2c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080eed2cB);
    if (int c = g)
        eventInfoFini(&traceE080eed2cA);
}

extern const CHBTraceInfo traceE080ef210A __asm__("d_09a6caa4");
extern const CHBTraceInfo traceE080ef210B __asm__("d_09a6ca98");
extern const char nameE080ef210[] __asm__("s_093e67f4");
extern char creatorE080ef210[] __asm__("FUN_080ef1d8");
void staticInitE080ef210(int initialize, int priority) __asm__("FUN_080ef210");

void staticInitE080ef210(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080ef210A, nameE080ef210);
    if (int c = g)
        eventCreatorInit(&traceE080ef210B, nameE080ef210, creatorE080ef210);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080ef210B);
    if (int c = g)
        eventInfoFini(&traceE080ef210A);
}

extern const CHBTraceInfo traceE080f0f4cA __asm__("d_09a6cae4");
extern const CHBTraceInfo traceE080f0f4cB __asm__("d_09a6cad8");
extern const char nameE080f0f4c[] __asm__("s_093e6a34");
extern char creatorE080f0f4c[] __asm__("FUN_080f0e2c");
void staticInitE080f0f4c(int initialize, int priority) __asm__("FUN_080f0f4c");

void staticInitE080f0f4c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080f0f4cA, nameE080f0f4c);
    if (int c = g)
        eventCreatorInit(&traceE080f0f4cB, nameE080f0f4c, creatorE080f0f4c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080f0f4cB);
    if (int c = g)
        eventInfoFini(&traceE080f0f4cA);
}

extern const CHBTraceInfo traceE080f158cA __asm__("d_09a6caf4");
extern const CHBTraceInfo traceE080f158cB __asm__("d_09a6cae8");
extern const char nameE080f158c[] __asm__("s_093e6a9c");
extern char creatorE080f158c[] __asm__("FUN_080f1554");
void staticInitE080f158c(int initialize, int priority) __asm__("FUN_080f158c");

void staticInitE080f158c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080f158cA, nameE080f158c);
    if (int c = g)
        eventCreatorInit(&traceE080f158cB, nameE080f158c, creatorE080f158c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080f158cB);
    if (int c = g)
        eventInfoFini(&traceE080f158cA);
}

extern const CHBTraceInfo traceE080f3b0cA __asm__("d_09a6cb34");
extern const CHBTraceInfo traceE080f3b0cB __asm__("d_09a6cb28");
extern const char nameE080f3b0c[] __asm__("s_093e6ce8");
extern char creatorE080f3b0c[] __asm__("FUN_080f39a8");
void staticInitE080f3b0c(int initialize, int priority) __asm__("FUN_080f3b0c");

void staticInitE080f3b0c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080f3b0cA, nameE080f3b0c);
    if (int c = g)
        eventCreatorInit(&traceE080f3b0cB, nameE080f3b0c, creatorE080f3b0c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080f3b0cB);
    if (int c = g)
        eventInfoFini(&traceE080f3b0cA);
}

extern const CHBTraceInfo traceE080f3ef4A __asm__("d_09a6cb44");
extern const CHBTraceInfo traceE080f3ef4B __asm__("d_09a6cb38");
extern const char nameE080f3ef4[] __asm__("s_093e6d4c");
extern char creatorE080f3ef4[] __asm__("FUN_080f3ebc");
void staticInitE080f3ef4(int initialize, int priority) __asm__("FUN_080f3ef4");

void staticInitE080f3ef4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE080f3ef4A, nameE080f3ef4);
    if (int c = g)
        eventCreatorInit(&traceE080f3ef4B, nameE080f3ef4, creatorE080f3ef4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE080f3ef4B);
    if (int c = g)
        eventInfoFini(&traceE080f3ef4A);
}

extern const CHBTraceInfo traceE0810c2dcA __asm__("d_09a6cbb8");
extern const CHBTraceInfo traceE0810c2dcB __asm__("d_09a6cbac");
extern const char nameE0810c2dc[] __asm__("s_093e8c60");
extern char creatorE0810c2dc[] __asm__("FUN_0810b77c");
void staticInitE0810c2dc(int initialize, int priority) __asm__("FUN_0810c2dc");

void staticInitE0810c2dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0810c2dcA, nameE0810c2dc);
    if (int c = g)
        eventCreatorInit(&traceE0810c2dcB, nameE0810c2dc, creatorE0810c2dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0810c2dcB);
    if (int c = g)
        eventInfoFini(&traceE0810c2dcA);
}

extern const CHBTraceInfo traceE0810d464A __asm__("d_09a6cbc8");
extern const CHBTraceInfo traceE0810d464B __asm__("d_09a6cbbc");
extern const char nameE0810d464[] __asm__("s_093e8cb4");
extern char creatorE0810d464[] __asm__("FUN_0810d42c");
void staticInitE0810d464(int initialize, int priority) __asm__("FUN_0810d464");

void staticInitE0810d464(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0810d464A, nameE0810d464);
    if (int c = g)
        eventCreatorInit(&traceE0810d464B, nameE0810d464, creatorE0810d464);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0810d464B);
    if (int c = g)
        eventInfoFini(&traceE0810d464A);
}

extern const CHBTraceInfo traceE0810ef3cA __asm__("d_09a6cbe0");
extern const CHBTraceInfo traceE0810ef3cB __asm__("d_09a6cbd4");
extern const char nameE0810ef3c[] __asm__("s_093e8d70");
extern char creatorE0810ef3c[] __asm__("FUN_0810edb8");
void staticInitE0810ef3c(int initialize, int priority) __asm__("FUN_0810ef3c");

void staticInitE0810ef3c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0810ef3cA, nameE0810ef3c);
    if (int c = g)
        eventCreatorInit(&traceE0810ef3cB, nameE0810ef3c, creatorE0810ef3c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0810ef3cB);
    if (int c = g)
        eventInfoFini(&traceE0810ef3cA);
}

extern const CHBTraceInfo traceE0810f2ccA __asm__("d_09a6cbf0");
extern const CHBTraceInfo traceE0810f2ccB __asm__("d_09a6cbe4");
extern const char nameE0810f2cc[] __asm__("s_093e8dc4");
extern char creatorE0810f2cc[] __asm__("FUN_0810f294");
void staticInitE0810f2cc(int initialize, int priority) __asm__("FUN_0810f2cc");

void staticInitE0810f2cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0810f2ccA, nameE0810f2cc);
    if (int c = g)
        eventCreatorInit(&traceE0810f2ccB, nameE0810f2cc, creatorE0810f2cc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0810f2ccB);
    if (int c = g)
        eventInfoFini(&traceE0810f2ccA);
}

extern const CHBTraceInfo traceE0816aab0A __asm__("d_09a6dcdc");
extern const CHBTraceInfo traceE0816aab0B __asm__("d_09a6dcd0");
extern const char nameE0816aab0[] __asm__("s_09401108");
extern char creatorE0816aab0[] __asm__("FUN_0816a6a0");
void staticInitE0816aab0(int initialize, int priority) __asm__("FUN_0816aab0");

void staticInitE0816aab0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0816aab0A, nameE0816aab0);
    if (int c = g)
        eventCreatorInit(&traceE0816aab0B, nameE0816aab0, creatorE0816aab0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0816aab0B);
    if (int c = g)
        eventInfoFini(&traceE0816aab0A);
}

extern const CHBTraceInfo traceE0816c854A __asm__("d_09a6dcec");
extern const CHBTraceInfo traceE0816c854B __asm__("d_09a6dce0");
extern const char nameE0816c854[] __asm__("s_09401164");
extern char creatorE0816c854[] __asm__("FUN_0816c81c");
void staticInitE0816c854(int initialize, int priority) __asm__("FUN_0816c854");

void staticInitE0816c854(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0816c854A, nameE0816c854);
    if (int c = g)
        eventCreatorInit(&traceE0816c854B, nameE0816c854, creatorE0816c854);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0816c854B);
    if (int c = g)
        eventInfoFini(&traceE0816c854A);
}

extern const CHBTraceInfo traceE0817b744A __asm__("d_09a6dd2c");
extern const CHBTraceInfo traceE0817b744B __asm__("d_09a6dd20");
extern const char nameE0817b744[] __asm__("s_094017cc");
extern char creatorE0817b744[] __asm__("FUN_0817adf8");
void staticInitE0817b744(int initialize, int priority) __asm__("FUN_0817b744");

void staticInitE0817b744(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0817b744A, nameE0817b744);
    if (int c = g)
        eventCreatorInit(&traceE0817b744B, nameE0817b744, creatorE0817b744);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0817b744B);
    if (int c = g)
        eventInfoFini(&traceE0817b744A);
}

extern const CHBTraceInfo traceE0817c4e8A __asm__("d_09a6dd3c");
extern const CHBTraceInfo traceE0817c4e8B __asm__("d_09a6dd30");
extern const char nameE0817c4e8[] __asm__("s_09401828");
extern char creatorE0817c4e8[] __asm__("FUN_0817c4b0");
void staticInitE0817c4e8(int initialize, int priority) __asm__("FUN_0817c4e8");

void staticInitE0817c4e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0817c4e8A, nameE0817c4e8);
    if (int c = g)
        eventCreatorInit(&traceE0817c4e8B, nameE0817c4e8, creatorE0817c4e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0817c4e8B);
    if (int c = g)
        eventInfoFini(&traceE0817c4e8A);
}

extern const CHBTraceInfo traceE0817eaecA __asm__("d_09a6dd54");
extern const CHBTraceInfo traceE0817eaecB __asm__("d_09a6dd48");
extern const char nameE0817eaec[] __asm__("s_09401960");
extern char creatorE0817eaec[] __asm__("FUN_0817e8d4");
void staticInitE0817eaec(int initialize, int priority) __asm__("FUN_0817eaec");

void staticInitE0817eaec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0817eaecA, nameE0817eaec);
    if (int c = g)
        eventCreatorInit(&traceE0817eaecB, nameE0817eaec, creatorE0817eaec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0817eaecB);
    if (int c = g)
        eventInfoFini(&traceE0817eaecA);
}

extern const CHBTraceInfo traceE0817f03cA __asm__("d_09a6dd64");
extern const CHBTraceInfo traceE0817f03cB __asm__("d_09a6dd58");
extern const char nameE0817f03c[] __asm__("s_094019cc");
extern char creatorE0817f03c[] __asm__("FUN_0817f004");
void staticInitE0817f03c(int initialize, int priority) __asm__("FUN_0817f03c");

void staticInitE0817f03c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0817f03cA, nameE0817f03c);
    if (int c = g)
        eventCreatorInit(&traceE0817f03cB, nameE0817f03c, creatorE0817f03c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0817f03cB);
    if (int c = g)
        eventInfoFini(&traceE0817f03cA);
}

extern const CHBTraceInfo traceE081809b4A __asm__("d_09a6dd7c");
extern const CHBTraceInfo traceE081809b4B __asm__("d_09a6dd70");
extern const char nameE081809b4[] __asm__("s_09401afc");
extern char creatorE081809b4[] __asm__("FUN_0818097c");
void staticInitE081809b4(int initialize, int priority) __asm__("FUN_081809b4");

void staticInitE081809b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081809b4A, nameE081809b4);
    if (int c = g)
        eventCreatorInit(&traceE081809b4B, nameE081809b4, creatorE081809b4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081809b4B);
    if (int c = g)
        eventInfoFini(&traceE081809b4A);
}

extern const CHBTraceInfo traceE08180db8A __asm__("d_09a6dd8c");
extern const CHBTraceInfo traceE08180db8B __asm__("d_09a6dd80");
extern const char nameE08180db8[] __asm__("s_09401b4c");
extern char creatorE08180db8[] __asm__("FUN_08180d80");
void staticInitE08180db8(int initialize, int priority) __asm__("FUN_08180db8");

void staticInitE08180db8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08180db8A, nameE08180db8);
    if (int c = g)
        eventCreatorInit(&traceE08180db8B, nameE08180db8, creatorE08180db8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08180db8B);
    if (int c = g)
        eventInfoFini(&traceE08180db8A);
}

extern const CHBTraceInfo traceE081b3a18A __asm__("d_09a75dd4");
extern const CHBTraceInfo traceE081b3a18B __asm__("d_09a75dc8");
extern const char nameE081b3a18[] __asm__("s_09409754");
extern char creatorE081b3a18[] __asm__("FUN_081b38d4");
void staticInitE081b3a18(int initialize, int priority) __asm__("FUN_081b3a18");

void staticInitE081b3a18(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081b3a18A, nameE081b3a18);
    if (int c = g)
        eventCreatorInit(&traceE081b3a18B, nameE081b3a18, creatorE081b3a18);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081b3a18B);
    if (int c = g)
        eventInfoFini(&traceE081b3a18A);
}

extern const CHBTraceInfo traceE081b3d94A __asm__("d_09a75de4");
extern const CHBTraceInfo traceE081b3d94B __asm__("d_09a75dd8");
extern const char nameE081b3d94[] __asm__("s_0940979c");
extern char creatorE081b3d94[] __asm__("FUN_081b3d5c");
void staticInitE081b3d94(int initialize, int priority) __asm__("FUN_081b3d94");

void staticInitE081b3d94(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081b3d94A, nameE081b3d94);
    if (int c = g)
        eventCreatorInit(&traceE081b3d94B, nameE081b3d94, creatorE081b3d94);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081b3d94B);
    if (int c = g)
        eventInfoFini(&traceE081b3d94A);
}

extern const CHBTraceInfo traceE081cdf74A __asm__("d_09a760e8");
extern const CHBTraceInfo traceE081cdf74B __asm__("d_09a760dc");
extern const char nameE081cdf74[] __asm__("s_0940e8c0");
extern char creatorE081cdf74[] __asm__("FUN_081cdca8");
void staticInitE081cdf74(int initialize, int priority) __asm__("FUN_081cdf74");

void staticInitE081cdf74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081cdf74A, nameE081cdf74);
    if (int c = g)
        eventCreatorInit(&traceE081cdf74B, nameE081cdf74, creatorE081cdf74);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081cdf74B);
    if (int c = g)
        eventInfoFini(&traceE081cdf74A);
}

extern const CHBTraceInfo traceE081ce424A __asm__("d_09a760f8");
extern const CHBTraceInfo traceE081ce424B __asm__("d_09a760ec");
extern const char nameE081ce424[] __asm__("s_0940e910");
extern char creatorE081ce424[] __asm__("FUN_081ce3ec");
void staticInitE081ce424(int initialize, int priority) __asm__("FUN_081ce424");

void staticInitE081ce424(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081ce424A, nameE081ce424);
    if (int c = g)
        eventCreatorInit(&traceE081ce424B, nameE081ce424, creatorE081ce424);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081ce424B);
    if (int c = g)
        eventInfoFini(&traceE081ce424A);
}

extern const CHBTraceInfo traceE081cf6c8A __asm__("d_09a76134");
extern const CHBTraceInfo traceE081cf6c8B __asm__("d_09a76128");
extern const char nameE081cf6c8[] __asm__("s_0940ead8");
extern char creatorE081cf6c8[] __asm__("FUN_081cf524");
void staticInitE081cf6c8(int initialize, int priority) __asm__("FUN_081cf6c8");

void staticInitE081cf6c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081cf6c8A, nameE081cf6c8);
    if (int c = g)
        eventCreatorInit(&traceE081cf6c8B, nameE081cf6c8, creatorE081cf6c8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081cf6c8B);
    if (int c = g)
        eventInfoFini(&traceE081cf6c8A);
}

extern const CHBTraceInfo traceE081cfaccA __asm__("d_09a76144");
extern const CHBTraceInfo traceE081cfaccB __asm__("d_09a76138");
extern const char nameE081cfacc[] __asm__("s_0940eb28");
extern char creatorE081cfacc[] __asm__("FUN_081cfa94");
void staticInitE081cfacc(int initialize, int priority) __asm__("FUN_081cfacc");

void staticInitE081cfacc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081cfaccA, nameE081cfacc);
    if (int c = g)
        eventCreatorInit(&traceE081cfaccB, nameE081cfacc, creatorE081cfacc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081cfaccB);
    if (int c = g)
        eventInfoFini(&traceE081cfaccA);
}

extern const CHBTraceInfo traceE081d2644A __asm__("d_09a76180");
extern const CHBTraceInfo traceE081d2644B __asm__("d_09a76174");
extern const char nameE081d2644[] __asm__("s_0940ed08");
extern char creatorE081d2644[] __asm__("FUN_081d2308");
void staticInitE081d2644(int initialize, int priority) __asm__("FUN_081d2644");

void staticInitE081d2644(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081d2644A, nameE081d2644);
    if (int c = g)
        eventCreatorInit(&traceE081d2644B, nameE081d2644, creatorE081d2644);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081d2644B);
    if (int c = g)
        eventInfoFini(&traceE081d2644A);
}

extern const CHBTraceInfo traceE081d299cA __asm__("d_09a76190");
extern const CHBTraceInfo traceE081d299cB __asm__("d_09a76184");
extern const char nameE081d299c[] __asm__("s_0940ed58");
extern char creatorE081d299c[] __asm__("FUN_081d2964");
void staticInitE081d299c(int initialize, int priority) __asm__("FUN_081d299c");

void staticInitE081d299c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081d299cA, nameE081d299c);
    if (int c = g)
        eventCreatorInit(&traceE081d299cB, nameE081d299c, creatorE081d299c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081d299cB);
    if (int c = g)
        eventInfoFini(&traceE081d299cA);
}

extern const CHBTraceInfo traceE081d5040A __asm__("d_09a761cc");
extern const CHBTraceInfo traceE081d5040B __asm__("d_09a761c0");
extern const char nameE081d5040[] __asm__("s_0940f01c");
extern char creatorE081d5040[] __asm__("FUN_081d4d84");
void staticInitE081d5040(int initialize, int priority) __asm__("FUN_081d5040");

void staticInitE081d5040(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081d5040A, nameE081d5040);
    if (int c = g)
        eventCreatorInit(&traceE081d5040B, nameE081d5040, creatorE081d5040);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081d5040B);
    if (int c = g)
        eventInfoFini(&traceE081d5040A);
}

extern const CHBTraceInfo traceE081d5904A __asm__("d_09a761dc");
extern const CHBTraceInfo traceE081d5904B __asm__("d_09a761d0");
extern const char nameE081d5904[] __asm__("s_0940f07c");
extern char creatorE081d5904[] __asm__("FUN_081d58cc");
void staticInitE081d5904(int initialize, int priority) __asm__("FUN_081d5904");

void staticInitE081d5904(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081d5904A, nameE081d5904);
    if (int c = g)
        eventCreatorInit(&traceE081d5904B, nameE081d5904, creatorE081d5904);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081d5904B);
    if (int c = g)
        eventInfoFini(&traceE081d5904A);
}

extern const CHBTraceInfo traceE081d77bcA __asm__("d_09a76218");
extern const CHBTraceInfo traceE081d77bcB __asm__("d_09a7620c");
extern const char nameE081d77bc[] __asm__("s_0940f1e4");
extern char creatorE081d77bc[] __asm__("FUN_081d7744");
void staticInitE081d77bc(int initialize, int priority) __asm__("FUN_081d77bc");

void staticInitE081d77bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081d77bcA, nameE081d77bc);
    if (int c = g)
        eventCreatorInit(&traceE081d77bcB, nameE081d77bc, creatorE081d77bc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081d77bcB);
    if (int c = g)
        eventInfoFini(&traceE081d77bcA);
}

extern const CHBTraceInfo traceE081d7b88A __asm__("d_09a76228");
extern const CHBTraceInfo traceE081d7b88B __asm__("d_09a7621c");
extern const char nameE081d7b88[] __asm__("s_0940f230");
extern char creatorE081d7b88[] __asm__("FUN_081d7b50");
void staticInitE081d7b88(int initialize, int priority) __asm__("FUN_081d7b88");

void staticInitE081d7b88(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081d7b88A, nameE081d7b88);
    if (int c = g)
        eventCreatorInit(&traceE081d7b88B, nameE081d7b88, creatorE081d7b88);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081d7b88B);
    if (int c = g)
        eventInfoFini(&traceE081d7b88A);
}

extern const CHBTraceInfo traceE081d9da8A __asm__("d_09a76264");
extern const CHBTraceInfo traceE081d9da8B __asm__("d_09a76258");
extern const char nameE081d9da8[] __asm__("s_0940f4c0");
extern char creatorE081d9da8[] __asm__("FUN_081d9ac0");
void staticInitE081d9da8(int initialize, int priority) __asm__("FUN_081d9da8");

void staticInitE081d9da8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081d9da8A, nameE081d9da8);
    if (int c = g)
        eventCreatorInit(&traceE081d9da8B, nameE081d9da8, creatorE081d9da8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081d9da8B);
    if (int c = g)
        eventInfoFini(&traceE081d9da8A);
}

extern const CHBTraceInfo traceE081da48cA __asm__("d_09a76274");
extern const CHBTraceInfo traceE081da48cB __asm__("d_09a76268");
extern const char nameE081da48c[] __asm__("s_0940f530");
extern char creatorE081da48c[] __asm__("FUN_081da454");
void staticInitE081da48c(int initialize, int priority) __asm__("FUN_081da48c");

void staticInitE081da48c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081da48cA, nameE081da48c);
    if (int c = g)
        eventCreatorInit(&traceE081da48cB, nameE081da48c, creatorE081da48c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081da48cB);
    if (int c = g)
        eventInfoFini(&traceE081da48cA);
}

extern const CHBTraceInfo traceE081db43cA __asm__("d_09a762b0");
extern const CHBTraceInfo traceE081db43cB __asm__("d_09a762a4");
extern const char nameE081db43c[] __asm__("s_0940f690");
extern char creatorE081db43c[] __asm__("FUN_081db3c4");
void staticInitE081db43c(int initialize, int priority) __asm__("FUN_081db43c");

void staticInitE081db43c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081db43cA, nameE081db43c);
    if (int c = g)
        eventCreatorInit(&traceE081db43cB, nameE081db43c, creatorE081db43c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081db43cB);
    if (int c = g)
        eventInfoFini(&traceE081db43cA);
}

extern const CHBTraceInfo traceE081db880A __asm__("d_09a762c0");
extern const CHBTraceInfo traceE081db880B __asm__("d_09a762b4");
extern const char nameE081db880[] __asm__("s_0940f704");
extern char creatorE081db880[] __asm__("FUN_081db848");
void staticInitE081db880(int initialize, int priority) __asm__("FUN_081db880");

void staticInitE081db880(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081db880A, nameE081db880);
    if (int c = g)
        eventCreatorInit(&traceE081db880B, nameE081db880, creatorE081db880);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081db880B);
    if (int c = g)
        eventInfoFini(&traceE081db880A);
}

extern const CHBTraceInfo traceE081dcb44A __asm__("d_09a762fc");
extern const CHBTraceInfo traceE081dcb44B __asm__("d_09a762f0");
extern const char nameE081dcb44[] __asm__("s_0940f858");
extern char creatorE081dcb44[] __asm__("FUN_081dcacc");
void staticInitE081dcb44(int initialize, int priority) __asm__("FUN_081dcb44");

void staticInitE081dcb44(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081dcb44A, nameE081dcb44);
    if (int c = g)
        eventCreatorInit(&traceE081dcb44B, nameE081dcb44, creatorE081dcb44);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081dcb44B);
    if (int c = g)
        eventInfoFini(&traceE081dcb44A);
}

extern const CHBTraceInfo traceE081dcf1cA __asm__("d_09a7630c");
extern const CHBTraceInfo traceE081dcf1cB __asm__("d_09a76300");
extern const char nameE081dcf1c[] __asm__("s_0940f89c");
extern char creatorE081dcf1c[] __asm__("FUN_081dcee4");
void staticInitE081dcf1c(int initialize, int priority) __asm__("FUN_081dcf1c");

void staticInitE081dcf1c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081dcf1cA, nameE081dcf1c);
    if (int c = g)
        eventCreatorInit(&traceE081dcf1cB, nameE081dcf1c, creatorE081dcf1c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081dcf1cB);
    if (int c = g)
        eventInfoFini(&traceE081dcf1cA);
}

extern const CHBTraceInfo traceE081ddee4A __asm__("d_09a76348");
extern const CHBTraceInfo traceE081ddee4B __asm__("d_09a7633c");
extern const char nameE081ddee4[] __asm__("s_0940fa28");
extern char creatorE081ddee4[] __asm__("FUN_081dde6c");
void staticInitE081ddee4(int initialize, int priority) __asm__("FUN_081ddee4");

void staticInitE081ddee4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081ddee4A, nameE081ddee4);
    if (int c = g)
        eventCreatorInit(&traceE081ddee4B, nameE081ddee4, creatorE081ddee4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081ddee4B);
    if (int c = g)
        eventInfoFini(&traceE081ddee4A);
}

extern const CHBTraceInfo traceE081de410A __asm__("d_09a76358");
extern const CHBTraceInfo traceE081de410B __asm__("d_09a7634c");
extern const char nameE081de410[] __asm__("s_0940fa74");
extern char creatorE081de410[] __asm__("FUN_081de3d8");
void staticInitE081de410(int initialize, int priority) __asm__("FUN_081de410");

void staticInitE081de410(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081de410A, nameE081de410);
    if (int c = g)
        eventCreatorInit(&traceE081de410B, nameE081de410, creatorE081de410);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081de410B);
    if (int c = g)
        eventInfoFini(&traceE081de410A);
}

extern const CHBTraceInfo traceE081e0f3cA __asm__("d_09a76394");
extern const CHBTraceInfo traceE081e0f3cB __asm__("d_09a76388");
extern const char nameE081e0f3c[] __asm__("s_0940fcbc");
extern char creatorE081e0f3c[] __asm__("FUN_081e0bd8");
void staticInitE081e0f3c(int initialize, int priority) __asm__("FUN_081e0f3c");

void staticInitE081e0f3c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081e0f3cA, nameE081e0f3c);
    if (int c = g)
        eventCreatorInit(&traceE081e0f3cB, nameE081e0f3c, creatorE081e0f3c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081e0f3cB);
    if (int c = g)
        eventInfoFini(&traceE081e0f3cA);
}

extern const CHBTraceInfo traceE081e14d0A __asm__("d_09a763a4");
extern const CHBTraceInfo traceE081e14d0B __asm__("d_09a76398");
extern const char nameE081e14d0[] __asm__("s_0940fd08");
extern char creatorE081e14d0[] __asm__("FUN_081e1498");
void staticInitE081e14d0(int initialize, int priority) __asm__("FUN_081e14d0");

void staticInitE081e14d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE081e14d0A, nameE081e14d0);
    if (int c = g)
        eventCreatorInit(&traceE081e14d0B, nameE081e14d0, creatorE081e14d0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE081e14d0B);
    if (int c = g)
        eventInfoFini(&traceE081e14d0A);
}

extern const CHBTraceInfo traceE0832e240A __asm__("d_09cd8ccc");
extern const CHBTraceInfo traceE0832e240B __asm__("d_09cd8cc0");
extern const char nameE0832e240[] __asm__("s_094899a4");
extern char creatorE0832e240[] __asm__("FUN_0832e208");
void staticInitE0832e240(int initialize, int priority) __asm__("FUN_0832e240");

void staticInitE0832e240(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0832e240A, nameE0832e240);
    if (int c = g)
        eventCreatorInit(&traceE0832e240B, nameE0832e240, creatorE0832e240);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0832e240B);
    if (int c = g)
        eventInfoFini(&traceE0832e240A);
}

extern const CHBTraceInfo traceE0832e768A __asm__("d_09cd8cdc");
extern const CHBTraceInfo traceE0832e768B __asm__("d_09cd8cd0");
extern const char nameE0832e768[] __asm__("s_09489a00");
extern char creatorE0832e768[] __asm__("FUN_0832e730");
void staticInitE0832e768(int initialize, int priority) __asm__("FUN_0832e768");

void staticInitE0832e768(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0832e768A, nameE0832e768);
    if (int c = g)
        eventCreatorInit(&traceE0832e768B, nameE0832e768, creatorE0832e768);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0832e768B);
    if (int c = g)
        eventInfoFini(&traceE0832e768A);
}

extern const CHBTraceInfo traceE0832fa00A __asm__("d_09cd8cf4");
extern const CHBTraceInfo traceE0832fa00B __asm__("d_09cd8ce8");
extern const char nameE0832fa00[] __asm__("s_09489b04");
extern char creatorE0832fa00[] __asm__("FUN_0832f988");
void staticInitE0832fa00(int initialize, int priority) __asm__("FUN_0832fa00");

void staticInitE0832fa00(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0832fa00A, nameE0832fa00);
    if (int c = g)
        eventCreatorInit(&traceE0832fa00B, nameE0832fa00, creatorE0832fa00);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0832fa00B);
    if (int c = g)
        eventInfoFini(&traceE0832fa00A);
}

extern const CHBTraceInfo traceE0832feecA __asm__("d_09cd8d04");
extern const CHBTraceInfo traceE0832feecB __asm__("d_09cd8cf8");
extern const char nameE0832feec[] __asm__("s_09489b54");
extern char creatorE0832feec[] __asm__("FUN_0832feb4");
void staticInitE0832feec(int initialize, int priority) __asm__("FUN_0832feec");

void staticInitE0832feec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0832feecA, nameE0832feec);
    if (int c = g)
        eventCreatorInit(&traceE0832feecB, nameE0832feec, creatorE0832feec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0832feecB);
    if (int c = g)
        eventInfoFini(&traceE0832feecA);
}

extern const CHBTraceInfo traceE08330fe4A __asm__("d_09cd8d1c");
extern const CHBTraceInfo traceE08330fe4B __asm__("d_09cd8d10");
extern const char nameE08330fe4[] __asm__("s_09489c38");
extern char creatorE08330fe4[] __asm__("FUN_08330f6c");
void staticInitE08330fe4(int initialize, int priority) __asm__("FUN_08330fe4");

void staticInitE08330fe4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08330fe4A, nameE08330fe4);
    if (int c = g)
        eventCreatorInit(&traceE08330fe4B, nameE08330fe4, creatorE08330fe4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08330fe4B);
    if (int c = g)
        eventInfoFini(&traceE08330fe4A);
}

extern const CHBTraceInfo traceE08331848A __asm__("d_09cd8d2c");
extern const CHBTraceInfo traceE08331848B __asm__("d_09cd8d20");
extern const char nameE08331848[] __asm__("s_09489c98");
extern char creatorE08331848[] __asm__("FUN_08331810");
void staticInitE08331848(int initialize, int priority) __asm__("FUN_08331848");

void staticInitE08331848(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08331848A, nameE08331848);
    if (int c = g)
        eventCreatorInit(&traceE08331848B, nameE08331848, creatorE08331848);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08331848B);
    if (int c = g)
        eventInfoFini(&traceE08331848A);
}

extern const CHBTraceInfo traceE08c55be0A __asm__("d_09d0a764");
extern const CHBTraceInfo traceE08c55be0B __asm__("d_09d0a758");
extern const char nameE08c55be0[] __asm__("s_09801428");
extern char creatorE08c55be0[] __asm__("FUN_08c55b68");
void staticInitE08c55be0(int initialize, int priority) __asm__("FUN_08c55be0");

void staticInitE08c55be0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08c55be0A, nameE08c55be0);
    if (int c = g)
        eventCreatorInit(&traceE08c55be0B, nameE08c55be0, creatorE08c55be0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08c55be0B);
    if (int c = g)
        eventInfoFini(&traceE08c55be0A);
}

extern const CHBTraceInfo traceE08c55dd4A __asm__("d_09d0a774");
extern const CHBTraceInfo traceE08c55dd4B __asm__("d_09d0a768");
extern const char nameE08c55dd4[] __asm__("s_09801474");
extern char creatorE08c55dd4[] __asm__("FUN_08c55d9c");
void staticInitE08c55dd4(int initialize, int priority) __asm__("FUN_08c55dd4");

void staticInitE08c55dd4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08c55dd4A, nameE08c55dd4);
    if (int c = g)
        eventCreatorInit(&traceE08c55dd4B, nameE08c55dd4, creatorE08c55dd4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08c55dd4B);
    if (int c = g)
        eventInfoFini(&traceE08c55dd4A);
}

extern const CHBTraceInfo traceE08c74b9cA __asm__("d_09d0ad04");
extern const CHBTraceInfo traceE08c74b9cB __asm__("d_09d0acf8");
extern const char nameE08c74b9c[] __asm__("s_09806100");
extern char creatorE08c74b9c[] __asm__("FUN_08c74b24");
void staticInitE08c74b9c(int initialize, int priority) __asm__("FUN_08c74b9c");

void staticInitE08c74b9c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08c74b9cA, nameE08c74b9c);
    if (int c = g)
        eventCreatorInit(&traceE08c74b9cB, nameE08c74b9c, creatorE08c74b9c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08c74b9cB);
    if (int c = g)
        eventInfoFini(&traceE08c74b9cA);
}

extern const CHBTraceInfo traceE08c74d90A __asm__("d_09d0ad14");
extern const CHBTraceInfo traceE08c74d90B __asm__("d_09d0ad08");
extern const char nameE08c74d90[] __asm__("s_09806148");
extern char creatorE08c74d90[] __asm__("FUN_08c74d58");
void staticInitE08c74d90(int initialize, int priority) __asm__("FUN_08c74d90");

void staticInitE08c74d90(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08c74d90A, nameE08c74d90);
    if (int c = g)
        eventCreatorInit(&traceE08c74d90B, nameE08c74d90, creatorE08c74d90);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08c74d90B);
    if (int c = g)
        eventInfoFini(&traceE08c74d90A);
}

extern const CHBTraceInfo traceE08d228d4A __asm__("d_09d0d038");
extern const CHBTraceInfo traceE08d228d4B __asm__("d_09d0d02c");
extern const char nameE08d228d4[] __asm__("s_09832a38");
extern char creatorE08d228d4[] __asm__("FUN_08d2285c");
void staticInitE08d228d4(int initialize, int priority) __asm__("FUN_08d228d4");

void staticInitE08d228d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d228d4A, nameE08d228d4);
    if (int c = g)
        eventCreatorInit(&traceE08d228d4B, nameE08d228d4, creatorE08d228d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d228d4B);
    if (int c = g)
        eventInfoFini(&traceE08d228d4A);
}

extern const CHBTraceInfo traceE08d22c94A __asm__("d_09d0d048");
extern const CHBTraceInfo traceE08d22c94B __asm__("d_09d0d03c");
extern const char nameE08d22c94[] __asm__("s_09832a84");
extern char creatorE08d22c94[] __asm__("FUN_08d22c5c");
void staticInitE08d22c94(int initialize, int priority) __asm__("FUN_08d22c94");

void staticInitE08d22c94(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d22c94A, nameE08d22c94);
    if (int c = g)
        eventCreatorInit(&traceE08d22c94B, nameE08d22c94, creatorE08d22c94);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d22c94B);
    if (int c = g)
        eventInfoFini(&traceE08d22c94A);
}

extern const CHBTraceInfo traceE08d23760A __asm__("d_09d0d084");
extern const CHBTraceInfo traceE08d23760B __asm__("d_09d0d078");
extern const char nameE08d23760[] __asm__("s_09832ba8");
extern char creatorE08d23760[] __asm__("FUN_08d236e8");
void staticInitE08d23760(int initialize, int priority) __asm__("FUN_08d23760");

void staticInitE08d23760(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d23760A, nameE08d23760);
    if (int c = g)
        eventCreatorInit(&traceE08d23760B, nameE08d23760, creatorE08d23760);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d23760B);
    if (int c = g)
        eventInfoFini(&traceE08d23760A);
}

extern const CHBTraceInfo traceE08d23aa8A __asm__("d_09d0d094");
extern const CHBTraceInfo traceE08d23aa8B __asm__("d_09d0d088");
extern const char nameE08d23aa8[] __asm__("s_09832bf0");
extern char creatorE08d23aa8[] __asm__("FUN_08d23a70");
void staticInitE08d23aa8(int initialize, int priority) __asm__("FUN_08d23aa8");

void staticInitE08d23aa8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d23aa8A, nameE08d23aa8);
    if (int c = g)
        eventCreatorInit(&traceE08d23aa8B, nameE08d23aa8, creatorE08d23aa8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d23aa8B);
    if (int c = g)
        eventInfoFini(&traceE08d23aa8A);
}

extern const CHBTraceInfo traceE08d2556cA __asm__("d_09d0d0d4");
extern const CHBTraceInfo traceE08d2556cB __asm__("d_09d0d0c8");
extern const char nameE08d2556c[] __asm__("s_09832dc4");
extern char creatorE08d2556c[] __asm__("FUN_08d25470");
void staticInitE08d2556c(int initialize, int priority) __asm__("FUN_08d2556c");

void staticInitE08d2556c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d2556cA, nameE08d2556c);
    if (int c = g)
        eventCreatorInit(&traceE08d2556cB, nameE08d2556c, creatorE08d2556c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d2556cB);
    if (int c = g)
        eventInfoFini(&traceE08d2556cA);
}

extern const CHBTraceInfo traceE08d25b1cA __asm__("d_09d0d0e4");
extern const CHBTraceInfo traceE08d25b1cB __asm__("d_09d0d0d8");
extern const char nameE08d25b1c[] __asm__("s_09832e08");
extern char creatorE08d25b1c[] __asm__("FUN_08d25ae4");
void staticInitE08d25b1c(int initialize, int priority) __asm__("FUN_08d25b1c");

void staticInitE08d25b1c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d25b1cA, nameE08d25b1c);
    if (int c = g)
        eventCreatorInit(&traceE08d25b1cB, nameE08d25b1c, creatorE08d25b1c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d25b1cB);
    if (int c = g)
        eventInfoFini(&traceE08d25b1cA);
}

extern const CHBTraceInfo traceE08d2683cA __asm__("d_09d0d120");
extern const CHBTraceInfo traceE08d2683cB __asm__("d_09d0d114");
extern const char nameE08d2683c[] __asm__("s_09832f28");
extern char creatorE08d2683c[] __asm__("FUN_08d267c4");
void staticInitE08d2683c(int initialize, int priority) __asm__("FUN_08d2683c");

void staticInitE08d2683c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d2683cA, nameE08d2683c);
    if (int c = g)
        eventCreatorInit(&traceE08d2683cB, nameE08d2683c, creatorE08d2683c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d2683cB);
    if (int c = g)
        eventInfoFini(&traceE08d2683cA);
}

extern const CHBTraceInfo traceE08d26d18A __asm__("d_09d0d130");
extern const CHBTraceInfo traceE08d26d18B __asm__("d_09d0d124");
extern const char nameE08d26d18[] __asm__("s_09832f6c");
extern char creatorE08d26d18[] __asm__("FUN_08d26ce0");
void staticInitE08d26d18(int initialize, int priority) __asm__("FUN_08d26d18");

void staticInitE08d26d18(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d26d18A, nameE08d26d18);
    if (int c = g)
        eventCreatorInit(&traceE08d26d18B, nameE08d26d18, creatorE08d26d18);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d26d18B);
    if (int c = g)
        eventInfoFini(&traceE08d26d18A);
}

extern const CHBTraceInfo traceE08d27c60A __asm__("d_09d0d16c");
extern const CHBTraceInfo traceE08d27c60B __asm__("d_09d0d160");
extern const char nameE08d27c60[] __asm__("s_098330c0");
extern char creatorE08d27c60[] __asm__("FUN_08d27b2c");
void staticInitE08d27c60(int initialize, int priority) __asm__("FUN_08d27c60");

void staticInitE08d27c60(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d27c60A, nameE08d27c60);
    if (int c = g)
        eventCreatorInit(&traceE08d27c60B, nameE08d27c60, creatorE08d27c60);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d27c60B);
    if (int c = g)
        eventInfoFini(&traceE08d27c60A);
}

extern const CHBTraceInfo traceE08d280e0A __asm__("d_09d0d17c");
extern const CHBTraceInfo traceE08d280e0B __asm__("d_09d0d170");
extern const char nameE08d280e0[] __asm__("s_09833104");
extern char creatorE08d280e0[] __asm__("FUN_08d280a8");
void staticInitE08d280e0(int initialize, int priority) __asm__("FUN_08d280e0");

void staticInitE08d280e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d280e0A, nameE08d280e0);
    if (int c = g)
        eventCreatorInit(&traceE08d280e0B, nameE08d280e0, creatorE08d280e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d280e0B);
    if (int c = g)
        eventInfoFini(&traceE08d280e0A);
}

extern const CHBTraceInfo traceE08d2e1dcA __asm__("d_09d0d1bc");
extern const CHBTraceInfo traceE08d2e1dcB __asm__("d_09d0d1b0");
extern const char nameE08d2e1dc[] __asm__("s_0983352c");
extern char creatorE08d2e1dc[] __asm__("FUN_08d2df0c");
void staticInitE08d2e1dc(int initialize, int priority) __asm__("FUN_08d2e1dc");

void staticInitE08d2e1dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d2e1dcA, nameE08d2e1dc);
    if (int c = g)
        eventCreatorInit(&traceE08d2e1dcB, nameE08d2e1dc, creatorE08d2e1dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d2e1dcB);
    if (int c = g)
        eventInfoFini(&traceE08d2e1dcA);
}

extern const CHBTraceInfo traceE08d2f770A __asm__("d_09d0d1cc");
extern const CHBTraceInfo traceE08d2f770B __asm__("d_09d0d1c0");
extern const char nameE08d2f770[] __asm__("s_09833584");
extern char creatorE08d2f770[] __asm__("FUN_08d2f738");
void staticInitE08d2f770(int initialize, int priority) __asm__("FUN_08d2f770");

void staticInitE08d2f770(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08d2f770A, nameE08d2f770);
    if (int c = g)
        eventCreatorInit(&traceE08d2f770B, nameE08d2f770, creatorE08d2f770);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08d2f770B);
    if (int c = g)
        eventInfoFini(&traceE08d2f770A);
}

extern const CHBTraceInfo traceE08dce128A __asm__("d_09d0fae4");
extern const CHBTraceInfo traceE08dce128B __asm__("d_09d0fad8");
extern const char nameE08dce128[] __asm__("s_09851d68");
extern char creatorE08dce128[] __asm__("FUN_08dce098");
void staticInitE08dce128(int initialize, int priority) __asm__("FUN_08dce128");

void staticInitE08dce128(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08dce128A, nameE08dce128);
    if (int c = g)
        eventCreatorInit(&traceE08dce128B, nameE08dce128, creatorE08dce128);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08dce128B);
    if (int c = g)
        eventInfoFini(&traceE08dce128A);
}

extern const CHBTraceInfo traceE08dce478A __asm__("d_09d0faf4");
extern const CHBTraceInfo traceE08dce478B __asm__("d_09d0fae8");
extern const char nameE08dce478[] __asm__("s_09851db0");
extern char creatorE08dce478[] __asm__("FUN_08dce440");
void staticInitE08dce478(int initialize, int priority) __asm__("FUN_08dce478");

void staticInitE08dce478(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08dce478A, nameE08dce478);
    if (int c = g)
        eventCreatorInit(&traceE08dce478B, nameE08dce478, creatorE08dce478);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08dce478B);
    if (int c = g)
        eventInfoFini(&traceE08dce478A);
}

extern const CHBTraceInfo traceE08dd1478A __asm__("d_09d0fb34");
extern const CHBTraceInfo traceE08dd1478B __asm__("d_09d0fb28");
extern const char nameE08dd1478[] __asm__("s_09852094");
extern char creatorE08dd1478[] __asm__("FUN_08dd1440");
void staticInitE08dd1478(int initialize, int priority) __asm__("FUN_08dd1478");

void staticInitE08dd1478(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08dd1478A, nameE08dd1478);
    if (int c = g)
        eventCreatorInit(&traceE08dd1478B, nameE08dd1478, creatorE08dd1478);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08dd1478B);
    if (int c = g)
        eventInfoFini(&traceE08dd1478A);
}

extern const CHBTraceInfo traceE08dd1f14A __asm__("d_09d0fb44");
extern const CHBTraceInfo traceE08dd1f14B __asm__("d_09d0fb38");
extern const char nameE08dd1f14[] __asm__("s_098520ec");
extern char creatorE08dd1f14[] __asm__("FUN_08dd1edc");
void staticInitE08dd1f14(int initialize, int priority) __asm__("FUN_08dd1f14");

void staticInitE08dd1f14(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08dd1f14A, nameE08dd1f14);
    if (int c = g)
        eventCreatorInit(&traceE08dd1f14B, nameE08dd1f14, creatorE08dd1f14);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08dd1f14B);
    if (int c = g)
        eventInfoFini(&traceE08dd1f14A);
}

extern const CHBTraceInfo traceE08dd4610A __asm__("d_09d0fbb0");
extern const CHBTraceInfo traceE08dd4610B __asm__("d_09d0fba4");
extern const char nameE08dd4610[] __asm__("s_098524a4");
extern char creatorE08dd4610[] __asm__("FUN_08dd4598");
void staticInitE08dd4610(int initialize, int priority) __asm__("FUN_08dd4610");

void staticInitE08dd4610(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08dd4610A, nameE08dd4610);
    if (int c = g)
        eventCreatorInit(&traceE08dd4610B, nameE08dd4610, creatorE08dd4610);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08dd4610B);
    if (int c = g)
        eventInfoFini(&traceE08dd4610A);
}

extern const CHBTraceInfo traceE08dd4804A __asm__("d_09d0fbc0");
extern const CHBTraceInfo traceE08dd4804B __asm__("d_09d0fbb4");
extern const char nameE08dd4804[] __asm__("s_098524f0");
extern char creatorE08dd4804[] __asm__("FUN_08dd47cc");
void staticInitE08dd4804(int initialize, int priority) __asm__("FUN_08dd4804");

void staticInitE08dd4804(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08dd4804A, nameE08dd4804);
    if (int c = g)
        eventCreatorInit(&traceE08dd4804B, nameE08dd4804, creatorE08dd4804);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08dd4804B);
    if (int c = g)
        eventInfoFini(&traceE08dd4804A);
}

extern const CHBTraceInfo traceE08de8be4A __asm__("d_09d1006c");
extern const CHBTraceInfo traceE08de8be4B __asm__("d_09d10060");
extern const char nameE08de8be4[] __asm__("s_09858f70");
extern char creatorE08de8be4[] __asm__("FUN_08de8b6c");
void staticInitE08de8be4(int initialize, int priority) __asm__("FUN_08de8be4");

void staticInitE08de8be4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08de8be4A, nameE08de8be4);
    if (int c = g)
        eventCreatorInit(&traceE08de8be4B, nameE08de8be4, creatorE08de8be4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08de8be4B);
    if (int c = g)
        eventInfoFini(&traceE08de8be4A);
}

extern const CHBTraceInfo traceE08de8fb0A __asm__("d_09d1007c");
extern const CHBTraceInfo traceE08de8fb0B __asm__("d_09d10070");
extern const char nameE08de8fb0[] __asm__("s_09858fb8");
extern char creatorE08de8fb0[] __asm__("FUN_08de8f78");
void staticInitE08de8fb0(int initialize, int priority) __asm__("FUN_08de8fb0");

void staticInitE08de8fb0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08de8fb0A, nameE08de8fb0);
    if (int c = g)
        eventCreatorInit(&traceE08de8fb0B, nameE08de8fb0, creatorE08de8fb0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08de8fb0B);
    if (int c = g)
        eventInfoFini(&traceE08de8fb0A);
}

extern const CHBTraceInfo traceE08deb130A __asm__("d_09d100bc");
extern const CHBTraceInfo traceE08deb130B __asm__("d_09d100b0");
extern const char nameE08deb130[] __asm__("s_0985920c");
extern char creatorE08deb130[] __asm__("FUN_08deb0b8");
void staticInitE08deb130(int initialize, int priority) __asm__("FUN_08deb130");

void staticInitE08deb130(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08deb130A, nameE08deb130);
    if (int c = g)
        eventCreatorInit(&traceE08deb130B, nameE08deb130, creatorE08deb130);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08deb130B);
    if (int c = g)
        eventInfoFini(&traceE08deb130A);
}

extern const CHBTraceInfo traceE08deb530A __asm__("d_09d100cc");
extern const CHBTraceInfo traceE08deb530B __asm__("d_09d100c0");
extern const char nameE08deb530[] __asm__("s_0985925c");
extern char creatorE08deb530[] __asm__("FUN_08deb4f8");
void staticInitE08deb530(int initialize, int priority) __asm__("FUN_08deb530");

void staticInitE08deb530(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08deb530A, nameE08deb530);
    if (int c = g)
        eventCreatorInit(&traceE08deb530B, nameE08deb530, creatorE08deb530);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08deb530B);
    if (int c = g)
        eventInfoFini(&traceE08deb530A);
}

extern const CHBTraceInfo traceE08ded6e0A __asm__("d_09d1010c");
extern const CHBTraceInfo traceE08ded6e0B __asm__("d_09d10100");
extern const char nameE08ded6e0[] __asm__("s_09859428");
extern char creatorE08ded6e0[] __asm__("FUN_08ded668");
void staticInitE08ded6e0(int initialize, int priority) __asm__("FUN_08ded6e0");

void staticInitE08ded6e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08ded6e0A, nameE08ded6e0);
    if (int c = g)
        eventCreatorInit(&traceE08ded6e0B, nameE08ded6e0, creatorE08ded6e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08ded6e0B);
    if (int c = g)
        eventInfoFini(&traceE08ded6e0A);
}

extern const CHBTraceInfo traceE08deda6cA __asm__("d_09d1011c");
extern const CHBTraceInfo traceE08deda6cB __asm__("d_09d10110");
extern const char nameE08deda6c[] __asm__("s_09859494");
extern char creatorE08deda6c[] __asm__("FUN_08deda34");
void staticInitE08deda6c(int initialize, int priority) __asm__("FUN_08deda6c");

void staticInitE08deda6c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08deda6cA, nameE08deda6c);
    if (int c = g)
        eventCreatorInit(&traceE08deda6cB, nameE08deda6c, creatorE08deda6c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08deda6cB);
    if (int c = g)
        eventInfoFini(&traceE08deda6cA);
}

extern const CHBTraceInfo traceE08dee890A __asm__("d_09d10134");
extern const CHBTraceInfo traceE08dee890B __asm__("d_09d10128");
extern const char nameE08dee890[] __asm__("s_09859568");
extern char creatorE08dee890[] __asm__("FUN_08dee818");
void staticInitE08dee890(int initialize, int priority) __asm__("FUN_08dee890");

void staticInitE08dee890(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08dee890A, nameE08dee890);
    if (int c = g)
        eventCreatorInit(&traceE08dee890B, nameE08dee890, creatorE08dee890);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08dee890B);
    if (int c = g)
        eventInfoFini(&traceE08dee890A);
}

extern const CHBTraceInfo traceE08deeb58A __asm__("d_09d10144");
extern const CHBTraceInfo traceE08deeb58B __asm__("d_09d10138");
extern const char nameE08deeb58[] __asm__("s_098595c0");
extern char creatorE08deeb58[] __asm__("FUN_08deeb20");
void staticInitE08deeb58(int initialize, int priority) __asm__("FUN_08deeb58");

void staticInitE08deeb58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08deeb58A, nameE08deeb58);
    if (int c = g)
        eventCreatorInit(&traceE08deeb58B, nameE08deeb58, creatorE08deeb58);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08deeb58B);
    if (int c = g)
        eventInfoFini(&traceE08deeb58A);
}

extern const CHBTraceInfo traceE08def6e4A __asm__("d_09d10180");
extern const CHBTraceInfo traceE08def6e4B __asm__("d_09d10174");
extern const char nameE08def6e4[] __asm__("s_09859730");
extern char creatorE08def6e4[] __asm__("FUN_08def66c");
void staticInitE08def6e4(int initialize, int priority) __asm__("FUN_08def6e4");

void staticInitE08def6e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08def6e4A, nameE08def6e4);
    if (int c = g)
        eventCreatorInit(&traceE08def6e4B, nameE08def6e4, creatorE08def6e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08def6e4B);
    if (int c = g)
        eventInfoFini(&traceE08def6e4A);
}

extern const CHBTraceInfo traceE08def9fcA __asm__("d_09d10190");
extern const CHBTraceInfo traceE08def9fcB __asm__("d_09d10184");
extern const char nameE08def9fc[] __asm__("s_0985978c");
extern char creatorE08def9fc[] __asm__("FUN_08def9c4");
void staticInitE08def9fc(int initialize, int priority) __asm__("FUN_08def9fc");

void staticInitE08def9fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08def9fcA, nameE08def9fc);
    if (int c = g)
        eventCreatorInit(&traceE08def9fcB, nameE08def9fc, creatorE08def9fc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08def9fcB);
    if (int c = g)
        eventInfoFini(&traceE08def9fcA);
}

extern const CHBTraceInfo traceE08df2980A __asm__("d_09d10304");
extern const CHBTraceInfo traceE08df2980B __asm__("d_09d102f8");
extern const char nameE08df2980[] __asm__("s_0985a814");
extern char creatorE08df2980[] __asm__("FUN_08df2908");
void staticInitE08df2980(int initialize, int priority) __asm__("FUN_08df2980");

void staticInitE08df2980(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08df2980A, nameE08df2980);
    if (int c = g)
        eventCreatorInit(&traceE08df2980B, nameE08df2980, creatorE08df2980);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08df2980B);
    if (int c = g)
        eventInfoFini(&traceE08df2980A);
}

extern const CHBTraceInfo traceE08df2b74A __asm__("d_09d10314");
extern const CHBTraceInfo traceE08df2b74B __asm__("d_09d10308");
extern const char nameE08df2b74[] __asm__("s_0985a860");
extern char creatorE08df2b74[] __asm__("FUN_08df2b3c");
void staticInitE08df2b74(int initialize, int priority) __asm__("FUN_08df2b74");

void staticInitE08df2b74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08df2b74A, nameE08df2b74);
    if (int c = g)
        eventCreatorInit(&traceE08df2b74B, nameE08df2b74, creatorE08df2b74);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08df2b74B);
    if (int c = g)
        eventInfoFini(&traceE08df2b74A);
}

extern const CHBTraceInfo traceE08e45be4A __asm__("d_09d11208");
extern const CHBTraceInfo traceE08e45be4B __asm__("d_09d111fc");
extern const char nameE08e45be4[] __asm__("s_0986bda0");
extern char creatorE08e45be4[] __asm__("FUN_08e45b6c");
void staticInitE08e45be4(int initialize, int priority) __asm__("FUN_08e45be4");

void staticInitE08e45be4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08e45be4A, nameE08e45be4);
    if (int c = g)
        eventCreatorInit(&traceE08e45be4B, nameE08e45be4, creatorE08e45be4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08e45be4B);
    if (int c = g)
        eventInfoFini(&traceE08e45be4A);
}

extern const CHBTraceInfo traceE08e45dfcA __asm__("d_09d11218");
extern const CHBTraceInfo traceE08e45dfcB __asm__("d_09d1120c");
extern const char nameE08e45dfc[] __asm__("s_0986bdf4");
extern char creatorE08e45dfc[] __asm__("FUN_08e45dc4");
void staticInitE08e45dfc(int initialize, int priority) __asm__("FUN_08e45dfc");

void staticInitE08e45dfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08e45dfcA, nameE08e45dfc);
    if (int c = g)
        eventCreatorInit(&traceE08e45dfcB, nameE08e45dfc, creatorE08e45dfc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08e45dfcB);
    if (int c = g)
        eventInfoFini(&traceE08e45dfcA);
}

extern const CHBTraceInfo traceE08e4caa0A __asm__("d_09d112e8");
extern const CHBTraceInfo traceE08e4caa0B __asm__("d_09d112dc");
extern const char nameE08e4caa0[] __asm__("s_0986c9b4");
extern char creatorE08e4caa0[] __asm__("FUN_08e4ca68");
void staticInitE08e4caa0(int initialize, int priority) __asm__("FUN_08e4caa0");

void staticInitE08e4caa0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08e4caa0A, nameE08e4caa0);
    if (int c = g)
        eventCreatorInit(&traceE08e4caa0B, nameE08e4caa0, creatorE08e4caa0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08e4caa0B);
    if (int c = g)
        eventInfoFini(&traceE08e4caa0A);
}

extern const CHBTraceInfo traceE08e4ce78A __asm__("d_09d112f8");
extern const CHBTraceInfo traceE08e4ce78B __asm__("d_09d112ec");
extern const char nameE08e4ce78[] __asm__("s_0986ca0c");
extern char creatorE08e4ce78[] __asm__("FUN_08e4ce40");
void staticInitE08e4ce78(int initialize, int priority) __asm__("FUN_08e4ce78");

void staticInitE08e4ce78(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08e4ce78A, nameE08e4ce78);
    if (int c = g)
        eventCreatorInit(&traceE08e4ce78B, nameE08e4ce78, creatorE08e4ce78);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08e4ce78B);
    if (int c = g)
        eventInfoFini(&traceE08e4ce78A);
}

extern const CHBTraceInfo traceE08e4e108A __asm__("d_09d11338");
extern const CHBTraceInfo traceE08e4e108B __asm__("d_09d1132c");
extern const char nameE08e4e108[] __asm__("s_0986cb94");
extern char creatorE08e4e108[] __asm__("FUN_08e4e090");
void staticInitE08e4e108(int initialize, int priority) __asm__("FUN_08e4e108");

void staticInitE08e4e108(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08e4e108A, nameE08e4e108);
    if (int c = g)
        eventCreatorInit(&traceE08e4e108B, nameE08e4e108, creatorE08e4e108);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08e4e108B);
    if (int c = g)
        eventInfoFini(&traceE08e4e108A);
}

extern const CHBTraceInfo traceE08e4e3b8A __asm__("d_09d11348");
extern const CHBTraceInfo traceE08e4e3b8B __asm__("d_09d1133c");
extern const char nameE08e4e3b8[] __asm__("s_0986cbdc");
extern char creatorE08e4e3b8[] __asm__("FUN_08e4e380");
void staticInitE08e4e3b8(int initialize, int priority) __asm__("FUN_08e4e3b8");

void staticInitE08e4e3b8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08e4e3b8A, nameE08e4e3b8);
    if (int c = g)
        eventCreatorInit(&traceE08e4e3b8B, nameE08e4e3b8, creatorE08e4e3b8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08e4e3b8B);
    if (int c = g)
        eventInfoFini(&traceE08e4e3b8A);
}

extern const CHBTraceInfo traceE08f6b78cA __asm__("d_09d769fc");
extern const CHBTraceInfo traceE08f6b78cB __asm__("d_09d769f0");
extern const char nameE08f6b78c[] __asm__("s_09931134");
extern char creatorE08f6b78c[] __asm__("FUN_08f6b714");
void staticInitE08f6b78c(int initialize, int priority) __asm__("FUN_08f6b78c");

void staticInitE08f6b78c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08f6b78cA, nameE08f6b78c);
    if (int c = g)
        eventCreatorInit(&traceE08f6b78cB, nameE08f6b78c, creatorE08f6b78c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08f6b78cB);
    if (int c = g)
        eventInfoFini(&traceE08f6b78cA);
}

extern const CHBTraceInfo traceE08f6c33cA __asm__("d_09d76a0c");
extern const CHBTraceInfo traceE08f6c33cB __asm__("d_09d76a00");
extern const char nameE08f6c33c[] __asm__("s_09931178");
extern char creatorE08f6c33c[] __asm__("FUN_08f6c304");
void staticInitE08f6c33c(int initialize, int priority) __asm__("FUN_08f6c33c");

void staticInitE08f6c33c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08f6c33cA, nameE08f6c33c);
    if (int c = g)
        eventCreatorInit(&traceE08f6c33cB, nameE08f6c33c, creatorE08f6c33c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08f6c33cB);
    if (int c = g)
        eventInfoFini(&traceE08f6c33cA);
}

extern const CHBTraceInfo traceE08fb4d7cA __asm__("d_09d78220");
extern const CHBTraceInfo traceE08fb4d7cB __asm__("d_09d78214");
extern const char nameE08fb4d7c[] __asm__("s_09952010");
extern char creatorE08fb4d7c[] __asm__("FUN_08fb4abc");
void staticInitE08fb4d7c(int initialize, int priority) __asm__("FUN_08fb4d7c");

void staticInitE08fb4d7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08fb4d7cA, nameE08fb4d7c);
    if (int c = g)
        eventCreatorInit(&traceE08fb4d7cB, nameE08fb4d7c, creatorE08fb4d7c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08fb4d7cB);
    if (int c = g)
        eventInfoFini(&traceE08fb4d7cA);
}

extern const CHBTraceInfo traceE08fb54f8A __asm__("d_09d78230");
extern const CHBTraceInfo traceE08fb54f8B __asm__("d_09d78224");
extern const char nameE08fb54f8[] __asm__("s_09952058");
extern char creatorE08fb54f8[] __asm__("FUN_08fb54c0");
void staticInitE08fb54f8(int initialize, int priority) __asm__("FUN_08fb54f8");

void staticInitE08fb54f8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08fb54f8A, nameE08fb54f8);
    if (int c = g)
        eventCreatorInit(&traceE08fb54f8B, nameE08fb54f8, creatorE08fb54f8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08fb54f8B);
    if (int c = g)
        eventInfoFini(&traceE08fb54f8A);
}

extern const CHBTraceInfo traceE08fb6bf4A __asm__("d_09d78270");
extern const CHBTraceInfo traceE08fb6bf4B __asm__("d_09d78264");
extern const char nameE08fb6bf4[] __asm__("s_099521d8");
extern char creatorE08fb6bf4[] __asm__("FUN_08fb6b7c");
void staticInitE08fb6bf4(int initialize, int priority) __asm__("FUN_08fb6bf4");

void staticInitE08fb6bf4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08fb6bf4A, nameE08fb6bf4);
    if (int c = g)
        eventCreatorInit(&traceE08fb6bf4B, nameE08fb6bf4, creatorE08fb6bf4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08fb6bf4B);
    if (int c = g)
        eventInfoFini(&traceE08fb6bf4A);
}

extern const CHBTraceInfo traceE08fb6f20A __asm__("d_09d78280");
extern const CHBTraceInfo traceE08fb6f20B __asm__("d_09d78274");
extern const char nameE08fb6f20[] __asm__("s_09952220");
extern char creatorE08fb6f20[] __asm__("FUN_08fb6ee8");
void staticInitE08fb6f20(int initialize, int priority) __asm__("FUN_08fb6f20");

void staticInitE08fb6f20(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08fb6f20A, nameE08fb6f20);
    if (int c = g)
        eventCreatorInit(&traceE08fb6f20B, nameE08fb6f20, creatorE08fb6f20);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08fb6f20B);
    if (int c = g)
        eventInfoFini(&traceE08fb6f20A);
}

extern const CHBTraceInfo traceE08fbaba4A __asm__("d_09d782ec");
extern const CHBTraceInfo traceE08fbaba4B __asm__("d_09d782e0");
extern const char nameE08fbaba4[] __asm__("s_09952770");
extern char creatorE08fbaba4[] __asm__("FUN_08fbaac0");
void staticInitE08fbaba4(int initialize, int priority) __asm__("FUN_08fbaba4");

void staticInitE08fbaba4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08fbaba4A, nameE08fbaba4);
    if (int c = g)
        eventCreatorInit(&traceE08fbaba4B, nameE08fbaba4, creatorE08fbaba4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08fbaba4B);
    if (int c = g)
        eventInfoFini(&traceE08fbaba4A);
}

extern const CHBTraceInfo traceE08fbadbcA __asm__("d_09d782fc");
extern const CHBTraceInfo traceE08fbadbcB __asm__("d_09d782f0");
extern const char nameE08fbadbc[] __asm__("s_099527c0");
extern char creatorE08fbadbc[] __asm__("FUN_08fbad84");
void staticInitE08fbadbc(int initialize, int priority) __asm__("FUN_08fbadbc");

void staticInitE08fbadbc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08fbadbcA, nameE08fbadbc);
    if (int c = g)
        eventCreatorInit(&traceE08fbadbcB, nameE08fbadbc, creatorE08fbadbc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08fbadbcB);
    if (int c = g)
        eventInfoFini(&traceE08fbadbcA);
}

extern const CHBTraceInfo traceE0902afbcA __asm__("d_09d7d724");
extern const CHBTraceInfo traceE0902afbcB __asm__("d_09d7d718");
extern const char nameE0902afbc[] __asm__("s_0997c7dc");
extern char creatorE0902afbc[] __asm__("FUN_0902af44");
void staticInitE0902afbc(int initialize, int priority) __asm__("FUN_0902afbc");

void staticInitE0902afbc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0902afbcA, nameE0902afbc);
    if (int c = g)
        eventCreatorInit(&traceE0902afbcB, nameE0902afbc, creatorE0902afbc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0902afbcB);
    if (int c = g)
        eventInfoFini(&traceE0902afbcA);
}

extern const CHBTraceInfo traceE0902b3dcA __asm__("d_09d7d734");
extern const CHBTraceInfo traceE0902b3dcB __asm__("d_09d7d728");
extern const char nameE0902b3dc[] __asm__("s_0997c848");
extern char creatorE0902b3dc[] __asm__("FUN_0902b3a4");
void staticInitE0902b3dc(int initialize, int priority) __asm__("FUN_0902b3dc");

void staticInitE0902b3dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0902b3dcA, nameE0902b3dc);
    if (int c = g)
        eventCreatorInit(&traceE0902b3dcB, nameE0902b3dc, creatorE0902b3dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0902b3dcB);
    if (int c = g)
        eventInfoFini(&traceE0902b3dcA);
}

extern const CHBTraceInfo traceE0902d3b4A __asm__("d_09d7d774");
extern const CHBTraceInfo traceE0902d3b4B __asm__("d_09d7d768");
extern const char nameE0902d3b4[] __asm__("s_0997caf0");
extern char creatorE0902d3b4[] __asm__("FUN_0902d33c");
void staticInitE0902d3b4(int initialize, int priority) __asm__("FUN_0902d3b4");

void staticInitE0902d3b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0902d3b4A, nameE0902d3b4);
    if (int c = g)
        eventCreatorInit(&traceE0902d3b4B, nameE0902d3b4, creatorE0902d3b4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0902d3b4B);
    if (int c = g)
        eventInfoFini(&traceE0902d3b4A);
}

extern const CHBTraceInfo traceE0902d950A __asm__("d_09d7d784");
extern const CHBTraceInfo traceE0902d950B __asm__("d_09d7d778");
extern const char nameE0902d950[] __asm__("s_0997cb5c");
extern char creatorE0902d950[] __asm__("FUN_0902d918");
void staticInitE0902d950(int initialize, int priority) __asm__("FUN_0902d950");

void staticInitE0902d950(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0902d950A, nameE0902d950);
    if (int c = g)
        eventCreatorInit(&traceE0902d950B, nameE0902d950, creatorE0902d950);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0902d950B);
    if (int c = g)
        eventInfoFini(&traceE0902d950A);
}

extern const CHBTraceInfo traceE0902e688A __asm__("d_09d7d7c4");
extern const CHBTraceInfo traceE0902e688B __asm__("d_09d7d7b8");
extern const char nameE0902e688[] __asm__("s_0997cce0");
extern char creatorE0902e688[] __asm__("FUN_0902e610");
void staticInitE0902e688(int initialize, int priority) __asm__("FUN_0902e688");

void staticInitE0902e688(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0902e688A, nameE0902e688);
    if (int c = g)
        eventCreatorInit(&traceE0902e688B, nameE0902e688, creatorE0902e688);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0902e688B);
    if (int c = g)
        eventInfoFini(&traceE0902e688A);
}

extern const CHBTraceInfo traceE0902ea0cA __asm__("d_09d7d7d4");
extern const CHBTraceInfo traceE0902ea0cB __asm__("d_09d7d7c8");
extern const char nameE0902ea0c[] __asm__("s_0997cd58");
extern char creatorE0902ea0c[] __asm__("FUN_0902e9d4");
void staticInitE0902ea0c(int initialize, int priority) __asm__("FUN_0902ea0c");

void staticInitE0902ea0c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0902ea0cA, nameE0902ea0c);
    if (int c = g)
        eventCreatorInit(&traceE0902ea0cB, nameE0902ea0c, creatorE0902ea0c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0902ea0cB);
    if (int c = g)
        eventInfoFini(&traceE0902ea0cA);
}

extern const CHBTraceInfo traceE0902f750A __asm__("d_09d7d814");
extern const CHBTraceInfo traceE0902f750B __asm__("d_09d7d808");
extern const char nameE0902f750[] __asm__("s_0997cee4");
extern char creatorE0902f750[] __asm__("FUN_0902f6d8");
void staticInitE0902f750(int initialize, int priority) __asm__("FUN_0902f750");

void staticInitE0902f750(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0902f750A, nameE0902f750);
    if (int c = g)
        eventCreatorInit(&traceE0902f750B, nameE0902f750, creatorE0902f750);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0902f750B);
    if (int c = g)
        eventInfoFini(&traceE0902f750A);
}

extern const CHBTraceInfo traceE0902fb08A __asm__("d_09d7d824");
extern const CHBTraceInfo traceE0902fb08B __asm__("d_09d7d818");
extern const char nameE0902fb08[] __asm__("s_0997cf38");
extern char creatorE0902fb08[] __asm__("FUN_0902fad0");
void staticInitE0902fb08(int initialize, int priority) __asm__("FUN_0902fb08");

void staticInitE0902fb08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0902fb08A, nameE0902fb08);
    if (int c = g)
        eventCreatorInit(&traceE0902fb08B, nameE0902fb08, creatorE0902fb08);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0902fb08B);
    if (int c = g)
        eventInfoFini(&traceE0902fb08A);
}

extern const CHBTraceInfo traceE09032170A __asm__("d_09d7d890");
extern const CHBTraceInfo traceE09032170B __asm__("d_09d7d884");
extern const char nameE09032170[] __asm__("s_0997d350");
extern char creatorE09032170[] __asm__("FUN_090320f8");
void staticInitE09032170(int initialize, int priority) __asm__("FUN_09032170");

void staticInitE09032170(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09032170A, nameE09032170);
    if (int c = g)
        eventCreatorInit(&traceE09032170B, nameE09032170, creatorE09032170);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09032170B);
    if (int c = g)
        eventInfoFini(&traceE09032170A);
}

extern const CHBTraceInfo traceE09032388A __asm__("d_09d7d8a0");
extern const CHBTraceInfo traceE09032388B __asm__("d_09d7d894");
extern const char nameE09032388[] __asm__("s_0997d3ac");
extern char creatorE09032388[] __asm__("FUN_09032350");
void staticInitE09032388(int initialize, int priority) __asm__("FUN_09032388");

void staticInitE09032388(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09032388A, nameE09032388);
    if (int c = g)
        eventCreatorInit(&traceE09032388B, nameE09032388, creatorE09032388);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09032388B);
    if (int c = g)
        eventInfoFini(&traceE09032388A);
}

extern const CHBTraceInfo traceE091d09f0A __asm__("d_09d815ec");
extern const CHBTraceInfo traceE091d09f0B __asm__("d_09d815e0");
extern const char nameE091d09f0[] __asm__("s_099dbc88");
extern char creatorE091d09f0[] __asm__("FUN_091d0978");
void staticInitE091d09f0(int initialize, int priority) __asm__("FUN_091d09f0");

void staticInitE091d09f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091d09f0A, nameE091d09f0);
    if (int c = g)
        eventCreatorInit(&traceE091d09f0B, nameE091d09f0, creatorE091d09f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091d09f0B);
    if (int c = g)
        eventInfoFini(&traceE091d09f0A);
}

extern const CHBTraceInfo traceE091d0d00A __asm__("d_09d815fc");
extern const CHBTraceInfo traceE091d0d00B __asm__("d_09d815f0");
extern const char nameE091d0d00[] __asm__("s_099dbcd0");
extern char creatorE091d0d00[] __asm__("FUN_091d0cc8");
void staticInitE091d0d00(int initialize, int priority) __asm__("FUN_091d0d00");

void staticInitE091d0d00(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091d0d00A, nameE091d0d00);
    if (int c = g)
        eventCreatorInit(&traceE091d0d00B, nameE091d0d00, creatorE091d0d00);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091d0d00B);
    if (int c = g)
        eventInfoFini(&traceE091d0d00A);
}

extern const CHBTraceInfo traceE091d2410A __asm__("d_09d8163c");
extern const CHBTraceInfo traceE091d2410B __asm__("d_09d81630");
extern const char nameE091d2410[] __asm__("s_099dbebc");
extern char creatorE091d2410[] __asm__("FUN_091d2308");
void staticInitE091d2410(int initialize, int priority) __asm__("FUN_091d2410");

void staticInitE091d2410(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091d2410A, nameE091d2410);
    if (int c = g)
        eventCreatorInit(&traceE091d2410B, nameE091d2410, creatorE091d2410);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091d2410B);
    if (int c = g)
        eventInfoFini(&traceE091d2410A);
}

extern const CHBTraceInfo traceE091d2628A __asm__("d_09d8164c");
extern const CHBTraceInfo traceE091d2628B __asm__("d_09d81640");
extern const char nameE091d2628[] __asm__("s_099dbf04");
extern char creatorE091d2628[] __asm__("FUN_091d25f0");
void staticInitE091d2628(int initialize, int priority) __asm__("FUN_091d2628");

void staticInitE091d2628(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091d2628A, nameE091d2628);
    if (int c = g)
        eventCreatorInit(&traceE091d2628B, nameE091d2628, creatorE091d2628);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091d2628B);
    if (int c = g)
        eventInfoFini(&traceE091d2628A);
}

extern const CHBTraceInfo traceE091d36b0A __asm__("d_09d8168c");
extern const CHBTraceInfo traceE091d36b0B __asm__("d_09d81680");
extern const char nameE091d36b0[] __asm__("s_099dc094");
extern char creatorE091d36b0[] __asm__("FUN_091d3638");
void staticInitE091d36b0(int initialize, int priority) __asm__("FUN_091d36b0");

void staticInitE091d36b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091d36b0A, nameE091d36b0);
    if (int c = g)
        eventCreatorInit(&traceE091d36b0B, nameE091d36b0, creatorE091d36b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091d36b0B);
    if (int c = g)
        eventInfoFini(&traceE091d36b0A);
}

extern const CHBTraceInfo traceE091d3960A __asm__("d_09d8169c");
extern const CHBTraceInfo traceE091d3960B __asm__("d_09d81690");
extern const char nameE091d3960[] __asm__("s_099dc0e4");
extern char creatorE091d3960[] __asm__("FUN_091d3928");
void staticInitE091d3960(int initialize, int priority) __asm__("FUN_091d3960");

void staticInitE091d3960(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091d3960A, nameE091d3960);
    if (int c = g)
        eventCreatorInit(&traceE091d3960B, nameE091d3960, creatorE091d3960);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091d3960B);
    if (int c = g)
        eventInfoFini(&traceE091d3960A);
}

extern const CHBTraceInfo traceE091d401cA __asm__("d_09d816b4");
extern const CHBTraceInfo traceE091d401cB __asm__("d_09d816a8");
extern const char nameE091d401c[] __asm__("s_099dc188");
extern char creatorE091d401c[] __asm__("FUN_091d3fa4");
void staticInitE091d401c(int initialize, int priority) __asm__("FUN_091d401c");

void staticInitE091d401c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091d401cA, nameE091d401c);
    if (int c = g)
        eventCreatorInit(&traceE091d401cB, nameE091d401c, creatorE091d401c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091d401cB);
    if (int c = g)
        eventInfoFini(&traceE091d401cA);
}

extern const CHBTraceInfo traceE091d42f8A __asm__("d_09d816c4");
extern const CHBTraceInfo traceE091d42f8B __asm__("d_09d816b8");
extern const char nameE091d42f8[] __asm__("s_099dc1f0");
extern char creatorE091d42f8[] __asm__("FUN_091d42c0");
void staticInitE091d42f8(int initialize, int priority) __asm__("FUN_091d42f8");

void staticInitE091d42f8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091d42f8A, nameE091d42f8);
    if (int c = g)
        eventCreatorInit(&traceE091d42f8B, nameE091d42f8, creatorE091d42f8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091d42f8B);
    if (int c = g)
        eventInfoFini(&traceE091d42f8A);
}

