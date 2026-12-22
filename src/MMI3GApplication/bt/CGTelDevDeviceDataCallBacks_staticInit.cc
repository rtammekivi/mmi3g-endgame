/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STraceInfo;
struct STestCommand;
struct STestParameter;

void initTraceInfo(STraceInfo *trace, const char *name) __asm__("FUN_080795a8");
void initTestCommand(STestCommand *command, void (*callback)(), const char *name, const char *description) __asm__("FUN_0807c028");
void initTestParameter(STestParameter *parameter, STestCommand *command, const char *name, int type) __asm__("FUN_0807b720");
void destroyTestParameter(STestParameter *object) __asm__("FUN_0807b794");
void destroyTestCommand(STestCommand *object) __asm__("FUN_0807c174");
void destroyTraceInfo(STraceInfo *object) __asm__("FUN_08079644");

void callback1() __asm__("FUN_084c44e0");
void callback2() __asm__("FUN_084c4ddc");
void callback3() __asm__("FUN_084c4ce8");
void callback4() __asm__("FUN_084c460c");
void callback5() __asm__("FUN_084c4734");
void callback6() __asm__("FUN_084c484c");
void callback7() __asm__("FUN_084c48d8");

extern STraceInfo trace1 __asm__("d_09cde970");
extern const char s_0953b9a4[] __asm__("s_0953b9a4");
extern STestCommand command1 __asm__("d_09cde954");
extern const char s_0953ba08[] __asm__("s_0953ba08");
extern const char s_0953ba40[] __asm__("s_0953ba40");
extern STestParameter parameter1 __asm__("d_09cde944");
extern const char s_0953ba98[] __asm__("s_0953ba98");
extern STestCommand command2 __asm__("d_09cde928");
extern const char s_0953baa0[] __asm__("s_0953baa0");
extern const char s_0953bad8[] __asm__("s_0953bad8");
extern STestParameter parameter2 __asm__("d_09cde918");
extern const char s_0953bb14[] __asm__("s_0953bb14");
extern STestParameter parameter3 __asm__("d_09cde908");
extern const char s_0953bb20[] __asm__("s_0953bb20");
extern STestParameter parameter4 __asm__("d_09cde8f8");
extern const char s_0953bb2c[] __asm__("s_0953bb2c");
extern STestCommand command3 __asm__("d_09cde8dc");
extern const char s_0953bb38[] __asm__("s_0953bb38");
extern const char s_0953bb6c[] __asm__("s_0953bb6c");
extern STestParameter parameter5 __asm__("d_09cde8cc");
extern const char s_0953bba0[] __asm__("s_0953bba0");
extern STestCommand command4 __asm__("d_09cde8b0");
extern const char s_0953bbac[] __asm__("s_0953bbac");
extern const char s_0953bbe8[] __asm__("s_0953bbe8");
extern STestParameter parameter6 __asm__("d_09cde8a0");
extern const char s_0953bc60[] __asm__("s_0953bc60");
extern STestParameter parameter7 __asm__("d_09cde890");
extern const char s_0953bc6c[] __asm__("s_0953bc6c");
extern STestParameter parameter8 __asm__("d_09cde880");
extern const char s_0953bc78[] __asm__("s_0953bc78");
extern STestCommand command5 __asm__("d_09cde864");
extern const char s_0953bc84[] __asm__("s_0953bc84");
extern const char s_0953bcc0[] __asm__("s_0953bcc0");
extern STestParameter parameter9 __asm__("d_09cde854");
extern STestParameter parameter10 __asm__("d_09cde844");
extern STestCommand command6 __asm__("d_09cde828");
extern const char s_0953bd2c[] __asm__("s_0953bd2c");
extern const char s_0953bd64[] __asm__("s_0953bd64");
extern STestParameter parameter11 __asm__("d_09cde818");
extern STestCommand command7 __asm__("d_09cde7fc");
extern const char s_0953bd70[] __asm__("s_0953bd70");
extern const char s_0953bdac[] __asm__("s_0953bdac");
extern STestParameter parameter12 __asm__("d_09cde7ec");
extern const char s_0953bdcc[] __asm__("s_0953bdcc");
extern STestParameter parameter13 __asm__("d_09cde7dc");
extern const char s_0953bdd8[] __asm__("s_0953bdd8");

void initializeDeviceDataCallbacks(int initialize, int priority) __asm__("FUN_084c503c");

void initializeDeviceDataCallbacks(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace1, s_0953b9a4);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command1, callback1, s_0953ba08, s_0953ba40);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter1, &command1, s_0953ba98, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command2, callback2, s_0953baa0, s_0953bad8);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter2, &command2, s_0953bb14, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter3, &command2, s_0953bb20, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter4, &command2, s_0953bb2c, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command3, callback3, s_0953bb38, s_0953bb6c);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter5, &command3, s_0953bba0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command4, callback4, s_0953bbac, s_0953bbe8);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter6, &command4, s_0953bc60, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter7, &command4, s_0953bc6c, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter8, &command4, s_0953bc78, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command5, callback5, s_0953bc84, s_0953bcc0);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter9, &command5, s_0953bba0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter10, &command5, s_0953bc6c, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command6, callback6, s_0953bd2c, s_0953bd64);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter11, &command6, s_0953bc60, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command7, callback7, s_0953bd70, s_0953bdac);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter12, &command7, s_0953bdcc, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter13, &command7, s_0953bdd8, 2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter13);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter12);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command7);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter11);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter10);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter8);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter7);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command3);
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
