/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");
void eventCreatorInit(const CHBTraceInfo *info, const char *name, void *creator) __asm__("FUN_0807c900");
void eventCreatorFini(const CHBTraceInfo *info) __asm__("FUN_0807c94c");

extern const CHBTraceInfo traceE08703a4cA __asm__("d_09cf6220");
extern const CHBTraceInfo traceE08703a4cB __asm__("d_09cf6214");
extern const char nameE08703a4c[] __asm__("s_095d6a70");
extern char creatorE08703a4c[] __asm__("FUN_087039d4");
void staticInitE08703a4c(int initialize, int priority) __asm__("FUN_08703a4c");

void staticInitE08703a4c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08703a4cA, nameE08703a4c);
    if (int c = g)
        eventCreatorInit(&traceE08703a4cB, nameE08703a4c, creatorE08703a4c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08703a4cB);
    if (int c = g)
        eventInfoFini(&traceE08703a4cA);
}

extern const CHBTraceInfo traceE08703cfcA __asm__("d_09cf6230");
extern const CHBTraceInfo traceE08703cfcB __asm__("d_09cf6224");
extern const char nameE08703cfc[] __asm__("s_095d6ab8");
extern char creatorE08703cfc[] __asm__("FUN_08703cc4");
void staticInitE08703cfc(int initialize, int priority) __asm__("FUN_08703cfc");

void staticInitE08703cfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08703cfcA, nameE08703cfc);
    if (int c = g)
        eventCreatorInit(&traceE08703cfcB, nameE08703cfc, creatorE08703cfc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08703cfcB);
    if (int c = g)
        eventInfoFini(&traceE08703cfcA);
}

extern const CHBTraceInfo traceE087064b0A __asm__("d_09cf6310");
extern const CHBTraceInfo traceE087064b0B __asm__("d_09cf6304");
extern const char nameE087064b0[] __asm__("s_095d74f8");
extern char creatorE087064b0[] __asm__("FUN_08706438");
void staticInitE087064b0(int initialize, int priority) __asm__("FUN_087064b0");

void staticInitE087064b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE087064b0A, nameE087064b0);
    if (int c = g)
        eventCreatorInit(&traceE087064b0B, nameE087064b0, creatorE087064b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE087064b0B);
    if (int c = g)
        eventInfoFini(&traceE087064b0A);
}

extern const CHBTraceInfo traceE08706800A __asm__("d_09cf6320");
extern const CHBTraceInfo traceE08706800B __asm__("d_09cf6314");
extern const char nameE08706800[] __asm__("s_095d753c");
extern char creatorE08706800[] __asm__("FUN_087067c8");
void staticInitE08706800(int initialize, int priority) __asm__("FUN_08706800");

void staticInitE08706800(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08706800A, nameE08706800);
    if (int c = g)
        eventCreatorInit(&traceE08706800B, nameE08706800, creatorE08706800);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08706800B);
    if (int c = g)
        eventInfoFini(&traceE08706800A);
}

extern const CHBTraceInfo traceE0870742cA __asm__("d_09cf635c");
extern const CHBTraceInfo traceE0870742cB __asm__("d_09cf6350");
extern const char nameE0870742c[] __asm__("s_095d7688");
extern char creatorE0870742c[] __asm__("FUN_087073b4");
void staticInitE0870742c(int initialize, int priority) __asm__("FUN_0870742c");

void staticInitE0870742c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0870742cA, nameE0870742c);
    if (int c = g)
        eventCreatorInit(&traceE0870742cB, nameE0870742c, creatorE0870742c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0870742cB);
    if (int c = g)
        eventInfoFini(&traceE0870742cA);
}

extern const CHBTraceInfo traceE08707770A __asm__("d_09cf636c");
extern const CHBTraceInfo traceE08707770B __asm__("d_09cf6360");
extern const char nameE08707770[] __asm__("s_095d76dc");
extern char creatorE08707770[] __asm__("FUN_08707738");
void staticInitE08707770(int initialize, int priority) __asm__("FUN_08707770");

void staticInitE08707770(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08707770A, nameE08707770);
    if (int c = g)
        eventCreatorInit(&traceE08707770B, nameE08707770, creatorE08707770);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08707770B);
    if (int c = g)
        eventInfoFini(&traceE08707770A);
}

extern const CHBTraceInfo traceE08708d80A __asm__("d_09cf63ac");
extern const CHBTraceInfo traceE08708d80B __asm__("d_09cf63a0");
extern const char nameE08708d80[] __asm__("s_095d7840");
extern char creatorE08708d80[] __asm__("FUN_08708d08");
void staticInitE08708d80(int initialize, int priority) __asm__("FUN_08708d80");

void staticInitE08708d80(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08708d80A, nameE08708d80);
    if (int c = g)
        eventCreatorInit(&traceE08708d80B, nameE08708d80, creatorE08708d80);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08708d80B);
    if (int c = g)
        eventInfoFini(&traceE08708d80A);
}

extern const CHBTraceInfo traceE08709070A __asm__("d_09cf63bc");
extern const CHBTraceInfo traceE08709070B __asm__("d_09cf63b0");
extern const char nameE08709070[] __asm__("s_095d7888");
extern char creatorE08709070[] __asm__("FUN_08709038");
void staticInitE08709070(int initialize, int priority) __asm__("FUN_08709070");

void staticInitE08709070(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08709070A, nameE08709070);
    if (int c = g)
        eventCreatorInit(&traceE08709070B, nameE08709070, creatorE08709070);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08709070B);
    if (int c = g)
        eventInfoFini(&traceE08709070A);
}

extern const CHBTraceInfo traceE0871771cA __asm__("d_09cf63fc");
extern const CHBTraceInfo traceE0871771cB __asm__("d_09cf63f0");
extern const char nameE0871771c[] __asm__("s_095d80a8");
extern char creatorE0871771c[] __asm__("FUN_08716df0");
void staticInitE0871771c(int initialize, int priority) __asm__("FUN_0871771c");

void staticInitE0871771c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0871771cA, nameE0871771c);
    if (int c = g)
        eventCreatorInit(&traceE0871771cB, nameE0871771c, creatorE0871771c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0871771cB);
    if (int c = g)
        eventInfoFini(&traceE0871771cA);
}

extern const CHBTraceInfo traceE08718878A __asm__("d_09cf640c");
extern const CHBTraceInfo traceE08718878B __asm__("d_09cf6400");
extern const char nameE08718878[] __asm__("s_095d810c");
extern char creatorE08718878[] __asm__("FUN_08718840");
void staticInitE08718878(int initialize, int priority) __asm__("FUN_08718878");

void staticInitE08718878(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08718878A, nameE08718878);
    if (int c = g)
        eventCreatorInit(&traceE08718878B, nameE08718878, creatorE08718878);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08718878B);
    if (int c = g)
        eventInfoFini(&traceE08718878A);
}

extern const CHBTraceInfo traceE0871ab80A __asm__("d_09cf6448");
extern const CHBTraceInfo traceE0871ab80B __asm__("d_09cf643c");
extern const char nameE0871ab80[] __asm__("s_095d8468");
extern char creatorE0871ab80[] __asm__("FUN_0871ab48");
void staticInitE0871ab80(int initialize, int priority) __asm__("FUN_0871ab80");

void staticInitE0871ab80(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0871ab80A, nameE0871ab80);
    if (int c = g)
        eventCreatorInit(&traceE0871ab80B, nameE0871ab80, creatorE0871ab80);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0871ab80B);
    if (int c = g)
        eventInfoFini(&traceE0871ab80A);
}

extern const CHBTraceInfo traceE0871b078A __asm__("d_09cf6458");
extern const CHBTraceInfo traceE0871b078B __asm__("d_09cf644c");
extern const char nameE0871b078[] __asm__("s_095d84d0");
extern char creatorE0871b078[] __asm__("FUN_0871b040");
void staticInitE0871b078(int initialize, int priority) __asm__("FUN_0871b078");

void staticInitE0871b078(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0871b078A, nameE0871b078);
    if (int c = g)
        eventCreatorInit(&traceE0871b078B, nameE0871b078, creatorE0871b078);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0871b078B);
    if (int c = g)
        eventInfoFini(&traceE0871b078A);
}

extern const CHBTraceInfo traceE0871eba0A __asm__("d_09cf64e0");
extern const CHBTraceInfo traceE0871eba0B __asm__("d_09cf64d4");
extern const char nameE0871eba0[] __asm__("s_095d8888");
extern char creatorE0871eba0[] __asm__("FUN_0871eb28");
void staticInitE0871eba0(int initialize, int priority) __asm__("FUN_0871eba0");

void staticInitE0871eba0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0871eba0A, nameE0871eba0);
    if (int c = g)
        eventCreatorInit(&traceE0871eba0B, nameE0871eba0, creatorE0871eba0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0871eba0B);
    if (int c = g)
        eventInfoFini(&traceE0871eba0A);
}

extern const CHBTraceInfo traceE0871ee78A __asm__("d_09cf64f0");
extern const CHBTraceInfo traceE0871ee78B __asm__("d_09cf64e4");
extern const char nameE0871ee78[] __asm__("s_095d88d0");
extern char creatorE0871ee78[] __asm__("FUN_0871ee40");
void staticInitE0871ee78(int initialize, int priority) __asm__("FUN_0871ee78");

void staticInitE0871ee78(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0871ee78A, nameE0871ee78);
    if (int c = g)
        eventCreatorInit(&traceE0871ee78B, nameE0871ee78, creatorE0871ee78);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0871ee78B);
    if (int c = g)
        eventInfoFini(&traceE0871ee78A);
}

extern const CHBTraceInfo traceE087225a8A __asm__("d_09cf6530");
extern const CHBTraceInfo traceE087225a8B __asm__("d_09cf6524");
extern const char nameE087225a8[] __asm__("s_095d8c74");
extern char creatorE087225a8[] __asm__("FUN_08722570");
void staticInitE087225a8(int initialize, int priority) __asm__("FUN_087225a8");

void staticInitE087225a8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE087225a8A, nameE087225a8);
    if (int c = g)
        eventCreatorInit(&traceE087225a8B, nameE087225a8, creatorE087225a8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE087225a8B);
    if (int c = g)
        eventInfoFini(&traceE087225a8A);
}

extern const CHBTraceInfo traceE087228e0A __asm__("d_09cf6540");
extern const CHBTraceInfo traceE087228e0B __asm__("d_09cf6534");
extern const char nameE087228e0[] __asm__("s_095d8cc0");
extern char creatorE087228e0[] __asm__("FUN_087228a8");
void staticInitE087228e0(int initialize, int priority) __asm__("FUN_087228e0");

void staticInitE087228e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE087228e0A, nameE087228e0);
    if (int c = g)
        eventCreatorInit(&traceE087228e0B, nameE087228e0, creatorE087228e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE087228e0B);
    if (int c = g)
        eventInfoFini(&traceE087228e0A);
}

extern const CHBTraceInfo traceE08724f80A __asm__("d_09cf6580");
extern const CHBTraceInfo traceE08724f80B __asm__("d_09cf6574");
extern const char nameE08724f80[] __asm__("s_095d8f78");
extern char creatorE08724f80[] __asm__("FUN_08724f48");
void staticInitE08724f80(int initialize, int priority) __asm__("FUN_08724f80");

void staticInitE08724f80(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08724f80A, nameE08724f80);
    if (int c = g)
        eventCreatorInit(&traceE08724f80B, nameE08724f80, creatorE08724f80);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08724f80B);
    if (int c = g)
        eventInfoFini(&traceE08724f80A);
}

extern const CHBTraceInfo traceE087252d0A __asm__("d_09cf6590");
extern const CHBTraceInfo traceE087252d0B __asm__("d_09cf6584");
extern const char nameE087252d0[] __asm__("s_095d8fc4");
extern char creatorE087252d0[] __asm__("FUN_08725298");
void staticInitE087252d0(int initialize, int priority) __asm__("FUN_087252d0");

void staticInitE087252d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE087252d0A, nameE087252d0);
    if (int c = g)
        eventCreatorInit(&traceE087252d0B, nameE087252d0, creatorE087252d0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE087252d0B);
    if (int c = g)
        eventInfoFini(&traceE087252d0A);
}

extern const CHBTraceInfo traceE08727cb8A __asm__("d_09cf65d0");
extern const CHBTraceInfo traceE08727cb8B __asm__("d_09cf65c4");
extern const char nameE08727cb8[] __asm__("s_095d9260");
extern char creatorE08727cb8[] __asm__("FUN_08727ae8");
void staticInitE08727cb8(int initialize, int priority) __asm__("FUN_08727cb8");

void staticInitE08727cb8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08727cb8A, nameE08727cb8);
    if (int c = g)
        eventCreatorInit(&traceE08727cb8B, nameE08727cb8, creatorE08727cb8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08727cb8B);
    if (int c = g)
        eventInfoFini(&traceE08727cb8A);
}

extern const CHBTraceInfo traceE08728054A __asm__("d_09cf65e0");
extern const CHBTraceInfo traceE08728054B __asm__("d_09cf65d4");
extern const char nameE08728054[] __asm__("s_095d92ac");
extern char creatorE08728054[] __asm__("FUN_0872801c");
void staticInitE08728054(int initialize, int priority) __asm__("FUN_08728054");

void staticInitE08728054(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08728054A, nameE08728054);
    if (int c = g)
        eventCreatorInit(&traceE08728054B, nameE08728054, creatorE08728054);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08728054B);
    if (int c = g)
        eventInfoFini(&traceE08728054A);
}

extern const CHBTraceInfo traceE0872df60A __asm__("d_09cf6620");
extern const CHBTraceInfo traceE0872df60B __asm__("d_09cf6614");
extern const char nameE0872df60[] __asm__("s_095d97ec");
extern char creatorE0872df60[] __asm__("FUN_0872dc70");
void staticInitE0872df60(int initialize, int priority) __asm__("FUN_0872df60");

void staticInitE0872df60(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0872df60A, nameE0872df60);
    if (int c = g)
        eventCreatorInit(&traceE0872df60B, nameE0872df60, creatorE0872df60);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0872df60B);
    if (int c = g)
        eventInfoFini(&traceE0872df60A);
}

extern const CHBTraceInfo traceE0872e4dcA __asm__("d_09cf6630");
extern const CHBTraceInfo traceE0872e4dcB __asm__("d_09cf6624");
extern const char nameE0872e4dc[] __asm__("s_095d9858");
extern char creatorE0872e4dc[] __asm__("FUN_0872e4a4");
void staticInitE0872e4dc(int initialize, int priority) __asm__("FUN_0872e4dc");

void staticInitE0872e4dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0872e4dcA, nameE0872e4dc);
    if (int c = g)
        eventCreatorInit(&traceE0872e4dcB, nameE0872e4dc, creatorE0872e4dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0872e4dcB);
    if (int c = g)
        eventInfoFini(&traceE0872e4dcA);
}

extern const CHBTraceInfo traceE087302d4A __asm__("d_09cf6648");
extern const CHBTraceInfo traceE087302d4B __asm__("d_09cf663c");
extern const char nameE087302d4[] __asm__("s_095d994c");
extern char creatorE087302d4[] __asm__("FUN_0873029c");
void staticInitE087302d4(int initialize, int priority) __asm__("FUN_087302d4");

void staticInitE087302d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE087302d4A, nameE087302d4);
    if (int c = g)
        eventCreatorInit(&traceE087302d4B, nameE087302d4, creatorE087302d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE087302d4B);
    if (int c = g)
        eventInfoFini(&traceE087302d4A);
}

extern const CHBTraceInfo traceE087306c4A __asm__("d_09cf6658");
extern const CHBTraceInfo traceE087306c4B __asm__("d_09cf664c");
extern const char nameE087306c4[] __asm__("s_095d99b0");
extern char creatorE087306c4[] __asm__("FUN_0873068c");
void staticInitE087306c4(int initialize, int priority) __asm__("FUN_087306c4");

void staticInitE087306c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE087306c4A, nameE087306c4);
    if (int c = g)
        eventCreatorInit(&traceE087306c4B, nameE087306c4, creatorE087306c4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE087306c4B);
    if (int c = g)
        eventInfoFini(&traceE087306c4A);
}

extern const CHBTraceInfo traceE08735814A __asm__("d_09cf6694");
extern const CHBTraceInfo traceE08735814B __asm__("d_09cf6688");
extern const char nameE08735814[] __asm__("s_095d9d54");
extern char creatorE08735814[] __asm__("FUN_087354b8");
void staticInitE08735814(int initialize, int priority) __asm__("FUN_08735814");

void staticInitE08735814(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08735814A, nameE08735814);
    if (int c = g)
        eventCreatorInit(&traceE08735814B, nameE08735814, creatorE08735814);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08735814B);
    if (int c = g)
        eventInfoFini(&traceE08735814A);
}

extern const CHBTraceInfo traceE087362bcA __asm__("d_09cf66a4");
extern const CHBTraceInfo traceE087362bcB __asm__("d_09cf6698");
extern const char nameE087362bc[] __asm__("s_095d9db8");
extern char creatorE087362bc[] __asm__("FUN_08736284");
void staticInitE087362bc(int initialize, int priority) __asm__("FUN_087362bc");

void staticInitE087362bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE087362bcA, nameE087362bc);
    if (int c = g)
        eventCreatorInit(&traceE087362bcB, nameE087362bc, creatorE087362bc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE087362bcB);
    if (int c = g)
        eventInfoFini(&traceE087362bcA);
}

extern const CHBTraceInfo traceE087696ccA __asm__("d_09cf76d8");
extern const CHBTraceInfo traceE087696ccB __asm__("d_09cf76cc");
extern const char nameE087696cc[] __asm__("s_095e54cc");
extern char creatorE087696cc[] __asm__("FUN_08769694");
void staticInitE087696cc(int initialize, int priority) __asm__("FUN_087696cc");

void staticInitE087696cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE087696ccA, nameE087696cc);
    if (int c = g)
        eventCreatorInit(&traceE087696ccB, nameE087696cc, creatorE087696cc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE087696ccB);
    if (int c = g)
        eventInfoFini(&traceE087696ccA);
}

extern const CHBTraceInfo traceE08769a40A __asm__("d_09cf76e8");
extern const CHBTraceInfo traceE08769a40B __asm__("d_09cf76dc");
extern const char nameE08769a40[] __asm__("s_095e5510");
extern char creatorE08769a40[] __asm__("FUN_08769a08");
void staticInitE08769a40(int initialize, int priority) __asm__("FUN_08769a40");

void staticInitE08769a40(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08769a40A, nameE08769a40);
    if (int c = g)
        eventCreatorInit(&traceE08769a40B, nameE08769a40, creatorE08769a40);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08769a40B);
    if (int c = g)
        eventInfoFini(&traceE08769a40A);
}

extern const CHBTraceInfo traceE0876ca4cA __asm__("d_09cf7728");
extern const CHBTraceInfo traceE0876ca4cB __asm__("d_09cf771c");
extern const char nameE0876ca4c[] __asm__("s_095e5850");
extern char creatorE0876ca4c[] __asm__("FUN_0876c9d4");
void staticInitE0876ca4c(int initialize, int priority) __asm__("FUN_0876ca4c");

void staticInitE0876ca4c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0876ca4cA, nameE0876ca4c);
    if (int c = g)
        eventCreatorInit(&traceE0876ca4cB, nameE0876ca4c, creatorE0876ca4c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0876ca4cB);
    if (int c = g)
        eventInfoFini(&traceE0876ca4cA);
}

extern const CHBTraceInfo traceE0876ceccA __asm__("d_09cf7738");
extern const CHBTraceInfo traceE0876ceccB __asm__("d_09cf772c");
extern const char nameE0876cecc[] __asm__("s_095e5894");
extern char creatorE0876cecc[] __asm__("FUN_0876ce94");
void staticInitE0876cecc(int initialize, int priority) __asm__("FUN_0876cecc");

void staticInitE0876cecc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0876ceccA, nameE0876cecc);
    if (int c = g)
        eventCreatorInit(&traceE0876ceccB, nameE0876cecc, creatorE0876cecc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0876ceccB);
    if (int c = g)
        eventInfoFini(&traceE0876ceccA);
}

