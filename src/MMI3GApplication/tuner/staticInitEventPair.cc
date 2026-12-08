/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");
void eventCreatorInit(const CHBTraceInfo *info, const char *name, void *creator) __asm__("FUN_0807c900");
void eventCreatorFini(const CHBTraceInfo *info) __asm__("FUN_0807c94c");

extern const CHBTraceInfo traceE089bf810A __asm__("d_09d08b18");
extern const CHBTraceInfo traceE089bf810B __asm__("d_09d08b0c");
extern const char nameE089bf810[] __asm__("s_0971b928");
extern char creatorE089bf810[] __asm__("FUN_089bf7d8");
void staticInitE089bf810(int initialize, int priority) __asm__("FUN_089bf810");

void staticInitE089bf810(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE089bf810A, nameE089bf810);
    if (int c = g)
        eventCreatorInit(&traceE089bf810B, nameE089bf810, creatorE089bf810);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE089bf810B);
    if (int c = g)
        eventInfoFini(&traceE089bf810A);
}

extern const CHBTraceInfo traceE089bf4d8A __asm__("d_09d08b08");
extern const CHBTraceInfo traceE089bf4d8B __asm__("d_09d08afc");
extern const char nameE089bf4d8[] __asm__("s_0971b8e4");
extern char creatorE089bf4d8[] __asm__("FUN_089bf368");
void staticInitE089bf4d8(int initialize, int priority) __asm__("FUN_089bf4d8");

void staticInitE089bf4d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE089bf4d8A, nameE089bf4d8);
    if (int c = g)
        eventCreatorInit(&traceE089bf4d8B, nameE089bf4d8, creatorE089bf4d8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE089bf4d8B);
    if (int c = g)
        eventInfoFini(&traceE089bf4d8A);
}

extern const CHBTraceInfo traceE09071348A __asm__("d_09d7e228");
extern const CHBTraceInfo traceE09071348B __asm__("d_09d7e21c");
extern const char nameE09071348[] __asm__("s_0998c398");
extern char creatorE09071348[] __asm__("FUN_09071224");
void staticInitE09071348(int initialize, int priority) __asm__("FUN_09071348");

void staticInitE09071348(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09071348A, nameE09071348);
    if (int c = g)
        eventCreatorInit(&traceE09071348B, nameE09071348, creatorE09071348);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09071348B);
    if (int c = g)
        eventInfoFini(&traceE09071348A);
}

extern const CHBTraceInfo traceE09071718A __asm__("d_09d7e238");
extern const CHBTraceInfo traceE09071718B __asm__("d_09d7e22c");
extern const char nameE09071718[] __asm__("s_0998c404");
extern char creatorE09071718[] __asm__("FUN_090716e0");
void staticInitE09071718(int initialize, int priority) __asm__("FUN_09071718");

void staticInitE09071718(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09071718A, nameE09071718);
    if (int c = g)
        eventCreatorInit(&traceE09071718B, nameE09071718, creatorE09071718);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09071718B);
    if (int c = g)
        eventInfoFini(&traceE09071718A);
}

extern const CHBTraceInfo traceE09072b78A __asm__("d_09d7e278");
extern const CHBTraceInfo traceE09072b78B __asm__("d_09d7e26c");
extern const char nameE09072b78[] __asm__("s_0998c5c0");
extern char creatorE09072b78[] __asm__("FUN_09072a7c");
void staticInitE09072b78(int initialize, int priority) __asm__("FUN_09072b78");

void staticInitE09072b78(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09072b78A, nameE09072b78);
    if (int c = g)
        eventCreatorInit(&traceE09072b78B, nameE09072b78, creatorE09072b78);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09072b78B);
    if (int c = g)
        eventInfoFini(&traceE09072b78A);
}

extern const CHBTraceInfo traceE09072eecA __asm__("d_09d7e288");
extern const CHBTraceInfo traceE09072eecB __asm__("d_09d7e27c");
extern const char nameE09072eec[] __asm__("s_0998c628");
extern char creatorE09072eec[] __asm__("FUN_09072eb4");
void staticInitE09072eec(int initialize, int priority) __asm__("FUN_09072eec");

void staticInitE09072eec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09072eecA, nameE09072eec);
    if (int c = g)
        eventCreatorInit(&traceE09072eecB, nameE09072eec, creatorE09072eec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09072eecB);
    if (int c = g)
        eventInfoFini(&traceE09072eecA);
}

extern const CHBTraceInfo traceE0907ff74A __asm__("d_09d7e400");
extern const CHBTraceInfo traceE0907ff74B __asm__("d_09d7e3f4");
extern const char nameE0907ff74[] __asm__("s_0998e620");
extern char creatorE0907ff74[] __asm__("FUN_0907fefc");
void staticInitE0907ff74(int initialize, int priority) __asm__("FUN_0907ff74");

void staticInitE0907ff74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0907ff74A, nameE0907ff74);
    if (int c = g)
        eventCreatorInit(&traceE0907ff74B, nameE0907ff74, creatorE0907ff74);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0907ff74B);
    if (int c = g)
        eventInfoFini(&traceE0907ff74A);
}

extern const CHBTraceInfo traceE09080168A __asm__("d_09d7e410");
extern const CHBTraceInfo traceE09080168B __asm__("d_09d7e404");
extern const char nameE09080168[] __asm__("s_0998e674");
extern char creatorE09080168[] __asm__("FUN_09080130");
void staticInitE09080168(int initialize, int priority) __asm__("FUN_09080168");

void staticInitE09080168(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09080168A, nameE09080168);
    if (int c = g)
        eventCreatorInit(&traceE09080168B, nameE09080168, creatorE09080168);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09080168B);
    if (int c = g)
        eventInfoFini(&traceE09080168A);
}

extern const CHBTraceInfo traceE09088a24A __asm__("d_09d7e560");
extern const CHBTraceInfo traceE09088a24B __asm__("d_09d7e554");
extern const char nameE09088a24[] __asm__("s_0998f15c");
extern char creatorE09088a24[] __asm__("FUN_090889ec");
void staticInitE09088a24(int initialize, int priority) __asm__("FUN_09088a24");

void staticInitE09088a24(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09088a24A, nameE09088a24);
    if (int c = g)
        eventCreatorInit(&traceE09088a24B, nameE09088a24, creatorE09088a24);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09088a24B);
    if (int c = g)
        eventInfoFini(&traceE09088a24A);
}

extern const CHBTraceInfo traceE090896e8A __asm__("d_09d7e59c");
extern const CHBTraceInfo traceE090896e8B __asm__("d_09d7e590");
extern const char nameE090896e8[] __asm__("s_0998f2bc");
extern char creatorE090896e8[] __asm__("FUN_09089670");
void staticInitE090896e8(int initialize, int priority) __asm__("FUN_090896e8");

void staticInitE090896e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE090896e8A, nameE090896e8);
    if (int c = g)
        eventCreatorInit(&traceE090896e8B, nameE090896e8, creatorE090896e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE090896e8B);
    if (int c = g)
        eventInfoFini(&traceE090896e8A);
}

extern const CHBTraceInfo traceE090899f8A __asm__("d_09d7e5ac");
extern const CHBTraceInfo traceE090899f8B __asm__("d_09d7e5a0");
extern const char nameE090899f8[] __asm__("s_0998f300");
extern char creatorE090899f8[] __asm__("FUN_090899c0");
void staticInitE090899f8(int initialize, int priority) __asm__("FUN_090899f8");

void staticInitE090899f8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE090899f8A, nameE090899f8);
    if (int c = g)
        eventCreatorInit(&traceE090899f8B, nameE090899f8, creatorE090899f8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE090899f8B);
    if (int c = g)
        eventInfoFini(&traceE090899f8A);
}

extern const CHBTraceInfo traceE09121fdcA __asm__("d_09d80210");
extern const CHBTraceInfo traceE09121fdcB __asm__("d_09d80204");
extern const char nameE09121fdc[] __asm__("s_099d17d8");
extern char creatorE09121fdc[] __asm__("FUN_09121f64");
void staticInitE09121fdc(int initialize, int priority) __asm__("FUN_09121fdc");

void staticInitE09121fdc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09121fdcA, nameE09121fdc);
    if (int c = g)
        eventCreatorInit(&traceE09121fdcB, nameE09121fdc, creatorE09121fdc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09121fdcB);
    if (int c = g)
        eventInfoFini(&traceE09121fdcA);
}

extern const CHBTraceInfo traceE091222ccA __asm__("d_09d80220");
extern const CHBTraceInfo traceE091222ccB __asm__("d_09d80214");
extern const char nameE091222cc[] __asm__("s_099d1824");
extern char creatorE091222cc[] __asm__("FUN_09122294");
void staticInitE091222cc(int initialize, int priority) __asm__("FUN_091222cc");

void staticInitE091222cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091222ccA, nameE091222cc);
    if (int c = g)
        eventCreatorInit(&traceE091222ccB, nameE091222cc, creatorE091222cc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091222ccB);
    if (int c = g)
        eventInfoFini(&traceE091222ccA);
}

extern const CHBTraceInfo traceE09127b98A __asm__("d_09d80268");
extern const CHBTraceInfo traceE09127b98B __asm__("d_09d8025c");
extern const char nameE09127b98[] __asm__("s_099d1da8");
extern char creatorE09127b98[] __asm__("FUN_09127984");
void staticInitE09127b98(int initialize, int priority) __asm__("FUN_09127b98");

void staticInitE09127b98(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09127b98A, nameE09127b98);
    if (int c = g)
        eventCreatorInit(&traceE09127b98B, nameE09127b98, creatorE09127b98);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09127b98B);
    if (int c = g)
        eventInfoFini(&traceE09127b98A);
}

extern const CHBTraceInfo traceE09128274A __asm__("d_09d80278");
extern const CHBTraceInfo traceE09128274B __asm__("d_09d8026c");
extern const char nameE09128274[] __asm__("s_099d1e10");
extern char creatorE09128274[] __asm__("FUN_0912823c");
void staticInitE09128274(int initialize, int priority) __asm__("FUN_09128274");

void staticInitE09128274(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09128274A, nameE09128274);
    if (int c = g)
        eventCreatorInit(&traceE09128274B, nameE09128274, creatorE09128274);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09128274B);
    if (int c = g)
        eventInfoFini(&traceE09128274A);
}

extern const CHBTraceInfo traceE0912a138A __asm__("d_09d802b8");
extern const CHBTraceInfo traceE0912a138B __asm__("d_09d802ac");
extern const char nameE0912a138[] __asm__("s_099d2058");
extern char creatorE0912a138[] __asm__("FUN_0912a0c0");
void staticInitE0912a138(int initialize, int priority) __asm__("FUN_0912a138");

void staticInitE0912a138(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0912a138A, nameE0912a138);
    if (int c = g)
        eventCreatorInit(&traceE0912a138B, nameE0912a138, creatorE0912a138);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0912a138B);
    if (int c = g)
        eventInfoFini(&traceE0912a138A);
}

extern const CHBTraceInfo traceE0912a410A __asm__("d_09d802c8");
extern const CHBTraceInfo traceE0912a410B __asm__("d_09d802bc");
extern const char nameE0912a410[] __asm__("s_099d20a4");
extern char creatorE0912a410[] __asm__("FUN_0912a3d8");
void staticInitE0912a410(int initialize, int priority) __asm__("FUN_0912a410");

void staticInitE0912a410(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0912a410A, nameE0912a410);
    if (int c = g)
        eventCreatorInit(&traceE0912a410B, nameE0912a410, creatorE0912a410);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0912a410B);
    if (int c = g)
        eventInfoFini(&traceE0912a410A);
}

extern const CHBTraceInfo traceE0912d97cA __asm__("d_09d80318");
extern const CHBTraceInfo traceE0912d97cB __asm__("d_09d8030c");
extern const char nameE0912d97c[] __asm__("s_099d2314");
extern char creatorE0912d97c[] __asm__("FUN_0912d944");
void staticInitE0912d97c(int initialize, int priority) __asm__("FUN_0912d97c");

void staticInitE0912d97c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0912d97cA, nameE0912d97c);
    if (int c = g)
        eventCreatorInit(&traceE0912d97cB, nameE0912d97c, creatorE0912d97c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0912d97cB);
    if (int c = g)
        eventInfoFini(&traceE0912d97cA);
}

extern const CHBTraceInfo traceE09130e8cA __asm__("d_09d80358");
extern const CHBTraceInfo traceE09130e8cB __asm__("d_09d8034c");
extern const char nameE09130e8c[] __asm__("s_099d2568");
extern char creatorE09130e8c[] __asm__("FUN_09130e14");
void staticInitE09130e8c(int initialize, int priority) __asm__("FUN_09130e8c");

void staticInitE09130e8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09130e8cA, nameE09130e8c);
    if (int c = g)
        eventCreatorInit(&traceE09130e8cB, nameE09130e8c, creatorE09130e8c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09130e8cB);
    if (int c = g)
        eventInfoFini(&traceE09130e8cA);
}

extern const CHBTraceInfo traceE091312acA __asm__("d_09d80368");
extern const CHBTraceInfo traceE091312acB __asm__("d_09d8035c");
extern const char nameE091312ac[] __asm__("s_099d25bc");
extern char creatorE091312ac[] __asm__("FUN_09131274");
void staticInitE091312ac(int initialize, int priority) __asm__("FUN_091312ac");

void staticInitE091312ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091312acA, nameE091312ac);
    if (int c = g)
        eventCreatorInit(&traceE091312acB, nameE091312ac, creatorE091312ac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091312acB);
    if (int c = g)
        eventInfoFini(&traceE091312acA);
}

extern const CHBTraceInfo traceE09132a98A __asm__("d_09d803a8");
extern const CHBTraceInfo traceE09132a98B __asm__("d_09d8039c");
extern const char nameE09132a98[] __asm__("s_099d27cc");
extern char creatorE09132a98[] __asm__("FUN_09132a20");
void staticInitE09132a98(int initialize, int priority) __asm__("FUN_09132a98");

void staticInitE09132a98(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09132a98A, nameE09132a98);
    if (int c = g)
        eventCreatorInit(&traceE09132a98B, nameE09132a98, creatorE09132a98);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09132a98B);
    if (int c = g)
        eventInfoFini(&traceE09132a98A);
}

extern const CHBTraceInfo traceE09132d70A __asm__("d_09d803b8");
extern const CHBTraceInfo traceE09132d70B __asm__("d_09d803ac");
extern const char nameE09132d70[] __asm__("s_099d281c");
extern char creatorE09132d70[] __asm__("FUN_09132d38");
void staticInitE09132d70(int initialize, int priority) __asm__("FUN_09132d70");

void staticInitE09132d70(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09132d70A, nameE09132d70);
    if (int c = g)
        eventCreatorInit(&traceE09132d70B, nameE09132d70, creatorE09132d70);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09132d70B);
    if (int c = g)
        eventInfoFini(&traceE09132d70A);
}

extern const CHBTraceInfo traceE09137c2cA __asm__("d_09d803f8");
extern const CHBTraceInfo traceE09137c2cB __asm__("d_09d803ec");
extern const char nameE09137c2c[] __asm__("s_099d2c18");
extern char creatorE09137c2c[] __asm__("FUN_091379e8");
void staticInitE09137c2c(int initialize, int priority) __asm__("FUN_09137c2c");

void staticInitE09137c2c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09137c2cA, nameE09137c2c);
    if (int c = g)
        eventCreatorInit(&traceE09137c2cB, nameE09137c2c, creatorE09137c2c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09137c2cB);
    if (int c = g)
        eventInfoFini(&traceE09137c2cA);
}

extern const CHBTraceInfo traceE09138194A __asm__("d_09d80408");
extern const CHBTraceInfo traceE09138194B __asm__("d_09d803fc");
extern const char nameE09138194[] __asm__("s_099d2c60");
extern char creatorE09138194[] __asm__("FUN_0913815c");
void staticInitE09138194(int initialize, int priority) __asm__("FUN_09138194");

void staticInitE09138194(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09138194A, nameE09138194);
    if (int c = g)
        eventCreatorInit(&traceE09138194B, nameE09138194, creatorE09138194);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09138194B);
    if (int c = g)
        eventInfoFini(&traceE09138194A);
}

extern const CHBTraceInfo traceE0913a950A __asm__("d_09d80448");
extern const CHBTraceInfo traceE0913a950B __asm__("d_09d8043c");
extern const char nameE0913a950[] __asm__("s_099d2f24");
extern char creatorE0913a950[] __asm__("FUN_0913a8d8");
void staticInitE0913a950(int initialize, int priority) __asm__("FUN_0913a950");

void staticInitE0913a950(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0913a950A, nameE0913a950);
    if (int c = g)
        eventCreatorInit(&traceE0913a950B, nameE0913a950, creatorE0913a950);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0913a950B);
    if (int c = g)
        eventInfoFini(&traceE0913a950A);
}

extern const CHBTraceInfo traceE0913acccA __asm__("d_09d80458");
extern const CHBTraceInfo traceE0913acccB __asm__("d_09d8044c");
extern const char nameE0913accc[] __asm__("s_099d2f6c");
extern char creatorE0913accc[] __asm__("FUN_0913ac94");
void staticInitE0913accc(int initialize, int priority) __asm__("FUN_0913accc");

void staticInitE0913accc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0913acccA, nameE0913accc);
    if (int c = g)
        eventCreatorInit(&traceE0913acccB, nameE0913accc, creatorE0913accc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0913acccB);
    if (int c = g)
        eventInfoFini(&traceE0913acccA);
}

extern const CHBTraceInfo traceE0913cdc8A __asm__("d_09d804a8");
extern const CHBTraceInfo traceE0913cdc8B __asm__("d_09d8049c");
extern const char nameE0913cdc8[] __asm__("s_099d3234");
extern char creatorE0913cdc8[] __asm__("FUN_0913cd90");
void staticInitE0913cdc8(int initialize, int priority) __asm__("FUN_0913cdc8");

void staticInitE0913cdc8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0913cdc8A, nameE0913cdc8);
    if (int c = g)
        eventCreatorInit(&traceE0913cdc8B, nameE0913cdc8, creatorE0913cdc8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0913cdc8B);
    if (int c = g)
        eventInfoFini(&traceE0913cdc8A);
}

extern const CHBTraceInfo traceE0913ca9cA __asm__("d_09d80498");
extern const CHBTraceInfo traceE0913ca9cB __asm__("d_09d8048c");
extern const char nameE0913ca9c[] __asm__("s_099d31dc");
extern char creatorE0913ca9c[] __asm__("FUN_0913ca64");
void staticInitE0913ca9c(int initialize, int priority) __asm__("FUN_0913ca9c");

void staticInitE0913ca9c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0913ca9cA, nameE0913ca9c);
    if (int c = g)
        eventCreatorInit(&traceE0913ca9cB, nameE0913ca9c, creatorE0913ca9c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0913ca9cB);
    if (int c = g)
        eventInfoFini(&traceE0913ca9cA);
}

extern const CHBTraceInfo traceE0913f478A __asm__("d_09d804e8");
extern const CHBTraceInfo traceE0913f478B __asm__("d_09d804dc");
extern const char nameE0913f478[] __asm__("s_099d3490");
extern char creatorE0913f478[] __asm__("FUN_0913f31c");
void staticInitE0913f478(int initialize, int priority) __asm__("FUN_0913f478");

void staticInitE0913f478(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0913f478A, nameE0913f478);
    if (int c = g)
        eventCreatorInit(&traceE0913f478B, nameE0913f478, creatorE0913f478);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0913f478B);
    if (int c = g)
        eventInfoFini(&traceE0913f478A);
}

extern const CHBTraceInfo traceE0913f8c4A __asm__("d_09d804f8");
extern const CHBTraceInfo traceE0913f8c4B __asm__("d_09d804ec");
extern const char nameE0913f8c4[] __asm__("s_099d34d8");
extern char creatorE0913f8c4[] __asm__("FUN_0913f88c");
void staticInitE0913f8c4(int initialize, int priority) __asm__("FUN_0913f8c4");

void staticInitE0913f8c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0913f8c4A, nameE0913f8c4);
    if (int c = g)
        eventCreatorInit(&traceE0913f8c4B, nameE0913f8c4, creatorE0913f8c4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0913f8c4B);
    if (int c = g)
        eventInfoFini(&traceE0913f8c4A);
}

extern const CHBTraceInfo traceE09141718A __asm__("d_09d80548");
extern const CHBTraceInfo traceE09141718B __asm__("d_09d8053c");
extern const char nameE09141718[] __asm__("s_099d36a4");
extern char creatorE09141718[] __asm__("FUN_091416e0");
void staticInitE09141718(int initialize, int priority) __asm__("FUN_09141718");

void staticInitE09141718(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09141718A, nameE09141718);
    if (int c = g)
        eventCreatorInit(&traceE09141718B, nameE09141718, creatorE09141718);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09141718B);
    if (int c = g)
        eventInfoFini(&traceE09141718A);
}

extern const CHBTraceInfo traceE09143fa4A __asm__("d_09d80598");
extern const CHBTraceInfo traceE09143fa4B __asm__("d_09d8058c");
extern const char nameE09143fa4[] __asm__("s_099d3928");
extern char creatorE09143fa4[] __asm__("FUN_09143f6c");
void staticInitE09143fa4(int initialize, int priority) __asm__("FUN_09143fa4");

void staticInitE09143fa4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09143fa4A, nameE09143fa4);
    if (int c = g)
        eventCreatorInit(&traceE09143fa4B, nameE09143fa4, creatorE09143fa4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09143fa4B);
    if (int c = g)
        eventInfoFini(&traceE09143fa4A);
}

extern const CHBTraceInfo traceE09143c60A __asm__("d_09d80588");
extern const CHBTraceInfo traceE09143c60B __asm__("d_09d8057c");
extern const char nameE09143c60[] __asm__("s_099d38e0");
extern char creatorE09143c60[] __asm__("FUN_09143af4");
void staticInitE09143c60(int initialize, int priority) __asm__("FUN_09143c60");

void staticInitE09143c60(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09143c60A, nameE09143c60);
    if (int c = g)
        eventCreatorInit(&traceE09143c60B, nameE09143c60, creatorE09143c60);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09143c60B);
    if (int c = g)
        eventInfoFini(&traceE09143c60A);
}

extern const CHBTraceInfo traceE09141404A __asm__("d_09d80538");
extern const CHBTraceInfo traceE09141404B __asm__("d_09d8052c");
extern const char nameE09141404[] __asm__("s_099d3658");
extern char creatorE09141404[] __asm__("FUN_0914138c");
void staticInitE09141404(int initialize, int priority) __asm__("FUN_09141404");

void staticInitE09141404(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09141404A, nameE09141404);
    if (int c = g)
        eventCreatorInit(&traceE09141404B, nameE09141404, creatorE09141404);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09141404B);
    if (int c = g)
        eventInfoFini(&traceE09141404A);
}

extern const CHBTraceInfo traceE0914ae6cA __asm__("d_09d805e8");
extern const CHBTraceInfo traceE0914ae6cB __asm__("d_09d805dc");
extern const char nameE0914ae6c[] __asm__("s_099d3d14");
extern char creatorE0914ae6c[] __asm__("FUN_0914ae34");
void staticInitE0914ae6c(int initialize, int priority) __asm__("FUN_0914ae6c");

void staticInitE0914ae6c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0914ae6cA, nameE0914ae6c);
    if (int c = g)
        eventCreatorInit(&traceE0914ae6cB, nameE0914ae6c, creatorE0914ae6c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0914ae6cB);
    if (int c = g)
        eventInfoFini(&traceE0914ae6cA);
}

extern const CHBTraceInfo traceE0914a998A __asm__("d_09d805d8");
extern const CHBTraceInfo traceE0914a998B __asm__("d_09d805cc");
extern const char nameE0914a998[] __asm__("s_099d3ccc");
extern char creatorE0914a998[] __asm__("FUN_0914a920");
void staticInitE0914a998(int initialize, int priority) __asm__("FUN_0914a998");

void staticInitE0914a998(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0914a998A, nameE0914a998);
    if (int c = g)
        eventCreatorInit(&traceE0914a998B, nameE0914a998, creatorE0914a998);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0914a998B);
    if (int c = g)
        eventInfoFini(&traceE0914a998A);
}

extern const CHBTraceInfo traceE09150e1cA __asm__("d_09d80638");
extern const CHBTraceInfo traceE09150e1cB __asm__("d_09d8062c");
extern const char nameE09150e1c[] __asm__("s_099d401c");
extern char creatorE09150e1c[] __asm__("FUN_09150de4");
void staticInitE09150e1c(int initialize, int priority) __asm__("FUN_09150e1c");

void staticInitE09150e1c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09150e1cA, nameE09150e1c);
    if (int c = g)
        eventCreatorInit(&traceE09150e1cB, nameE09150e1c, creatorE09150e1c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09150e1cB);
    if (int c = g)
        eventInfoFini(&traceE09150e1cA);
}

extern const CHBTraceInfo traceE09153d04A __asm__("d_09d80678");
extern const CHBTraceInfo traceE09153d04B __asm__("d_09d8066c");
extern const char nameE09153d04[] __asm__("s_099d4270");
extern char creatorE09153d04[] __asm__("FUN_09153c8c");
void staticInitE09153d04(int initialize, int priority) __asm__("FUN_09153d04");

void staticInitE09153d04(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09153d04A, nameE09153d04);
    if (int c = g)
        eventCreatorInit(&traceE09153d04B, nameE09153d04, creatorE09153d04);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09153d04B);
    if (int c = g)
        eventInfoFini(&traceE09153d04A);
}

extern const CHBTraceInfo traceE091595bcA __asm__("d_09d806c8");
extern const CHBTraceInfo traceE091595bcB __asm__("d_09d806bc");
extern const char nameE091595bc[] __asm__("s_099d4500");
extern char creatorE091595bc[] __asm__("FUN_09159544");
void staticInitE091595bc(int initialize, int priority) __asm__("FUN_091595bc");

void staticInitE091595bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091595bcA, nameE091595bc);
    if (int c = g)
        eventCreatorInit(&traceE091595bcB, nameE091595bc, creatorE091595bc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091595bcB);
    if (int c = g)
        eventInfoFini(&traceE091595bcA);
}

extern const CHBTraceInfo traceE09159c18A __asm__("d_09d806d8");
extern const CHBTraceInfo traceE09159c18B __asm__("d_09d806cc");
extern const char nameE09159c18[] __asm__("s_099d4548");
extern char creatorE09159c18[] __asm__("FUN_09159be0");
void staticInitE09159c18(int initialize, int priority) __asm__("FUN_09159c18");

void staticInitE09159c18(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09159c18A, nameE09159c18);
    if (int c = g)
        eventCreatorInit(&traceE09159c18B, nameE09159c18, creatorE09159c18);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09159c18B);
    if (int c = g)
        eventInfoFini(&traceE09159c18A);
}

extern const CHBTraceInfo traceE0915410cA __asm__("d_09d80688");
extern const CHBTraceInfo traceE0915410cB __asm__("d_09d8067c");
extern const char nameE0915410c[] __asm__("s_099d42c4");
extern char creatorE0915410c[] __asm__("FUN_091540d4");
void staticInitE0915410c(int initialize, int priority) __asm__("FUN_0915410c");

void staticInitE0915410c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0915410cA, nameE0915410c);
    if (int c = g)
        eventCreatorInit(&traceE0915410cB, nameE0915410c, creatorE0915410c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0915410cB);
    if (int c = g)
        eventInfoFini(&traceE0915410cA);
}

extern const CHBTraceInfo traceE0915c3f4A __asm__("d_09d80718");
extern const CHBTraceInfo traceE0915c3f4B __asm__("d_09d8070c");
extern const char nameE0915c3f4[] __asm__("s_099d4740");
extern char creatorE0915c3f4[] __asm__("FUN_0915c37c");
void staticInitE0915c3f4(int initialize, int priority) __asm__("FUN_0915c3f4");

void staticInitE0915c3f4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0915c3f4A, nameE0915c3f4);
    if (int c = g)
        eventCreatorInit(&traceE0915c3f4B, nameE0915c3f4, creatorE0915c3f4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0915c3f4B);
    if (int c = g)
        eventInfoFini(&traceE0915c3f4A);
}

extern const CHBTraceInfo traceE0915c71cA __asm__("d_09d80728");
extern const CHBTraceInfo traceE0915c71cB __asm__("d_09d8071c");
extern const char nameE0915c71c[] __asm__("s_099d4788");
extern char creatorE0915c71c[] __asm__("FUN_0915c6e4");
void staticInitE0915c71c(int initialize, int priority) __asm__("FUN_0915c71c");

void staticInitE0915c71c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0915c71cA, nameE0915c71c);
    if (int c = g)
        eventCreatorInit(&traceE0915c71cB, nameE0915c71c, creatorE0915c71c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0915c71cB);
    if (int c = g)
        eventInfoFini(&traceE0915c71cA);
}

extern const CHBTraceInfo traceE091509b4A __asm__("d_09d80628");
extern const CHBTraceInfo traceE091509b4B __asm__("d_09d8061c");
extern const char nameE091509b4[] __asm__("s_099d3fd4");
extern char creatorE091509b4[] __asm__("FUN_0915093c");
void staticInitE091509b4(int initialize, int priority) __asm__("FUN_091509b4");

void staticInitE091509b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091509b4A, nameE091509b4);
    if (int c = g)
        eventCreatorInit(&traceE091509b4B, nameE091509b4, creatorE091509b4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091509b4B);
    if (int c = g)
        eventInfoFini(&traceE091509b4A);
}

extern const CHBTraceInfo traceE0915fa88A __asm__("d_09d80778");
extern const CHBTraceInfo traceE0915fa88B __asm__("d_09d8076c");
extern const char nameE0915fa88[] __asm__("s_099d4a20");
extern char creatorE0915fa88[] __asm__("FUN_0915fa50");
void staticInitE0915fa88(int initialize, int priority) __asm__("FUN_0915fa88");

void staticInitE0915fa88(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0915fa88A, nameE0915fa88);
    if (int c = g)
        eventCreatorInit(&traceE0915fa88B, nameE0915fa88, creatorE0915fa88);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0915fa88B);
    if (int c = g)
        eventInfoFini(&traceE0915fa88A);
}

extern const CHBTraceInfo traceE0915f700A __asm__("d_09d80768");
extern const CHBTraceInfo traceE0915f700B __asm__("d_09d8075c");
extern const char nameE0915f700[] __asm__("s_099d49d0");
extern char creatorE0915f700[] __asm__("FUN_0915f688");
void staticInitE0915f700(int initialize, int priority) __asm__("FUN_0915f700");

void staticInitE0915f700(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0915f700A, nameE0915f700);
    if (int c = g)
        eventCreatorInit(&traceE0915f700B, nameE0915f700, creatorE0915f700);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0915f700B);
    if (int c = g)
        eventInfoFini(&traceE0915f700A);
}

extern const CHBTraceInfo traceE091638ccA __asm__("d_09d807c8");
extern const CHBTraceInfo traceE091638ccB __asm__("d_09d807bc");
extern const char nameE091638cc[] __asm__("s_099d4d0c");
extern char creatorE091638cc[] __asm__("FUN_09163894");
void staticInitE091638cc(int initialize, int priority) __asm__("FUN_091638cc");

void staticInitE091638cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091638ccA, nameE091638cc);
    if (int c = g)
        eventCreatorInit(&traceE091638ccB, nameE091638cc, creatorE091638cc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091638ccB);
    if (int c = g)
        eventInfoFini(&traceE091638ccA);
}

extern const CHBTraceInfo traceE09166370A __asm__("d_09d80808");
extern const CHBTraceInfo traceE09166370B __asm__("d_09d807fc");
extern const char nameE09166370[] __asm__("s_099d4f68");
extern char creatorE09166370[] __asm__("FUN_091662f8");
void staticInitE09166370(int initialize, int priority) __asm__("FUN_09166370");

void staticInitE09166370(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09166370A, nameE09166370);
    if (int c = g)
        eventCreatorInit(&traceE09166370B, nameE09166370, creatorE09166370);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09166370B);
    if (int c = g)
        eventInfoFini(&traceE09166370A);
}

extern const CHBTraceInfo traceE09166660A __asm__("d_09d80818");
extern const CHBTraceInfo traceE09166660B __asm__("d_09d8080c");
extern const char nameE09166660[] __asm__("s_099d4fbc");
extern char creatorE09166660[] __asm__("FUN_09166628");
void staticInitE09166660(int initialize, int priority) __asm__("FUN_09166660");

void staticInitE09166660(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09166660A, nameE09166660);
    if (int c = g)
        eventCreatorInit(&traceE09166660B, nameE09166660, creatorE09166660);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09166660B);
    if (int c = g)
        eventInfoFini(&traceE09166660A);
}

extern const CHBTraceInfo traceE0916361cA __asm__("d_09d807b8");
extern const CHBTraceInfo traceE0916361cB __asm__("d_09d807ac");
extern const char nameE0916361c[] __asm__("s_099d4cc4");
extern char creatorE0916361c[] __asm__("FUN_091635e4");
void staticInitE0916361c(int initialize, int priority) __asm__("FUN_0916361c");

void staticInitE0916361c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0916361cA, nameE0916361c);
    if (int c = g)
        eventCreatorInit(&traceE0916361cB, nameE0916361c, creatorE0916361c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0916361cB);
    if (int c = g)
        eventInfoFini(&traceE0916361cA);
}

extern const CHBTraceInfo traceE09167e7cA __asm__("d_09d80858");
extern const CHBTraceInfo traceE09167e7cB __asm__("d_09d8084c");
extern const char nameE09167e7c[] __asm__("s_099d5170");
extern char creatorE09167e7c[] __asm__("FUN_09167e04");
void staticInitE09167e7c(int initialize, int priority) __asm__("FUN_09167e7c");

void staticInitE09167e7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09167e7cA, nameE09167e7c);
    if (int c = g)
        eventCreatorInit(&traceE09167e7cB, nameE09167e7c, creatorE09167e7c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09167e7cB);
    if (int c = g)
        eventInfoFini(&traceE09167e7cA);
}

extern const CHBTraceInfo traceE09168094A __asm__("d_09d80868");
extern const CHBTraceInfo traceE09168094B __asm__("d_09d8085c");
extern const char nameE09168094[] __asm__("s_099d51b4");
extern char creatorE09168094[] __asm__("FUN_0916805c");
void staticInitE09168094(int initialize, int priority) __asm__("FUN_09168094");

void staticInitE09168094(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09168094A, nameE09168094);
    if (int c = g)
        eventCreatorInit(&traceE09168094B, nameE09168094, creatorE09168094);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09168094B);
    if (int c = g)
        eventInfoFini(&traceE09168094A);
}

extern const CHBTraceInfo traceE0916cb24A __asm__("d_09d808b8");
extern const CHBTraceInfo traceE0916cb24B __asm__("d_09d808ac");
extern const char nameE0916cb24[] __asm__("s_099d542c");
extern char creatorE0916cb24[] __asm__("FUN_0916caec");
void staticInitE0916cb24(int initialize, int priority) __asm__("FUN_0916cb24");

void staticInitE0916cb24(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0916cb24A, nameE0916cb24);
    if (int c = g)
        eventCreatorInit(&traceE0916cb24B, nameE0916cb24, creatorE0916cb24);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0916cb24B);
    if (int c = g)
        eventInfoFini(&traceE0916cb24A);
}

extern const CHBTraceInfo traceE09170ce4A __asm__("d_09d80908");
extern const CHBTraceInfo traceE09170ce4B __asm__("d_09d808fc");
extern const char nameE09170ce4[] __asm__("s_099d5700");
extern char creatorE09170ce4[] __asm__("FUN_09170cac");
void staticInitE09170ce4(int initialize, int priority) __asm__("FUN_09170ce4");

void staticInitE09170ce4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09170ce4A, nameE09170ce4);
    if (int c = g)
        eventCreatorInit(&traceE09170ce4B, nameE09170ce4, creatorE09170ce4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09170ce4B);
    if (int c = g)
        eventInfoFini(&traceE09170ce4A);
}

extern const CHBTraceInfo traceE0917327cA __asm__("d_09d80948");
extern const CHBTraceInfo traceE0917327cB __asm__("d_09d8093c");
extern const char nameE0917327c[] __asm__("s_099d58fc");
extern char creatorE0917327c[] __asm__("FUN_09173204");
void staticInitE0917327c(int initialize, int priority) __asm__("FUN_0917327c");

void staticInitE0917327c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0917327cA, nameE0917327c);
    if (int c = g)
        eventCreatorInit(&traceE0917327cB, nameE0917327c, creatorE0917327c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0917327cB);
    if (int c = g)
        eventInfoFini(&traceE0917327cA);
}

extern const CHBTraceInfo traceE0917457cA __asm__("d_09d80998");
extern const CHBTraceInfo traceE0917457cB __asm__("d_09d8098c");
extern const char nameE0917457c[] __asm__("s_099d5b04");
extern char creatorE0917457c[] __asm__("FUN_09174504");
void staticInitE0917457c(int initialize, int priority) __asm__("FUN_0917457c");

void staticInitE0917457c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0917457cA, nameE0917457c);
    if (int c = g)
        eventCreatorInit(&traceE0917457cB, nameE0917457c, creatorE0917457c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0917457cB);
    if (int c = g)
        eventInfoFini(&traceE0917457cA);
}

extern const CHBTraceInfo traceE091764c8A __asm__("d_09d809e8");
extern const CHBTraceInfo traceE091764c8B __asm__("d_09d809dc");
extern const char nameE091764c8[] __asm__("s_099d5d04");
extern char creatorE091764c8[] __asm__("FUN_09176450");
void staticInitE091764c8(int initialize, int priority) __asm__("FUN_091764c8");

void staticInitE091764c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091764c8A, nameE091764c8);
    if (int c = g)
        eventCreatorInit(&traceE091764c8B, nameE091764c8, creatorE091764c8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091764c8B);
    if (int c = g)
        eventInfoFini(&traceE091764c8A);
}

extern const CHBTraceInfo traceE091766bcA __asm__("d_09d809f8");
extern const CHBTraceInfo traceE091766bcB __asm__("d_09d809ec");
extern const char nameE091766bc[] __asm__("s_099d5d50");
extern char creatorE091766bc[] __asm__("FUN_09176684");
void staticInitE091766bc(int initialize, int priority) __asm__("FUN_091766bc");

void staticInitE091766bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091766bcA, nameE091766bc);
    if (int c = g)
        eventCreatorInit(&traceE091766bcB, nameE091766bc, creatorE091766bc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091766bcB);
    if (int c = g)
        eventInfoFini(&traceE091766bcA);
}

extern const CHBTraceInfo traceE09173834A __asm__("d_09d80958");
extern const CHBTraceInfo traceE09173834B __asm__("d_09d8094c");
extern const char nameE09173834[] __asm__("s_099d5964");
extern char creatorE09173834[] __asm__("FUN_091737fc");
void staticInitE09173834(int initialize, int priority) __asm__("FUN_09173834");

void staticInitE09173834(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09173834A, nameE09173834);
    if (int c = g)
        eventCreatorInit(&traceE09173834B, nameE09173834, creatorE09173834);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09173834B);
    if (int c = g)
        eventInfoFini(&traceE09173834A);
}

extern const CHBTraceInfo traceE09178f38A __asm__("d_09d80a48");
extern const CHBTraceInfo traceE09178f38B __asm__("d_09d80a3c");
extern const char nameE09178f38[] __asm__("s_099d6050");
extern char creatorE09178f38[] __asm__("FUN_09178f00");
void staticInitE09178f38(int initialize, int priority) __asm__("FUN_09178f38");

void staticInitE09178f38(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09178f38A, nameE09178f38);
    if (int c = g)
        eventCreatorInit(&traceE09178f38B, nameE09178f38, creatorE09178f38);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09178f38B);
    if (int c = g)
        eventInfoFini(&traceE09178f38A);
}

extern const CHBTraceInfo traceE09178a90A __asm__("d_09d80a38");
extern const CHBTraceInfo traceE09178a90B __asm__("d_09d80a2c");
extern const char nameE09178a90[] __asm__("s_099d6004");
extern char creatorE09178a90[] __asm__("FUN_09178a18");
void staticInitE09178a90(int initialize, int priority) __asm__("FUN_09178a90");

void staticInitE09178a90(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09178a90A, nameE09178a90);
    if (int c = g)
        eventCreatorInit(&traceE09178a90B, nameE09178a90, creatorE09178a90);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09178a90B);
    if (int c = g)
        eventInfoFini(&traceE09178a90A);
}

extern const CHBTraceInfo traceE0917482cA __asm__("d_09d809a8");
extern const CHBTraceInfo traceE0917482cB __asm__("d_09d8099c");
extern const char nameE0917482c[] __asm__("s_099d5b58");
extern char creatorE0917482c[] __asm__("FUN_091747f4");
void staticInitE0917482c(int initialize, int priority) __asm__("FUN_0917482c");

void staticInitE0917482c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0917482cA, nameE0917482c);
    if (int c = g)
        eventCreatorInit(&traceE0917482cB, nameE0917482c, creatorE0917482c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0917482cB);
    if (int c = g)
        eventInfoFini(&traceE0917482cA);
}

extern const CHBTraceInfo traceE091798d4A __asm__("d_09d80a60");
extern const CHBTraceInfo traceE091798d4B __asm__("d_09d80a54");
extern const char nameE091798d4[] __asm__("s_099d60f0");
extern char creatorE091798d4[] __asm__("FUN_0917985c");
void staticInitE091798d4(int initialize, int priority) __asm__("FUN_091798d4");

void staticInitE091798d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091798d4A, nameE091798d4);
    if (int c = g)
        eventCreatorInit(&traceE091798d4B, nameE091798d4, creatorE091798d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091798d4B);
    if (int c = g)
        eventInfoFini(&traceE091798d4A);
}

extern const CHBTraceInfo traceE0917c5c8A __asm__("d_09d80ab0");
extern const CHBTraceInfo traceE0917c5c8B __asm__("d_09d80aa4");
extern const char nameE0917c5c8[] __asm__("s_099d64dc");
extern char creatorE0917c5c8[] __asm__("FUN_0917c550");
void staticInitE0917c5c8(int initialize, int priority) __asm__("FUN_0917c5c8");

void staticInitE0917c5c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0917c5c8A, nameE0917c5c8);
    if (int c = g)
        eventCreatorInit(&traceE0917c5c8B, nameE0917c5c8, creatorE0917c5c8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0917c5c8B);
    if (int c = g)
        eventInfoFini(&traceE0917c5c8A);
}

extern const CHBTraceInfo traceE0917cbc4A __asm__("d_09d80ac0");
extern const CHBTraceInfo traceE0917cbc4B __asm__("d_09d80ab4");
extern const char nameE0917cbc4[] __asm__("s_099d6550");
extern char creatorE0917cbc4[] __asm__("FUN_0917cb8c");
void staticInitE0917cbc4(int initialize, int priority) __asm__("FUN_0917cbc4");

void staticInitE0917cbc4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0917cbc4A, nameE0917cbc4);
    if (int c = g)
        eventCreatorInit(&traceE0917cbc4B, nameE0917cbc4, creatorE0917cbc4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0917cbc4B);
    if (int c = g)
        eventInfoFini(&traceE0917cbc4A);
}

extern const CHBTraceInfo traceE09179be4A __asm__("d_09d80a70");
extern const CHBTraceInfo traceE09179be4B __asm__("d_09d80a64");
extern const char nameE09179be4[] __asm__("s_099d6134");
extern char creatorE09179be4[] __asm__("FUN_09179bac");
void staticInitE09179be4(int initialize, int priority) __asm__("FUN_09179be4");

void staticInitE09179be4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09179be4A, nameE09179be4);
    if (int c = g)
        eventCreatorInit(&traceE09179be4B, nameE09179be4, creatorE09179be4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09179be4B);
    if (int c = g)
        eventInfoFini(&traceE09179be4A);
}

extern const CHBTraceInfo traceE0917d7ecA __asm__("d_09d80b00");
extern const CHBTraceInfo traceE0917d7ecB __asm__("d_09d80af4");
extern const char nameE0917d7ec[] __asm__("s_099d66a4");
extern char creatorE0917d7ec[] __asm__("FUN_0917d774");
void staticInitE0917d7ec(int initialize, int priority) __asm__("FUN_0917d7ec");

void staticInitE0917d7ec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0917d7ecA, nameE0917d7ec);
    if (int c = g)
        eventCreatorInit(&traceE0917d7ecB, nameE0917d7ec, creatorE0917d7ec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0917d7ecB);
    if (int c = g)
        eventInfoFini(&traceE0917d7ecA);
}

extern const CHBTraceInfo traceE0917f360A __asm__("d_09d80b50");
extern const CHBTraceInfo traceE0917f360B __asm__("d_09d80b44");
extern const char nameE0917f360[] __asm__("s_099d693c");
extern char creatorE0917f360[] __asm__("FUN_0917f328");
void staticInitE0917f360(int initialize, int priority) __asm__("FUN_0917f360");

void staticInitE0917f360(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0917f360A, nameE0917f360);
    if (int c = g)
        eventCreatorInit(&traceE0917f360B, nameE0917f360, creatorE0917f360);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0917f360B);
    if (int c = g)
        eventInfoFini(&traceE0917f360A);
}

extern const CHBTraceInfo traceE0917d9e0A __asm__("d_09d80b10");
extern const CHBTraceInfo traceE0917d9e0B __asm__("d_09d80b04");
extern const char nameE0917d9e0[] __asm__("s_099d66f0");
extern char creatorE0917d9e0[] __asm__("FUN_0917d9a8");
void staticInitE0917d9e0(int initialize, int priority) __asm__("FUN_0917d9e0");

void staticInitE0917d9e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0917d9e0A, nameE0917d9e0);
    if (int c = g)
        eventCreatorInit(&traceE0917d9e0B, nameE0917d9e0, creatorE0917d9e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0917d9e0B);
    if (int c = g)
        eventInfoFini(&traceE0917d9e0A);
}

extern const CHBTraceInfo traceE0918083cA __asm__("d_09d80bb0");
extern const CHBTraceInfo traceE0918083cB __asm__("d_09d80ba4");
extern const char nameE0918083c[] __asm__("s_099d6bac");
extern char creatorE0918083c[] __asm__("FUN_09180804");
void staticInitE0918083c(int initialize, int priority) __asm__("FUN_0918083c");

void staticInitE0918083c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0918083cA, nameE0918083c);
    if (int c = g)
        eventCreatorInit(&traceE0918083cB, nameE0918083c, creatorE0918083c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0918083cB);
    if (int c = g)
        eventInfoFini(&traceE0918083cA);
}

extern const CHBTraceInfo traceE0917f880A __asm__("d_09d80b60");
extern const CHBTraceInfo traceE0917f880B __asm__("d_09d80b54");
extern const char nameE0917f880[] __asm__("s_099d6990");
extern char creatorE0917f880[] __asm__("FUN_0917f848");
void staticInitE0917f880(int initialize, int priority) __asm__("FUN_0917f880");

void staticInitE0917f880(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0917f880A, nameE0917f880);
    if (int c = g)
        eventCreatorInit(&traceE0917f880B, nameE0917f880, creatorE0917f880);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0917f880B);
    if (int c = g)
        eventInfoFini(&traceE0917f880A);
}

extern const CHBTraceInfo traceE091820e8A __asm__("d_09d80bf0");
extern const CHBTraceInfo traceE091820e8B __asm__("d_09d80be4");
extern const char nameE091820e8[] __asm__("s_099d6dd0");
extern char creatorE091820e8[] __asm__("FUN_091820b0");
void staticInitE091820e8(int initialize, int priority) __asm__("FUN_091820e8");

void staticInitE091820e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091820e8A, nameE091820e8);
    if (int c = g)
        eventCreatorInit(&traceE091820e8B, nameE091820e8, creatorE091820e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091820e8B);
    if (int c = g)
        eventInfoFini(&traceE091820e8A);
}

extern const CHBTraceInfo traceE09180550A __asm__("d_09d80ba0");
extern const CHBTraceInfo traceE09180550B __asm__("d_09d80b94");
extern const char nameE09180550[] __asm__("s_099d6b50");
extern char creatorE09180550[] __asm__("FUN_091804d8");
void staticInitE09180550(int initialize, int priority) __asm__("FUN_09180550");

void staticInitE09180550(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09180550A, nameE09180550);
    if (int c = g)
        eventCreatorInit(&traceE09180550B, nameE09180550, creatorE09180550);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09180550B);
    if (int c = g)
        eventInfoFini(&traceE09180550A);
}

extern const CHBTraceInfo traceE09182454A __asm__("d_09d80c00");
extern const CHBTraceInfo traceE09182454B __asm__("d_09d80bf4");
extern const char nameE09182454[] __asm__("s_099d6e38");
extern char creatorE09182454[] __asm__("FUN_0918241c");
void staticInitE09182454(int initialize, int priority) __asm__("FUN_09182454");

void staticInitE09182454(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09182454A, nameE09182454);
    if (int c = g)
        eventCreatorInit(&traceE09182454B, nameE09182454, creatorE09182454);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09182454B);
    if (int c = g)
        eventInfoFini(&traceE09182454A);
}

extern const CHBTraceInfo traceE09187de8A __asm__("d_09d80c40");
extern const CHBTraceInfo traceE09187de8B __asm__("d_09d80c34");
extern const char nameE09187de8[] __asm__("s_099d7158");
extern char creatorE09187de8[] __asm__("FUN_09187ae4");
void staticInitE09187de8(int initialize, int priority) __asm__("FUN_09187de8");

void staticInitE09187de8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09187de8A, nameE09187de8);
    if (int c = g)
        eventCreatorInit(&traceE09187de8B, nameE09187de8, creatorE09187de8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09187de8B);
    if (int c = g)
        eventInfoFini(&traceE09187de8A);
}

extern const CHBTraceInfo traceE091884bcA __asm__("d_09d80c50");
extern const CHBTraceInfo traceE091884bcB __asm__("d_09d80c44");
extern const char nameE091884bc[] __asm__("s_099d71b4");
extern char creatorE091884bc[] __asm__("FUN_09188484");
void staticInitE091884bc(int initialize, int priority) __asm__("FUN_091884bc");

void staticInitE091884bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091884bcA, nameE091884bc);
    if (int c = g)
        eventCreatorInit(&traceE091884bcB, nameE091884bc, creatorE091884bc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091884bcB);
    if (int c = g)
        eventInfoFini(&traceE091884bcA);
}

extern const CHBTraceInfo traceE091897ecA __asm__("d_09d80c90");
extern const CHBTraceInfo traceE091897ecB __asm__("d_09d80c84");
extern const char nameE091897ec[] __asm__("s_099d7340");
extern char creatorE091897ec[] __asm__("FUN_09189774");
void staticInitE091897ec(int initialize, int priority) __asm__("FUN_091897ec");

void staticInitE091897ec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091897ecA, nameE091897ec);
    if (int c = g)
        eventCreatorInit(&traceE091897ecB, nameE091897ec, creatorE091897ec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091897ecB);
    if (int c = g)
        eventInfoFini(&traceE091897ecA);
}

extern const CHBTraceInfo traceE09189ac4A __asm__("d_09d80ca0");
extern const CHBTraceInfo traceE09189ac4B __asm__("d_09d80c94");
extern const char nameE09189ac4[] __asm__("s_099d738c");
extern char creatorE09189ac4[] __asm__("FUN_09189a8c");
void staticInitE09189ac4(int initialize, int priority) __asm__("FUN_09189ac4");

void staticInitE09189ac4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09189ac4A, nameE09189ac4);
    if (int c = g)
        eventCreatorInit(&traceE09189ac4B, nameE09189ac4, creatorE09189ac4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09189ac4B);
    if (int c = g)
        eventInfoFini(&traceE09189ac4A);
}

extern const CHBTraceInfo traceE0918abfcA __asm__("d_09d80ce0");
extern const CHBTraceInfo traceE0918abfcB __asm__("d_09d80cd4");
extern const char nameE0918abfc[] __asm__("s_099d7500");
extern char creatorE0918abfc[] __asm__("FUN_0918ab84");
void staticInitE0918abfc(int initialize, int priority) __asm__("FUN_0918abfc");

void staticInitE0918abfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0918abfcA, nameE0918abfc);
    if (int c = g)
        eventCreatorInit(&traceE0918abfcB, nameE0918abfc, creatorE0918abfc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0918abfcB);
    if (int c = g)
        eventInfoFini(&traceE0918abfcA);
}

extern const CHBTraceInfo traceE0918c0acA __asm__("d_09d80d30");
extern const CHBTraceInfo traceE0918c0acB __asm__("d_09d80d24");
extern const char nameE0918c0ac[] __asm__("s_099d76d0");
extern char creatorE0918c0ac[] __asm__("FUN_0918c034");
void staticInitE0918c0ac(int initialize, int priority) __asm__("FUN_0918c0ac");

void staticInitE0918c0ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0918c0acA, nameE0918c0ac);
    if (int c = g)
        eventCreatorInit(&traceE0918c0acB, nameE0918c0ac, creatorE0918c0ac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0918c0acB);
    if (int c = g)
        eventInfoFini(&traceE0918c0acA);
}

extern const CHBTraceInfo traceE0918c2c4A __asm__("d_09d80d40");
extern const CHBTraceInfo traceE0918c2c4B __asm__("d_09d80d34");
extern const char nameE0918c2c4[] __asm__("s_099d771c");
extern char creatorE0918c2c4[] __asm__("FUN_0918c28c");
void staticInitE0918c2c4(int initialize, int priority) __asm__("FUN_0918c2c4");

void staticInitE0918c2c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0918c2c4A, nameE0918c2c4);
    if (int c = g)
        eventCreatorInit(&traceE0918c2c4B, nameE0918c2c4, creatorE0918c2c4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0918c2c4B);
    if (int c = g)
        eventInfoFini(&traceE0918c2c4A);
}

extern const CHBTraceInfo traceE0918aeacA __asm__("d_09d80cf0");
extern const CHBTraceInfo traceE0918aeacB __asm__("d_09d80ce4");
extern const char nameE0918aeac[] __asm__("s_099d754c");
extern char creatorE0918aeac[] __asm__("FUN_0918ae74");
void staticInitE0918aeac(int initialize, int priority) __asm__("FUN_0918aeac");

void staticInitE0918aeac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0918aeacA, nameE0918aeac);
    if (int c = g)
        eventCreatorInit(&traceE0918aeacB, nameE0918aeac, creatorE0918aeac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0918aeacB);
    if (int c = g)
        eventInfoFini(&traceE0918aeacA);
}

extern const CHBTraceInfo traceE0918eaf8A __asm__("d_09d80d90");
extern const CHBTraceInfo traceE0918eaf8B __asm__("d_09d80d84");
extern const char nameE0918eaf8[] __asm__("s_099d790c");
extern char creatorE0918eaf8[] __asm__("FUN_0918eac0");
void staticInitE0918eaf8(int initialize, int priority) __asm__("FUN_0918eaf8");

void staticInitE0918eaf8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0918eaf8A, nameE0918eaf8);
    if (int c = g)
        eventCreatorInit(&traceE0918eaf8B, nameE0918eaf8, creatorE0918eaf8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0918eaf8B);
    if (int c = g)
        eventInfoFini(&traceE0918eaf8A);
}

extern const CHBTraceInfo traceE0918e6f4A __asm__("d_09d80d80");
extern const CHBTraceInfo traceE0918e6f4B __asm__("d_09d80d74");
extern const char nameE0918e6f4[] __asm__("s_099d78c4");
extern char creatorE0918e6f4[] __asm__("FUN_0918e5c4");
void staticInitE0918e6f4(int initialize, int priority) __asm__("FUN_0918e6f4");

void staticInitE0918e6f4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0918e6f4A, nameE0918e6f4);
    if (int c = g)
        eventCreatorInit(&traceE0918e6f4B, nameE0918e6f4, creatorE0918e6f4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0918e6f4B);
    if (int c = g)
        eventInfoFini(&traceE0918e6f4A);
}

extern const CHBTraceInfo traceE09192a48A __asm__("d_09d80dd0");
extern const CHBTraceInfo traceE09192a48B __asm__("d_09d80dc4");
extern const char nameE09192a48[] __asm__("s_099d7b94");
extern char creatorE09192a48[] __asm__("FUN_091927c0");
void staticInitE09192a48(int initialize, int priority) __asm__("FUN_09192a48");

void staticInitE09192a48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09192a48A, nameE09192a48);
    if (int c = g)
        eventCreatorInit(&traceE09192a48B, nameE09192a48, creatorE09192a48);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09192a48B);
    if (int c = g)
        eventInfoFini(&traceE09192a48A);
}

extern const CHBTraceInfo traceE09192f5cA __asm__("d_09d80de0");
extern const CHBTraceInfo traceE09192f5cB __asm__("d_09d80dd4");
extern const char nameE09192f5c[] __asm__("s_099d7c00");
extern char creatorE09192f5c[] __asm__("FUN_09192f24");
void staticInitE09192f5c(int initialize, int priority) __asm__("FUN_09192f5c");

void staticInitE09192f5c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09192f5cA, nameE09192f5c);
    if (int c = g)
        eventCreatorInit(&traceE09192f5cB, nameE09192f5c, creatorE09192f5c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09192f5cB);
    if (int c = g)
        eventInfoFini(&traceE09192f5cA);
}

extern const CHBTraceInfo traceE09194494A __asm__("d_09d80e30");
extern const CHBTraceInfo traceE09194494B __asm__("d_09d80e24");
extern const char nameE09194494[] __asm__("s_099d7e08");
extern char creatorE09194494[] __asm__("FUN_0919445c");
void staticInitE09194494(int initialize, int priority) __asm__("FUN_09194494");

void staticInitE09194494(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09194494A, nameE09194494);
    if (int c = g)
        eventCreatorInit(&traceE09194494B, nameE09194494, creatorE09194494);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09194494B);
    if (int c = g)
        eventInfoFini(&traceE09194494A);
}

extern const CHBTraceInfo traceE09195fe4A __asm__("d_09d80e70");
extern const CHBTraceInfo traceE09195fe4B __asm__("d_09d80e64");
extern const char nameE09195fe4[] __asm__("s_099d7ff0");
extern char creatorE09195fe4[] __asm__("FUN_09195fac");
void staticInitE09195fe4(int initialize, int priority) __asm__("FUN_09195fe4");

void staticInitE09195fe4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09195fe4A, nameE09195fe4);
    if (int c = g)
        eventCreatorInit(&traceE09195fe4B, nameE09195fe4, creatorE09195fe4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09195fe4B);
    if (int c = g)
        eventInfoFini(&traceE09195fe4A);
}

extern const CHBTraceInfo traceE091962d4A __asm__("d_09d80e80");
extern const CHBTraceInfo traceE091962d4B __asm__("d_09d80e74");
extern const char nameE091962d4[] __asm__("s_099d8038");
extern char creatorE091962d4[] __asm__("FUN_0919629c");
void staticInitE091962d4(int initialize, int priority) __asm__("FUN_091962d4");

void staticInitE091962d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091962d4A, nameE091962d4);
    if (int c = g)
        eventCreatorInit(&traceE091962d4B, nameE091962d4, creatorE091962d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091962d4B);
    if (int c = g)
        eventInfoFini(&traceE091962d4A);
}

extern const CHBTraceInfo traceE09196918A __asm__("d_09d80e98");
extern const CHBTraceInfo traceE09196918B __asm__("d_09d80e8c");
extern const char nameE09196918[] __asm__("s_099d80ec");
extern char creatorE09196918[] __asm__("FUN_091968a0");
void staticInitE09196918(int initialize, int priority) __asm__("FUN_09196918");

void staticInitE09196918(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09196918A, nameE09196918);
    if (int c = g)
        eventCreatorInit(&traceE09196918B, nameE09196918, creatorE09196918);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09196918B);
    if (int c = g)
        eventInfoFini(&traceE09196918A);
}

extern const CHBTraceInfo traceE091941e4A __asm__("d_09d80e20");
extern const CHBTraceInfo traceE091941e4B __asm__("d_09d80e14");
extern const char nameE091941e4[] __asm__("s_099d7db4");
extern char creatorE091941e4[] __asm__("FUN_0919416c");
void staticInitE091941e4(int initialize, int priority) __asm__("FUN_091941e4");

void staticInitE091941e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091941e4A, nameE091941e4);
    if (int c = g)
        eventCreatorInit(&traceE091941e4B, nameE091941e4, creatorE091941e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091941e4B);
    if (int c = g)
        eventInfoFini(&traceE091941e4A);
}

extern const CHBTraceInfo traceE09197d80A __asm__("d_09d80ee8");
extern const CHBTraceInfo traceE09197d80B __asm__("d_09d80edc");
extern const char nameE09197d80[] __asm__("s_099d8300");
extern char creatorE09197d80[] __asm__("FUN_09197d08");
void staticInitE09197d80(int initialize, int priority) __asm__("FUN_09197d80");

void staticInitE09197d80(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09197d80A, nameE09197d80);
    if (int c = g)
        eventCreatorInit(&traceE09197d80B, nameE09197d80, creatorE09197d80);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09197d80B);
    if (int c = g)
        eventInfoFini(&traceE09197d80A);
}

extern const CHBTraceInfo traceE091980dcA __asm__("d_09d80ef8");
extern const CHBTraceInfo traceE091980dcB __asm__("d_09d80eec");
extern const char nameE091980dc[] __asm__("s_099d8350");
extern char creatorE091980dc[] __asm__("FUN_091980a4");
void staticInitE091980dc(int initialize, int priority) __asm__("FUN_091980dc");

void staticInitE091980dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091980dcA, nameE091980dc);
    if (int c = g)
        eventCreatorInit(&traceE091980dcB, nameE091980dc, creatorE091980dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091980dcB);
    if (int c = g)
        eventInfoFini(&traceE091980dcA);
}

extern const CHBTraceInfo traceE09196b0cA __asm__("d_09d80ea8");
extern const CHBTraceInfo traceE09196b0cB __asm__("d_09d80e9c");
extern const char nameE09196b0c[] __asm__("s_099d8144");
extern char creatorE09196b0c[] __asm__("FUN_09196ad4");
void staticInitE09196b0c(int initialize, int priority) __asm__("FUN_09196b0c");

void staticInitE09196b0c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE09196b0cA, nameE09196b0c);
    if (int c = g)
        eventCreatorInit(&traceE09196b0cB, nameE09196b0c, creatorE09196b0c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE09196b0cB);
    if (int c = g)
        eventInfoFini(&traceE09196b0cA);
}

extern const CHBTraceInfo traceE091992d4A __asm__("d_09d80f38");
extern const CHBTraceInfo traceE091992d4B __asm__("d_09d80f2c");
extern const char nameE091992d4[] __asm__("s_099d84d0");
extern char creatorE091992d4[] __asm__("FUN_0919925c");
void staticInitE091992d4(int initialize, int priority) __asm__("FUN_091992d4");

void staticInitE091992d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091992d4A, nameE091992d4);
    if (int c = g)
        eventCreatorInit(&traceE091992d4B, nameE091992d4, creatorE091992d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091992d4B);
    if (int c = g)
        eventInfoFini(&traceE091992d4A);
}

extern const CHBTraceInfo traceE0919b340A __asm__("d_09d80f88");
extern const CHBTraceInfo traceE0919b340B __asm__("d_09d80f7c");
extern const char nameE0919b340[] __asm__("s_099d8728");
extern char creatorE0919b340[] __asm__("FUN_0919b2c8");
void staticInitE0919b340(int initialize, int priority) __asm__("FUN_0919b340");

void staticInitE0919b340(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0919b340A, nameE0919b340);
    if (int c = g)
        eventCreatorInit(&traceE0919b340B, nameE0919b340, creatorE0919b340);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0919b340B);
    if (int c = g)
        eventInfoFini(&traceE0919b340A);
}

extern const CHBTraceInfo traceE0919b654A __asm__("d_09d80f98");
extern const CHBTraceInfo traceE0919b654B __asm__("d_09d80f8c");
extern const char nameE0919b654[] __asm__("s_099d8774");
extern char creatorE0919b654[] __asm__("FUN_0919b61c");
void staticInitE0919b654(int initialize, int priority) __asm__("FUN_0919b654");

void staticInitE0919b654(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0919b654A, nameE0919b654);
    if (int c = g)
        eventCreatorInit(&traceE0919b654B, nameE0919b654, creatorE0919b654);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0919b654B);
    if (int c = g)
        eventInfoFini(&traceE0919b654A);
}

extern const CHBTraceInfo traceE091995e4A __asm__("d_09d80f48");
extern const CHBTraceInfo traceE091995e4B __asm__("d_09d80f3c");
extern const char nameE091995e4[] __asm__("s_099d8518");
extern char creatorE091995e4[] __asm__("FUN_091995ac");
void staticInitE091995e4(int initialize, int priority) __asm__("FUN_091995e4");

void staticInitE091995e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091995e4A, nameE091995e4);
    if (int c = g)
        eventCreatorInit(&traceE091995e4B, nameE091995e4, creatorE091995e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091995e4B);
    if (int c = g)
        eventInfoFini(&traceE091995e4A);
}

extern const CHBTraceInfo traceE0919dda8A __asm__("d_09d80fe0");
extern const CHBTraceInfo traceE0919dda8B __asm__("d_09d80fd4");
extern const char nameE0919dda8[] __asm__("s_099d8a78");
extern char creatorE0919dda8[] __asm__("FUN_0919dd30");
void staticInitE0919dda8(int initialize, int priority) __asm__("FUN_0919dda8");

void staticInitE0919dda8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0919dda8A, nameE0919dda8);
    if (int c = g)
        eventCreatorInit(&traceE0919dda8B, nameE0919dda8, creatorE0919dda8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0919dda8B);
    if (int c = g)
        eventInfoFini(&traceE0919dda8A);
}

extern const CHBTraceInfo traceE0919dfc0A __asm__("d_09d80ff0");
extern const CHBTraceInfo traceE0919dfc0B __asm__("d_09d80fe4");
extern const char nameE0919dfc0[] __asm__("s_099d8ac8");
extern char creatorE0919dfc0[] __asm__("FUN_0919df88");
void staticInitE0919dfc0(int initialize, int priority) __asm__("FUN_0919dfc0");

void staticInitE0919dfc0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0919dfc0A, nameE0919dfc0);
    if (int c = g)
        eventCreatorInit(&traceE0919dfc0B, nameE0919dfc0, creatorE0919dfc0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0919dfc0B);
    if (int c = g)
        eventInfoFini(&traceE0919dfc0A);
}

extern const CHBTraceInfo traceE091a1a20A __asm__("d_09d81040");
extern const CHBTraceInfo traceE091a1a20B __asm__("d_09d81034");
extern const char nameE091a1a20[] __asm__("s_099d8edc");
extern char creatorE091a1a20[] __asm__("FUN_091a19e8");
void staticInitE091a1a20(int initialize, int priority) __asm__("FUN_091a1a20");

void staticInitE091a1a20(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091a1a20A, nameE091a1a20);
    if (int c = g)
        eventCreatorInit(&traceE091a1a20B, nameE091a1a20, creatorE091a1a20);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091a1a20B);
    if (int c = g)
        eventInfoFini(&traceE091a1a20A);
}

extern const CHBTraceInfo traceE091a15f0A __asm__("d_09d81030");
extern const CHBTraceInfo traceE091a15f0B __asm__("d_09d81024");
extern const char nameE091a15f0[] __asm__("s_099d8e70");
extern char creatorE091a15f0[] __asm__("FUN_091a1494");
void staticInitE091a15f0(int initialize, int priority) __asm__("FUN_091a15f0");

void staticInitE091a15f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091a15f0A, nameE091a15f0);
    if (int c = g)
        eventCreatorInit(&traceE091a15f0B, nameE091a15f0, creatorE091a15f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091a15f0B);
    if (int c = g)
        eventInfoFini(&traceE091a15f0A);
}

extern const CHBTraceInfo traceE091a5964A __asm__("d_09d810d8");
extern const CHBTraceInfo traceE091a5964B __asm__("d_09d810cc");
extern const char nameE091a5964[] __asm__("s_099d9358");
extern char creatorE091a5964[] __asm__("FUN_091a58ec");
void staticInitE091a5964(int initialize, int priority) __asm__("FUN_091a5964");

void staticInitE091a5964(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091a5964A, nameE091a5964);
    if (int c = g)
        eventCreatorInit(&traceE091a5964B, nameE091a5964, creatorE091a5964);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091a5964B);
    if (int c = g)
        eventInfoFini(&traceE091a5964A);
}

extern const CHBTraceInfo traceE091a475cA __asm__("d_09d81098");
extern const CHBTraceInfo traceE091a475cB __asm__("d_09d8108c");
extern const char nameE091a475c[] __asm__("s_099d91a4");
extern char creatorE091a475c[] __asm__("FUN_091a4724");
void staticInitE091a475c(int initialize, int priority) __asm__("FUN_091a475c");

void staticInitE091a475c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091a475cA, nameE091a475c);
    if (int c = g)
        eventCreatorInit(&traceE091a475cB, nameE091a475c, creatorE091a475c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091a475cB);
    if (int c = g)
        eventInfoFini(&traceE091a475cA);
}

extern const CHBTraceInfo traceE091a5c14A __asm__("d_09d810e8");
extern const CHBTraceInfo traceE091a5c14B __asm__("d_09d810dc");
extern const char nameE091a5c14[] __asm__("s_099d93ac");
extern char creatorE091a5c14[] __asm__("FUN_091a5bdc");
void staticInitE091a5c14(int initialize, int priority) __asm__("FUN_091a5c14");

void staticInitE091a5c14(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091a5c14A, nameE091a5c14);
    if (int c = g)
        eventCreatorInit(&traceE091a5c14B, nameE091a5c14, creatorE091a5c14);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091a5c14B);
    if (int c = g)
        eventInfoFini(&traceE091a5c14A);
}

extern const CHBTraceInfo traceE091a9da4A __asm__("d_09d81138");
extern const CHBTraceInfo traceE091a9da4B __asm__("d_09d8112c");
extern const char nameE091a9da4[] __asm__("s_099d96e4");
extern char creatorE091a9da4[] __asm__("FUN_091a9d6c");
void staticInitE091a9da4(int initialize, int priority) __asm__("FUN_091a9da4");

void staticInitE091a9da4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091a9da4A, nameE091a9da4);
    if (int c = g)
        eventCreatorInit(&traceE091a9da4B, nameE091a9da4, creatorE091a9da4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091a9da4B);
    if (int c = g)
        eventInfoFini(&traceE091a9da4A);
}

extern const CHBTraceInfo traceE091a9928A __asm__("d_09d81128");
extern const CHBTraceInfo traceE091a9928B __asm__("d_09d8111c");
extern const char nameE091a9928[] __asm__("s_099d96a0");
extern char creatorE091a9928[] __asm__("FUN_091a9780");
void staticInitE091a9928(int initialize, int priority) __asm__("FUN_091a9928");

void staticInitE091a9928(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091a9928A, nameE091a9928);
    if (int c = g)
        eventCreatorInit(&traceE091a9928B, nameE091a9928, creatorE091a9928);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091a9928B);
    if (int c = g)
        eventInfoFini(&traceE091a9928A);
}

extern const CHBTraceInfo traceE091af7d8A __asm__("d_09d81188");
extern const CHBTraceInfo traceE091af7d8B __asm__("d_09d8117c");
extern const char nameE091af7d8[] __asm__("s_099d9a7c");
extern char creatorE091af7d8[] __asm__("FUN_091af7a0");
void staticInitE091af7d8(int initialize, int priority) __asm__("FUN_091af7d8");

void staticInitE091af7d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091af7d8A, nameE091af7d8);
    if (int c = g)
        eventCreatorInit(&traceE091af7d8B, nameE091af7d8, creatorE091af7d8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091af7d8B);
    if (int c = g)
        eventInfoFini(&traceE091af7d8A);
}

extern const CHBTraceInfo traceE091b0fc8A __asm__("d_09d811c8");
extern const CHBTraceInfo traceE091b0fc8B __asm__("d_09d811bc");
extern const char nameE091b0fc8[] __asm__("s_099d9be0");
extern char creatorE091b0fc8[] __asm__("FUN_091b0f90");
void staticInitE091b0fc8(int initialize, int priority) __asm__("FUN_091b0fc8");

void staticInitE091b0fc8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091b0fc8A, nameE091b0fc8);
    if (int c = g)
        eventCreatorInit(&traceE091b0fc8B, nameE091b0fc8, creatorE091b0fc8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091b0fc8B);
    if (int c = g)
        eventInfoFini(&traceE091b0fc8A);
}

extern const CHBTraceInfo traceE091af3c8A __asm__("d_09d81178");
extern const CHBTraceInfo traceE091af3c8B __asm__("d_09d8116c");
extern const char nameE091af3c8[] __asm__("s_099d9a38");
extern char creatorE091af3c8[] __asm__("FUN_091af350");
void staticInitE091af3c8(int initialize, int priority) __asm__("FUN_091af3c8");

void staticInitE091af3c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091af3c8A, nameE091af3c8);
    if (int c = g)
        eventCreatorInit(&traceE091af3c8B, nameE091af3c8, creatorE091af3c8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091af3c8B);
    if (int c = g)
        eventInfoFini(&traceE091af3c8A);
}

extern const CHBTraceInfo traceE091b66e0A __asm__("d_09d81224");
extern const CHBTraceInfo traceE091b66e0B __asm__("d_09d81218");
extern const char nameE091b66e0[] __asm__("s_099d9fc0");
extern char creatorE091b66e0[] __asm__("FUN_091b6668");
void staticInitE091b66e0(int initialize, int priority) __asm__("FUN_091b66e0");

void staticInitE091b66e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091b66e0A, nameE091b66e0);
    if (int c = g)
        eventCreatorInit(&traceE091b66e0B, nameE091b66e0, creatorE091b66e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091b66e0B);
    if (int c = g)
        eventInfoFini(&traceE091b66e0A);
}

extern const CHBTraceInfo traceE091b130cA __asm__("d_09d811d8");
extern const CHBTraceInfo traceE091b130cB __asm__("d_09d811cc");
extern const char nameE091b130c[] __asm__("s_099d9c24");
extern char creatorE091b130c[] __asm__("FUN_091b12d4");
void staticInitE091b130c(int initialize, int priority) __asm__("FUN_091b130c");

void staticInitE091b130c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091b130cA, nameE091b130c);
    if (int c = g)
        eventCreatorInit(&traceE091b130cB, nameE091b130c, creatorE091b130c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091b130cB);
    if (int c = g)
        eventInfoFini(&traceE091b130cA);
}

extern const CHBTraceInfo traceE091b7d1cA __asm__("d_09d81274");
extern const CHBTraceInfo traceE091b7d1cB __asm__("d_09d81268");
extern const char nameE091b7d1c[] __asm__("s_099da1ec");
extern char creatorE091b7d1c[] __asm__("FUN_091b7ca4");
void staticInitE091b7d1c(int initialize, int priority) __asm__("FUN_091b7d1c");

void staticInitE091b7d1c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091b7d1cA, nameE091b7d1c);
    if (int c = g)
        eventCreatorInit(&traceE091b7d1cB, nameE091b7d1c, creatorE091b7d1c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091b7d1cB);
    if (int c = g)
        eventInfoFini(&traceE091b7d1cA);
}

extern const CHBTraceInfo traceE091b7f10A __asm__("d_09d81284");
extern const CHBTraceInfo traceE091b7f10B __asm__("d_09d81278");
extern const char nameE091b7f10[] __asm__("s_099da23c");
extern char creatorE091b7f10[] __asm__("FUN_091b7ed8");
void staticInitE091b7f10(int initialize, int priority) __asm__("FUN_091b7f10");

void staticInitE091b7f10(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091b7f10A, nameE091b7f10);
    if (int c = g)
        eventCreatorInit(&traceE091b7f10B, nameE091b7f10, creatorE091b7f10);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091b7f10B);
    if (int c = g)
        eventInfoFini(&traceE091b7f10A);
}

extern const CHBTraceInfo traceE091b68d4A __asm__("d_09d81234");
extern const CHBTraceInfo traceE091b68d4B __asm__("d_09d81228");
extern const char nameE091b68d4[] __asm__("s_099da00c");
extern char creatorE091b68d4[] __asm__("FUN_091b689c");
void staticInitE091b68d4(int initialize, int priority) __asm__("FUN_091b68d4");

void staticInitE091b68d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091b68d4A, nameE091b68d4);
    if (int c = g)
        eventCreatorInit(&traceE091b68d4B, nameE091b68d4, creatorE091b68d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091b68d4B);
    if (int c = g)
        eventInfoFini(&traceE091b68d4A);
}

extern const CHBTraceInfo traceE091ba338A __asm__("d_09d812d4");
extern const CHBTraceInfo traceE091ba338B __asm__("d_09d812c8");
extern const char nameE091ba338[] __asm__("s_099da424");
extern char creatorE091ba338[] __asm__("FUN_091ba300");
void staticInitE091ba338(int initialize, int priority) __asm__("FUN_091ba338");

void staticInitE091ba338(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091ba338A, nameE091ba338);
    if (int c = g)
        eventCreatorInit(&traceE091ba338B, nameE091ba338, creatorE091ba338);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091ba338B);
    if (int c = g)
        eventInfoFini(&traceE091ba338A);
}

extern const CHBTraceInfo traceE091bbbb8A __asm__("d_09d81324");
extern const CHBTraceInfo traceE091bbbb8B __asm__("d_09d81318");
extern const char nameE091bbbb8[] __asm__("s_099da640");
extern char creatorE091bbbb8[] __asm__("FUN_091bbb80");
void staticInitE091bbbb8(int initialize, int priority) __asm__("FUN_091bbbb8");

void staticInitE091bbbb8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091bbbb8A, nameE091bbbb8);
    if (int c = g)
        eventCreatorInit(&traceE091bbbb8B, nameE091bbbb8, creatorE091bbbb8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091bbbb8B);
    if (int c = g)
        eventInfoFini(&traceE091bbbb8A);
}

extern const CHBTraceInfo traceE091bea6cA __asm__("d_09d8137c");
extern const CHBTraceInfo traceE091bea6cB __asm__("d_09d81370");
extern const char nameE091bea6c[] __asm__("s_099da8e4");
extern char creatorE091bea6c[] __asm__("FUN_091bea34");
void staticInitE091bea6c(int initialize, int priority) __asm__("FUN_091bea6c");

void staticInitE091bea6c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091bea6cA, nameE091bea6c);
    if (int c = g)
        eventCreatorInit(&traceE091bea6cB, nameE091bea6c, creatorE091bea6c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091bea6cB);
    if (int c = g)
        eventInfoFini(&traceE091bea6cA);
}

extern const CHBTraceInfo traceE091be79cA __asm__("d_09d8136c");
extern const CHBTraceInfo traceE091be79cB __asm__("d_09d81360");
extern const char nameE091be79c[] __asm__("s_099da894");
extern char creatorE091be79c[] __asm__("FUN_091be724");
void staticInitE091be79c(int initialize, int priority) __asm__("FUN_091be79c");

void staticInitE091be79c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091be79cA, nameE091be79c);
    if (int c = g)
        eventCreatorInit(&traceE091be79cB, nameE091be79c, creatorE091be79c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091be79cB);
    if (int c = g)
        eventInfoFini(&traceE091be79cA);
}

extern const CHBTraceInfo traceE091c5b10A __asm__("d_09d8140c");
extern const CHBTraceInfo traceE091c5b10B __asm__("d_09d81400");
extern const char nameE091c5b10[] __asm__("s_099dae48");
extern char creatorE091c5b10[] __asm__("FUN_091c59ac");
void staticInitE091c5b10(int initialize, int priority) __asm__("FUN_091c5b10");

void staticInitE091c5b10(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091c5b10A, nameE091c5b10);
    if (int c = g)
        eventCreatorInit(&traceE091c5b10B, nameE091c5b10, creatorE091c5b10);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091c5b10B);
    if (int c = g)
        eventInfoFini(&traceE091c5b10A);
}

extern const CHBTraceInfo traceE091c601cA __asm__("d_09d8141c");
extern const CHBTraceInfo traceE091c601cB __asm__("d_09d81410");
extern const char nameE091c601c[] __asm__("s_099daeb4");
extern char creatorE091c601c[] __asm__("FUN_091c5fe4");
void staticInitE091c601c(int initialize, int priority) __asm__("FUN_091c601c");

void staticInitE091c601c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091c601cA, nameE091c601c);
    if (int c = g)
        eventCreatorInit(&traceE091c601cB, nameE091c601c, creatorE091c601c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091c601cB);
    if (int c = g)
        eventInfoFini(&traceE091c601cA);
}

extern const CHBTraceInfo traceE091c74c0A __asm__("d_09d8145c");
extern const CHBTraceInfo traceE091c74c0B __asm__("d_09d81450");
extern const char nameE091c74c0[] __asm__("s_099db03c");
extern char creatorE091c74c0[] __asm__("FUN_091c7448");
void staticInitE091c74c0(int initialize, int priority) __asm__("FUN_091c74c0");

void staticInitE091c74c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091c74c0A, nameE091c74c0);
    if (int c = g)
        eventCreatorInit(&traceE091c74c0B, nameE091c74c0, creatorE091c74c0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091c74c0B);
    if (int c = g)
        eventInfoFini(&traceE091c74c0A);
}

extern const CHBTraceInfo traceE091c77d4A __asm__("d_09d8146c");
extern const CHBTraceInfo traceE091c77d4B __asm__("d_09d81460");
extern const char nameE091c77d4[] __asm__("s_099db084");
extern char creatorE091c77d4[] __asm__("FUN_091c779c");
void staticInitE091c77d4(int initialize, int priority) __asm__("FUN_091c77d4");

void staticInitE091c77d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091c77d4A, nameE091c77d4);
    if (int c = g)
        eventCreatorInit(&traceE091c77d4B, nameE091c77d4, creatorE091c77d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091c77d4B);
    if (int c = g)
        eventInfoFini(&traceE091c77d4A);
}

extern const CHBTraceInfo traceE091c9144A __asm__("d_09d814bc");
extern const CHBTraceInfo traceE091c9144B __asm__("d_09d814b0");
extern const char nameE091c9144[] __asm__("s_099db28c");
extern char creatorE091c9144[] __asm__("FUN_091c910c");
void staticInitE091c9144(int initialize, int priority) __asm__("FUN_091c9144");

void staticInitE091c9144(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091c9144A, nameE091c9144);
    if (int c = g)
        eventCreatorInit(&traceE091c9144B, nameE091c9144, creatorE091c9144);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091c9144B);
    if (int c = g)
        eventInfoFini(&traceE091c9144A);
}

extern const CHBTraceInfo traceE091c8dd4A __asm__("d_09d814ac");
extern const CHBTraceInfo traceE091c8dd4B __asm__("d_09d814a0");
extern const char nameE091c8dd4[] __asm__("s_099db234");
extern char creatorE091c8dd4[] __asm__("FUN_091c8d5c");
void staticInitE091c8dd4(int initialize, int priority) __asm__("FUN_091c8dd4");

void staticInitE091c8dd4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091c8dd4A, nameE091c8dd4);
    if (int c = g)
        eventCreatorInit(&traceE091c8dd4B, nameE091c8dd4, creatorE091c8dd4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091c8dd4B);
    if (int c = g)
        eventInfoFini(&traceE091c8dd4A);
}

extern const CHBTraceInfo traceE091ca5e4A __asm__("d_09d8150c");
extern const CHBTraceInfo traceE091ca5e4B __asm__("d_09d81500");
extern const char nameE091ca5e4[] __asm__("s_099db468");
extern char creatorE091ca5e4[] __asm__("FUN_091ca5ac");
void staticInitE091ca5e4(int initialize, int priority) __asm__("FUN_091ca5e4");

void staticInitE091ca5e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091ca5e4A, nameE091ca5e4);
    if (int c = g)
        eventCreatorInit(&traceE091ca5e4B, nameE091ca5e4, creatorE091ca5e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091ca5e4B);
    if (int c = g)
        eventInfoFini(&traceE091ca5e4A);
}

extern const CHBTraceInfo traceE091ca358A __asm__("d_09d814fc");
extern const CHBTraceInfo traceE091ca358B __asm__("d_09d814f0");
extern const char nameE091ca358[] __asm__("s_099db418");
extern char creatorE091ca358[] __asm__("FUN_091ca2e0");
void staticInitE091ca358(int initialize, int priority) __asm__("FUN_091ca358");

void staticInitE091ca358(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091ca358A, nameE091ca358);
    if (int c = g)
        eventCreatorInit(&traceE091ca358B, nameE091ca358, creatorE091ca358);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091ca358B);
    if (int c = g)
        eventInfoFini(&traceE091ca358A);
}

extern const CHBTraceInfo traceE091cc62cA __asm__("d_09d8155c");
extern const CHBTraceInfo traceE091cc62cB __asm__("d_09d81550");
extern const char nameE091cc62c[] __asm__("s_099db744");
extern char creatorE091cc62c[] __asm__("FUN_091cc5f4");
void staticInitE091cc62c(int initialize, int priority) __asm__("FUN_091cc62c");

void staticInitE091cc62c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091cc62cA, nameE091cc62c);
    if (int c = g)
        eventCreatorInit(&traceE091cc62cB, nameE091cc62c, creatorE091cc62c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091cc62cB);
    if (int c = g)
        eventInfoFini(&traceE091cc62cA);
}

extern const CHBTraceInfo traceE091ce508A __asm__("d_09d8159c");
extern const CHBTraceInfo traceE091ce508B __asm__("d_09d81590");
extern const char nameE091ce508[] __asm__("s_099db9d8");
extern char creatorE091ce508[] __asm__("FUN_091ce400");
void staticInitE091ce508(int initialize, int priority) __asm__("FUN_091ce508");

void staticInitE091ce508(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091ce508A, nameE091ce508);
    if (int c = g)
        eventCreatorInit(&traceE091ce508B, nameE091ce508, creatorE091ce508);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091ce508B);
    if (int c = g)
        eventInfoFini(&traceE091ce508A);
}

extern const CHBTraceInfo traceE091ce894A __asm__("d_09d815ac");
extern const CHBTraceInfo traceE091ce894B __asm__("d_09d815a0");
extern const char nameE091ce894[] __asm__("s_099dba24");
extern char creatorE091ce894[] __asm__("FUN_091ce85c");
void staticInitE091ce894(int initialize, int priority) __asm__("FUN_091ce894");

void staticInitE091ce894(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091ce894A, nameE091ce894);
    if (int c = g)
        eventCreatorInit(&traceE091ce894B, nameE091ce894, creatorE091ce894);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091ce894B);
    if (int c = g)
        eventInfoFini(&traceE091ce894A);
}

extern const CHBTraceInfo traceE091cc2b0A __asm__("d_09d8154c");
extern const CHBTraceInfo traceE091cc2b0B __asm__("d_09d81540");
extern const char nameE091cc2b0[] __asm__("s_099db6f0");
extern char creatorE091cc2b0[] __asm__("FUN_091cc238");
void staticInitE091cc2b0(int initialize, int priority) __asm__("FUN_091cc2b0");

void staticInitE091cc2b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE091cc2b0A, nameE091cc2b0);
    if (int c = g)
        eventCreatorInit(&traceE091cc2b0B, nameE091cc2b0, creatorE091cc2b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE091cc2b0B);
    if (int c = g)
        eventInfoFini(&traceE091cc2b0A);
}

