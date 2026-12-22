/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STraceInfo;
struct STestCommand;
struct STestParameter;
struct SRequestMap;

void initTraceInfo(STraceInfo *trace, const char *name) __asm__("FUN_080795a8");
void initTestCommand(STestCommand *command, void (*callback)(), const char *name, const char *description) __asm__("FUN_0807c028");
void initTestParameter(STestParameter *parameter, STestCommand *command, const char *name, int type) __asm__("FUN_0807b720");
void initRequestMap(SRequestMap *map) __asm__("FUN_08492d54");
void destroyRequestMap(SRequestMap *map) __asm__("FUN_08492d78");
void destroyTestParameter(STestParameter *object) __asm__("FUN_0807b794");
void destroyTestCommand(STestCommand *object) __asm__("FUN_0807c174");
void destroyTraceInfo(STraceInfo *object) __asm__("FUN_08079644");

void callback1() __asm__("FUN_08492dd4");
void callback2() __asm__("FUN_08493888");

extern STraceInfo trace1 __asm__("d_09cdd180");
extern const char s_09524698[] __asm__("s_09524698");
extern STestCommand command1 __asm__("d_09cdd164");
extern const char s_095246ec[] __asm__("s_095246ec");
extern const char s_09524710[] __asm__("s_09524710");
extern STestParameter parameter1 __asm__("d_09cdd154");
extern const char s_0952472c[] __asm__("s_0952472c");
extern STestCommand command2 __asm__("d_09cdd138");
extern const char s_09524738[] __asm__("s_09524738");
extern const char s_09524760[] __asm__("s_09524760");
extern STestParameter parameter2 __asm__("d_09cdd128");
extern const char s_095247bc[] __asm__("s_095247bc");
extern STestParameter parameter3 __asm__("d_09cdd118");
extern const char s_095247c8[] __asm__("s_095247c8");
extern STestParameter parameter4 __asm__("d_09cdd108");
extern const char s_095247d4[] __asm__("s_095247d4");
extern STestParameter parameter5 __asm__("d_09cdd0f8");
extern const char s_095247e0[] __asm__("s_095247e0");
extern STestParameter parameter6 __asm__("d_09cdd0e8");
extern const char s_095247ec[] __asm__("s_095247ec");
extern STestParameter parameter7 __asm__("d_09cdd0d8");
extern const char s_095247f8[] __asm__("s_095247f8");
extern STestParameter parameter8 __asm__("d_09cdd0c8");
extern const char s_09524804[] __asm__("s_09524804");
extern STestParameter parameter9 __asm__("d_09cdd0b8");
extern const char s_09524810[] __asm__("s_09524810");
extern STestParameter parameter10 __asm__("d_09cdd0a8");
extern const char s_0952481c[] __asm__("s_0952481c");
extern STestParameter parameter11 __asm__("d_09cdd098");
extern const char s_09524828[] __asm__("s_09524828");
extern STestParameter parameter12 __asm__("d_09cdd088");
extern const char s_09524834[] __asm__("s_09524834");
extern STestParameter parameter13 __asm__("d_09cdd078");
extern const char s_09524840[] __asm__("s_09524840");
extern SRequestMap requestMap1 __asm__("d_09cdd068");

void initializeObjectAccessCallbacks(int initialize, int priority) __asm__("FUN_08493be0");

void initializeObjectAccessCallbacks(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace1, s_09524698);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command1, callback1, s_095246ec, s_09524710);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter1, &command1, s_0952472c, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command2, callback2, s_09524738, s_09524760);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter2, &command2, s_095247bc, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter3, &command2, s_095247c8, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter4, &command2, s_095247d4, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter5, &command2, s_095247e0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter6, &command2, s_095247ec, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter7, &command2, s_095247f8, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter8, &command2, s_09524804, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter9, &command2, s_09524810, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter10, &command2, s_0952481c, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter11, &command2, s_09524828, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter12, &command2, s_09524834, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter13, &command2, s_09524840, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRequestMap(&requestMap1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRequestMap(&requestMap1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter13);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter12);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter11);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter10);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter8);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter7);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace1);
}
