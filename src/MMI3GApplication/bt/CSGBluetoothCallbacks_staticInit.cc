/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STraceInfo;
struct SRequestMap;
struct STestCommand;
struct STestParameter;

void initTraceInfo(STraceInfo *trace, const char *name) __asm__("FUN_080795a8");
void initRequestMap(SRequestMap *map) __asm__("FUN_08484aa4");
void initTestCommand(STestCommand *command, void (*callback)(), const char *name, const char *description) __asm__("FUN_0807c028");
void initTestParameter(STestParameter *parameter, STestCommand *command, const char *name, int type) __asm__("FUN_0807b720");
void destroyTestParameter(STestParameter *object) __asm__("FUN_0807b794");
void destroyTestCommand(STestCommand *object) __asm__("FUN_0807c174");
void destroyRequestMap(SRequestMap *map) __asm__("FUN_084859b4");
void destroyTraceInfo(STraceInfo *object) __asm__("FUN_08079644");

void callback1() __asm__("FUN_084858d4");
void callback2() __asm__("FUN_08485830");
void callback3() __asm__("FUN_0848578c");
void callback4() __asm__("FUN_084856e8");
void callback5() __asm__("FUN_084855e4");
void callback6() __asm__("FUN_08485540");
void callback7() __asm__("FUN_0848549c");
void callback8() __asm__("FUN_08485374");
void callback9() __asm__("FUN_08485130");
void callback10() __asm__("FUN_0848508c");
void callback11() __asm__("FUN_08484fbc");

extern STraceInfo trace1 __asm__("d_09cdccf8");
extern const char s_095215ac[] __asm__("s_095215ac");
extern SRequestMap requestMap1 __asm__("d_09cdccdc");
extern STestCommand command1 __asm__("d_09cdccc0");
extern const char s_095215d8[] __asm__("s_095215d8");
extern const char s_0952160c[] __asm__("s_0952160c");
extern STestCommand command2 __asm__("d_09cdcca4");
extern const char s_0952163c[] __asm__("s_0952163c");
extern const char s_09521670[] __asm__("s_09521670");
extern STestCommand command3 __asm__("d_09cdcc88");
extern const char s_09521694[] __asm__("s_09521694");
extern STestCommand command4 __asm__("d_09cdcc6c");
extern const char s_095216c8[] __asm__("s_095216c8");
extern const char s_09521700[] __asm__("s_09521700");
extern STestCommand command5 __asm__("d_09cdcc50");
extern const char s_09521724[] __asm__("s_09521724");
extern const char s_09521758[] __asm__("s_09521758");
extern STestParameter parameter1 __asm__("d_09cdcc40");
extern const char s_09521780[] __asm__("s_09521780");
extern STestCommand command6 __asm__("d_09cdcc24");
extern const char s_09521788[] __asm__("s_09521788");
extern const char s_095217b8[] __asm__("s_095217b8");
extern STestCommand command7 __asm__("d_09cdcc08");
extern const char s_095217d8[] __asm__("s_095217d8");
extern const char s_0952180c[] __asm__("s_0952180c");
extern STestCommand command8 __asm__("d_09cdcbec");
extern const char s_0952182c[] __asm__("s_0952182c");
extern const char s_0952186c[] __asm__("s_0952186c");
extern STestParameter parameter2 __asm__("d_09cdcbdc");
extern STestParameter parameter3 __asm__("d_09cdcbcc");
extern const char s_09521890[] __asm__("s_09521890");
extern STestCommand command9 __asm__("d_09cdcbb0");
extern const char s_09521898[] __asm__("s_09521898");
extern const char s_095218d0[] __asm__("s_095218d0");
extern STestParameter parameter4 __asm__("d_09cdcba0");
extern const char s_095218f0[] __asm__("s_095218f0");
extern STestParameter parameter5 __asm__("d_09cdcb90");
extern const char s_095218fc[] __asm__("s_095218fc");
extern STestParameter parameter6 __asm__("d_09cdcb80");
extern const char s_09521908[] __asm__("s_09521908");
extern STestParameter parameter7 __asm__("d_09cdcb70");
extern const char s_09521914[] __asm__("s_09521914");
extern STestParameter parameter8 __asm__("d_09cdcb60");
extern const char s_09521920[] __asm__("s_09521920");
extern STestParameter parameter9 __asm__("d_09cdcb50");
extern const char s_0952192c[] __asm__("s_0952192c");
extern STestParameter parameter10 __asm__("d_09cdcb40");
extern const char s_09521938[] __asm__("s_09521938");
extern STestParameter parameter11 __asm__("d_09cdcb30");
extern const char s_09521944[] __asm__("s_09521944");
extern STestParameter parameter12 __asm__("d_09cdcb20");
extern const char s_09521950[] __asm__("s_09521950");
extern STestParameter parameter13 __asm__("d_09cdcb10");
extern const char s_0952195c[] __asm__("s_0952195c");
extern STestCommand command10 __asm__("d_09cdcaf4");
extern const char s_09521968[] __asm__("s_09521968");
extern const char s_095219a0[] __asm__("s_095219a0");
extern STestCommand command11 __asm__("d_09cdcad8");
extern const char s_095219c8[] __asm__("s_095219c8");
extern const char s_095219fc[] __asm__("s_095219fc");
extern STestParameter parameter14 __asm__("d_09cdcac8");
extern const char s_09521a14[] __asm__("s_09521a14");

void initializeBluetoothCallbacks(int initialize, int priority) __asm__("FUN_084859cc");

void initializeBluetoothCallbacks(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace1, s_095215ac);
    if (int now = priority == 0xffff && initialize == 1)
        initRequestMap(&requestMap1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command1, callback1, s_095215d8, s_0952160c);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command2, callback2, s_0952163c, s_09521670);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command3, callback3, s_09521694, s_09521670);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command4, callback4, s_095216c8, s_09521700);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command5, callback5, s_09521724, s_09521758);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter1, &command5, s_09521780, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command6, callback6, s_09521788, s_095217b8);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command7, callback7, s_095217d8, s_0952180c);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command8, callback8, s_0952182c, s_0952186c);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter2, &command8, s_09521780, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter3, &command8, s_09521890, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command9, callback9, s_09521898, s_095218d0);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter4, &command9, s_095218f0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter5, &command9, s_095218fc, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter6, &command9, s_09521908, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter7, &command9, s_09521914, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter8, &command9, s_09521920, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter9, &command9, s_0952192c, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter10, &command9, s_09521938, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter11, &command9, s_09521944, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter12, &command9, s_09521950, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter13, &command9, s_0952195c, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command10, callback10, s_09521968, s_095219a0);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command11, callback11, s_095219c8, s_095219fc);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter14, &command11, s_09521a14, 2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter14);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command11);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command10);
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
        destroyTestCommand(&command9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command8);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command7);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRequestMap(&requestMap1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace1);
}
