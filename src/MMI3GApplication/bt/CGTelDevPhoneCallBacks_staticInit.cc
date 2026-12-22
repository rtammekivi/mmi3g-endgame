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

void callback1() __asm__("FUN_084c2fa0");
void callback2() __asm__("FUN_084c2464");
void callback3() __asm__("FUN_084c24f0");
void callback4() __asm__("FUN_084c2554");
void callback5() __asm__("FUN_084c2648");
void callback6() __asm__("FUN_084c39ec");
void callback7() __asm__("FUN_084c26ac");
void callback8() __asm__("FUN_084c2710");
void callback9() __asm__("FUN_084c27a4");
void callback10() __asm__("FUN_084c2824");
void callback11() __asm__("FUN_084c2888");
void callback12() __asm__("FUN_084c2950");
void callback13() __asm__("FUN_084c29b4");
void callback14() __asm__("FUN_084c2a18");
void callback15() __asm__("FUN_084c2aa4");
void callback16() __asm__("FUN_084c2b08");
void callback17() __asm__("FUN_084c2b6c");
void callback18() __asm__("FUN_084c2bd0");
void callback19() __asm__("FUN_084c2c34");
void callback20() __asm__("FUN_084c2c98");
void callback21() __asm__("FUN_084c2cfc");
void callback22() __asm__("FUN_084c2d60");
void callback23() __asm__("FUN_084c2dc4");
void callback24() __asm__("FUN_084c2e28");
void callback25() __asm__("FUN_084c2eb4");
void callback26() __asm__("FUN_084c2f18");

extern STraceInfo trace1 __asm__("d_09cde7c8");
extern const char s_0953ab58[] __asm__("s_0953ab58");
extern STestCommand command1 __asm__("d_09cde7ac");
extern const char s_0953ab84[] __asm__("s_0953ab84");
extern const char s_0953abb8[] __asm__("s_0953abb8");
extern STestParameter parameter1 __asm__("d_09cde79c");
extern const char s_0953ac10[] __asm__("s_0953ac10");
extern STestCommand command2 __asm__("d_09cde780");
extern const char s_0953ac18[] __asm__("s_0953ac18");
extern const char s_0953ac54[] __asm__("s_0953ac54");
extern STestParameter parameter2 __asm__("d_09cde770");
extern const char s_0953ac68[] __asm__("s_0953ac68");
extern STestCommand command3 __asm__("d_09cde754");
extern const char s_0953ac74[] __asm__("s_0953ac74");
extern const char s_0953acb4[] __asm__("s_0953acb4");
extern STestCommand command4 __asm__("d_09cde738");
extern const char s_0953accc[] __asm__("s_0953accc");
extern const char s_0953ad0c[] __asm__("s_0953ad0c");
extern STestParameter parameter3 __asm__("d_09cde728");
extern const char s_0953ad5c[] __asm__("s_0953ad5c");
extern STestParameter parameter4 __asm__("d_09cde718");
extern const char s_0953ad64[] __asm__("s_0953ad64");
extern STestCommand command5 __asm__("d_09cde6fc");
extern const char s_0953ad6c[] __asm__("s_0953ad6c");
extern const char s_0953adb0[] __asm__("s_0953adb0");
extern STestCommand command6 __asm__("d_09cde6e0");
extern const char s_0953adcc[] __asm__("s_0953adcc");
extern const char s_0953ae04[] __asm__("s_0953ae04");
extern STestParameter parameter5 __asm__("d_09cde6d0");
extern const char s_0953ae8c[] __asm__("s_0953ae8c");
extern STestParameter parameter6 __asm__("d_09cde6c0");
extern const char s_0953ae98[] __asm__("s_0953ae98");
extern STestParameter parameter7 __asm__("d_09cde6b0");
extern const char s_0953aea4[] __asm__("s_0953aea4");
extern STestCommand command7 __asm__("d_09cde694");
extern const char s_0953aeb0[] __asm__("s_0953aeb0");
extern const char s_0953aeec[] __asm__("s_0953aeec");
extern STestCommand command8 __asm__("d_09cde678");
extern const char s_0953af00[] __asm__("s_0953af00");
extern const char s_0953af30[] __asm__("s_0953af30");
extern STestParameter parameter8 __asm__("d_09cde668");
extern const char s_0953af3c[] __asm__("s_0953af3c");
extern STestCommand command9 __asm__("d_09cde64c");
extern const char s_0953af48[] __asm__("s_0953af48");
extern const char s_0953af78[] __asm__("s_0953af78");
extern STestParameter parameter9 __asm__("d_09cde63c");
extern const char s_0953af84[] __asm__("s_0953af84");
extern STestCommand command10 __asm__("d_09cde620");
extern const char s_0953af90[] __asm__("s_0953af90");
extern const char s_0953afc4[] __asm__("s_0953afc4");
extern STestCommand command11 __asm__("d_09cde604");
extern const char s_0953afd8[] __asm__("s_0953afd8");
extern const char s_0953b00c[] __asm__("s_0953b00c");
extern STestParameter parameter10 __asm__("d_09cde5f4");
extern const char s_0953b048[] __asm__("s_0953b048");
extern STestParameter parameter11 __asm__("d_09cde5e4");
extern STestCommand command12 __asm__("d_09cde5c8");
extern const char s_0953b054[] __asm__("s_0953b054");
extern const char s_0953b088[] __asm__("s_0953b088");
extern STestCommand command13 __asm__("d_09cde5ac");
extern const char s_0953b0c8[] __asm__("s_0953b0c8");
extern const char s_0953b0f8[] __asm__("s_0953b0f8");
extern STestCommand command14 __asm__("d_09cde590");
extern const char s_0953b114[] __asm__("s_0953b114");
extern const char s_0953b148[] __asm__("s_0953b148");
extern STestParameter parameter12 __asm__("d_09cde580");
extern const char s_0953b174[] __asm__("s_0953b174");
extern STestCommand command15 __asm__("d_09cde564");
extern const char s_0953b180[] __asm__("s_0953b180");
extern const char s_0953b1b0[] __asm__("s_0953b1b0");
extern STestCommand command16 __asm__("d_09cde548");
extern const char s_0953b1e8[] __asm__("s_0953b1e8");
extern const char s_0953b218[] __asm__("s_0953b218");
extern STestCommand command17 __asm__("d_09cde52c");
extern const char s_0953b244[] __asm__("s_0953b244");
extern const char s_0953b274[] __asm__("s_0953b274");
extern STestCommand command18 __asm__("d_09cde510");
extern const char s_0953b29c[] __asm__("s_0953b29c");
extern const char s_0953b2d0[] __asm__("s_0953b2d0");
extern STestCommand command19 __asm__("d_09cde4f4");
extern const char s_0953b300[] __asm__("s_0953b300");
extern const char s_0953b334[] __asm__("s_0953b334");
extern STestCommand command20 __asm__("d_09cde4d8");
extern const char s_0953b364[] __asm__("s_0953b364");
extern const char s_0953b398[] __asm__("s_0953b398");
extern STestCommand command21 __asm__("d_09cde4bc");
extern const char s_0953b3d8[] __asm__("s_0953b3d8");
extern const char s_0953b410[] __asm__("s_0953b410");
extern STestCommand command22 __asm__("d_09cde4a0");
extern const char s_0953b428[] __asm__("s_0953b428");
extern const char s_0953b45c[] __asm__("s_0953b45c");
extern STestCommand command23 __asm__("d_09cde484");
extern const char s_0953b46c[] __asm__("s_0953b46c");
extern const char s_0953b4a0[] __asm__("s_0953b4a0");
extern STestCommand command24 __asm__("d_09cde468");
extern const char s_0953b4cc[] __asm__("s_0953b4cc");
extern const char s_0953b500[] __asm__("s_0953b500");
extern STestParameter parameter13 __asm__("d_09cde458");
extern STestCommand command25 __asm__("d_09cde43c");
extern const char s_0953b530[] __asm__("s_0953b530");
extern const char s_0953b56c[] __asm__("s_0953b56c");
extern STestCommand command26 __asm__("d_09cde420");
extern const char s_0953b59c[] __asm__("s_0953b59c");
extern const char s_0953b5d4[] __asm__("s_0953b5d4");
extern STestParameter parameter14 __asm__("d_09cde410");
extern const char s_0953b640[] __asm__("s_0953b640");

void initializePhoneCallbacks(int initialize, int priority) __asm__("FUN_084c3b74");

void initializePhoneCallbacks(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace1, s_0953ab58);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command1, callback1, s_0953ab84, s_0953abb8);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter1, &command1, s_0953ac10, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command2, callback2, s_0953ac18, s_0953ac54);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter2, &command2, s_0953ac68, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command3, callback3, s_0953ac74, s_0953acb4);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command4, callback4, s_0953accc, s_0953ad0c);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter3, &command4, s_0953ad5c, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter4, &command4, s_0953ad64, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command5, callback5, s_0953ad6c, s_0953adb0);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command6, callback6, s_0953adcc, s_0953ae04);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter5, &command6, s_0953ae8c, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter6, &command6, s_0953ae98, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter7, &command6, s_0953aea4, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command7, callback7, s_0953aeb0, s_0953aeec);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command8, callback8, s_0953af00, s_0953af30);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter8, &command8, s_0953af3c, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command9, callback9, s_0953af48, s_0953af78);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter9, &command9, s_0953af84, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command10, callback10, s_0953af90, s_0953afc4);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command11, callback11, s_0953afd8, s_0953b00c);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter10, &command11, s_0953b048, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter11, &command11, s_0953ad64, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command12, callback12, s_0953b054, s_0953b088);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command13, callback13, s_0953b0c8, s_0953b0f8);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command14, callback14, s_0953b114, s_0953b148);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter12, &command14, s_0953b174, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command15, callback15, s_0953b180, s_0953b1b0);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command16, callback16, s_0953b1e8, s_0953b218);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command17, callback17, s_0953b244, s_0953b274);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command18, callback18, s_0953b29c, s_0953b2d0);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command19, callback19, s_0953b300, s_0953b334);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command20, callback20, s_0953b364, s_0953b398);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command21, callback21, s_0953b3d8, s_0953b410);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command22, callback22, s_0953b428, s_0953b45c);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command23, callback23, s_0953b46c, s_0953b4a0);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command24, callback24, s_0953b4cc, s_0953b500);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter13, &command24, s_0953af84, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command25, callback25, s_0953b530, s_0953b56c);
    if (int now = priority == 0xffff && initialize == 1)
        initTestCommand(&command26, callback26, s_0953b59c, s_0953b5d4);
    if (int now = priority == 0xffff && initialize == 1)
        initTestParameter(&parameter14, &command26, s_0953b640, 1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter14);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command26);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command25);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter13);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command24);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command23);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command22);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command21);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command20);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command19);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command18);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command17);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command16);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command15);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter12);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command14);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command13);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command12);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter11);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter10);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command11);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command10);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter8);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command8);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command7);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter7);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestParameter(&parameter3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTestCommand(&command3);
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
