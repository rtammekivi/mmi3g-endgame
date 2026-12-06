/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CArg084878b0C1Ev=0x084878b0 _ZN12CArg084878b0D1Ev=0x084878d8 _ZN12CArg08493fc4C1Ev=0x08493fc4 _ZN12CArg08493fc4D1Ev=0x08493fec */
#include "CHBTrace.h"
#include "CTelDevApi.h"

class CArg084878b0 {
public:
    CArg084878b0();
    ~CArg084878b0();
    int value() __asm__("FUN_084878f8");

private:
    char m_0[12];
};

class CArg08493fc4 {
public:
    CArg08493fc4();
    ~CArg08493fc4();
    int value() __asm__("FUN_0849400c");

private:
    char m_0[12];
};

typedef void (*HandleFn)(void *self, const int &value, int gcf, int x);

extern const CHBTraceInfo t08487908 __asm__("d_09cdcf8c");
extern const char m08487908[] __asm__("s_09522730");
extern const char n08487908[] __asm__("s_09522778");
void handle08487908(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487908");

void handle08487908(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08487908);
    trace.info(m08487908, gcf);
    CArg084878b0 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08487908, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 20))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084879d4 __asm__("d_09cdcf74");
extern const char m084879d4[] __asm__("s_0952278c");
extern const char n084879d4[] __asm__("s_095227d8");
void handle084879d4(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084879d4");

void handle084879d4(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084879d4);
    trace.info(m084879d4, gcf);
    CArg084878b0 a0;
    if (gcf == 0) {
        if (!msg->getArg(n084879d4, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 24))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08487a80 __asm__("d_09cdcf5c");
extern const char m08487a80[] __asm__("s_095227f0");
extern const char n08487a80[] __asm__("s_0952283c");
void handle08487a80(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487a80");

void handle08487a80(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08487a80);
    trace.info(m08487a80, gcf);
    CArg084878b0 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08487a80, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 28))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08487c38 __asm__("d_09cdcf2c");
extern const char m08487c38[] __asm__("s_095228c4");
extern const char n08487c38[] __asm__("s_09522910");
void handle08487c38(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487c38");

void handle08487c38(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08487c38);
    trace.info(m08487c38, gcf);
    CArg084878b0 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08487c38, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 36))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08487ce4 __asm__("d_09cdcf14");
extern const char m08487ce4[] __asm__("s_0952292c");
extern const char n08487ce4[] __asm__("s_0952297c");
void handle08487ce4(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487ce4");

void handle08487ce4(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08487ce4);
    trace.info(m08487ce4, gcf);
    CArg084878b0 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08487ce4, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 40))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08487d90 __asm__("d_09cdcefc");
extern const char m08487d90[] __asm__("s_0952299c");
extern const char n08487d90[] __asm__("s_095229e8");
void handle08487d90(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487d90");

void handle08487d90(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08487d90);
    trace.info(m08487d90, gcf);
    CArg084878b0 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08487d90, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 44))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08487f18 __asm__("d_09cdcecc");
extern const char m08487f18[] __asm__("s_09522a74");
extern const char n08487f18[] __asm__("s_09522ac4");
void handle08487f18(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487f18");

void handle08487f18(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08487f18);
    trace.info(m08487f18, gcf);
    CArg084878b0 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08487f18, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 52))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08487fc4 __asm__("d_09cdceb4");
extern const char m08487fc4[] __asm__("s_09522ae0");
extern const char n08487fc4[] __asm__("s_09522b28");
void handle08487fc4(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487fc4");

void handle08487fc4(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08487fc4);
    trace.info(m08487fc4, gcf);
    CArg084878b0 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08487fc4, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 56))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08494258 __asm__("d_09cdd9b8");
extern const char m08494258[] __asm__("s_09524d1c");
extern const char n08494258[] __asm__("s_09524cd0");
void handle08494258(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08494258");

void handle08494258(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08494258);
    trace.info(m08494258, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08494258, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 28))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084945a8 __asm__("d_09cdd940");
extern const char m084945a8[] __asm__("s_09524e50");
extern const char n084945a8[] __asm__("s_09524cd0");
void handle084945a8(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084945a8");

void handle084945a8(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084945a8);
    trace.info(m084945a8, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n084945a8, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 48))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08494654 __asm__("d_09cdd928");
extern const char m08494654[] __asm__("s_09524e94");
extern const char n08494654[] __asm__("s_09524cd0");
void handle08494654(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08494654");

void handle08494654(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08494654);
    trace.info(m08494654, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08494654, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 52))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08494700 __asm__("d_09cdd910");
extern const char m08494700[] __asm__("s_09524edc");
extern const char n08494700[] __asm__("s_09524cd0");
void handle08494700(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08494700");

void handle08494700(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08494700);
    trace.info(m08494700, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08494700, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 0 + 56))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08494aa8 __asm__("d_09cdd898");
extern const char m08494aa8[] __asm__("s_09524ff4");
extern const char n08494aa8[] __asm__("s_09524cd0");
void handle08494aa8(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08494aa8");

void handle08494aa8(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08494aa8);
    trace.info(m08494aa8, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08494aa8, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 12))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08494c30 __asm__("d_09cdd868");
extern const char m08494c30[] __asm__("s_09525080");
extern const char n08494c30[] __asm__("s_09524cd0");
void handle08494c30(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08494c30");

void handle08494c30(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08494c30);
    trace.info(m08494c30, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08494c30, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 20))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08494cdc __asm__("d_09cdd850");
extern const char m08494cdc[] __asm__("s_095250c0");
extern const char n08494cdc[] __asm__("s_09524cd0");
void handle08494cdc(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08494cdc");

void handle08494cdc(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08494cdc);
    trace.info(m08494cdc, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08494cdc, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 24))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495068 __asm__("d_09cdd7d8");
extern const char m08495068[] __asm__("s_09525204");
extern const char n08495068[] __asm__("s_09524cd0");
void handle08495068(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495068");

void handle08495068(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495068);
    trace.info(m08495068, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08495068, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 44))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084951f0 __asm__("d_09cdd7a8");
extern const char m084951f0[] __asm__("s_09525298");
extern const char n084951f0[] __asm__("s_09524cd0");
void handle084951f0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084951f0");

void handle084951f0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084951f0);
    trace.info(m084951f0, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n084951f0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 52))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t0849529c __asm__("d_09cdd790");
extern const char m0849529c[] __asm__("s_095252dc");
extern const char n0849529c[] __asm__("s_09524cd0");
void handle0849529c(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_0849529c");

void handle0849529c(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t0849529c);
    trace.info(m0849529c, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n0849529c, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 56))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495510 __asm__("d_09cdd730");
extern const char m08495510[] __asm__("s_095253b8");
extern const char n08495510[] __asm__("s_09524cd0");
void handle08495510(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495510");

void handle08495510(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495510);
    trace.info(m08495510, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08495510, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 12))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495698 __asm__("d_09cdd700");
extern const char m08495698[] __asm__("s_09525450");
extern const char n08495698[] __asm__("s_09524cd0");
void handle08495698(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495698");

void handle08495698(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495698);
    trace.info(m08495698, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08495698, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 20))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495744 __asm__("d_09cdd6e8");
extern const char m08495744[] __asm__("s_09525494");
extern const char n08495744[] __asm__("s_09524cd0");
void handle08495744(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495744");

void handle08495744(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495744);
    trace.info(m08495744, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08495744, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 24))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495a28 __asm__("d_09cdd688");
extern const char m08495a28[] __asm__("s_0952556c");
extern const char n08495a28[] __asm__("s_09524cd0");
void handle08495a28(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495a28");

void handle08495a28(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495a28);
    trace.info(m08495a28, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08495a28, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 40))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495bb0 __asm__("d_09cdd658");
extern const char m08495bb0[] __asm__("s_095255f8");
extern const char n08495bb0[] __asm__("s_09524cd0");
void handle08495bb0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495bb0");

void handle08495bb0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495bb0);
    trace.info(m08495bb0, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08495bb0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 48))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495c5c __asm__("d_09cdd640");
extern const char m08495c5c[] __asm__("s_09525638");
extern const char n08495c5c[] __asm__("s_09524cd0");
void handle08495c5c(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495c5c");

void handle08495c5c(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495c5c);
    trace.info(m08495c5c, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08495c5c, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 52))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496080 __asm__("d_09cdd568");
extern const char m08496080[] __asm__("s_095257b8");
extern const char n08496080[] __asm__("s_09524cd0");
void handle08496080(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496080");

void handle08496080(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496080);
    trace.info(m08496080, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08496080, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 188 + 24))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496130 __asm__("d_09cdd550");
extern const char m08496130[] __asm__("s_095257f8");
extern const char n08496130[] __asm__("s_09524cd0");
void handle08496130(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496130");

void handle08496130(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496130);
    trace.info(m08496130, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08496130, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 188 + 28))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084962c0 __asm__("d_09cdd520");
extern const char m084962c0[] __asm__("s_0952588c");
extern const char n084962c0[] __asm__("s_09524cd0");
void handle084962c0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084962c0");

void handle084962c0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084962c0);
    trace.info(m084962c0, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n084962c0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 188 + 36))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496370 __asm__("d_09cdd508");
extern const char m08496370[] __asm__("s_095258d0");
extern const char n08496370[] __asm__("s_09524cd0");
void handle08496370(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496370");

void handle08496370(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496370);
    trace.info(m08496370, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08496370, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 188 + 40))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496420 __asm__("d_09cdd4f0");
extern const char m08496420[] __asm__("s_09525918");
extern const char n08496420[] __asm__("s_09524cd0");
void handle08496420(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496420");

void handle08496420(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496420);
    trace.info(m08496420, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08496420, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 188 + 44))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084966d4 __asm__("d_09cdd448");
extern const char m084966d4[] __asm__("s_095259f4");
extern const char n084966d4[] __asm__("s_09524cd0");
void handle084966d4(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084966d4");

void handle084966d4(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084966d4);
    trace.info(m084966d4, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n084966d4, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 252 + 8))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496864 __asm__("d_09cdd418");
extern const char m08496864[] __asm__("s_09525a74");
extern const char n08496864[] __asm__("s_09524cd0");
void handle08496864(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496864");

void handle08496864(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496864);
    trace.info(m08496864, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08496864, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 252 + 16))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496914 __asm__("d_09cdd400");
extern const char m08496914[] __asm__("s_09525ab8");
extern const char n08496914[] __asm__("s_09524cd0");
void handle08496914(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496914");

void handle08496914(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496914);
    trace.info(m08496914, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08496914, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 252 + 20))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496bb0 __asm__("d_09cdd3a0");
extern const char m08496bb0[] __asm__("s_09525b88");
extern const char n08496bb0[] __asm__("s_09524cd0");
void handle08496bb0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496bb0");

void handle08496bb0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496bb0);
    trace.info(m08496bb0, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08496bb0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 252 + 36))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496d40 __asm__("d_09cdd370");
extern const char m08496d40[] __asm__("s_09525c08");
extern const char n08496d40[] __asm__("s_09524cd0");
void handle08496d40(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496d40");

void handle08496d40(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496d40);
    trace.info(m08496d40, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08496d40, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 252 + 44))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496df0 __asm__("d_09cdd358");
extern const char m08496df0[] __asm__("s_09525c4c");
extern const char n08496df0[] __asm__("s_09524cd0");
void handle08496df0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496df0");

void handle08496df0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496df0);
    trace.info(m08496df0, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08496df0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 252 + 48))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084970a4 __asm__("d_09cdd2f8");
extern const char m084970a4[] __asm__("s_09525d20");
extern const char n084970a4[] __asm__("s_09524cd0");
void handle084970a4(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084970a4");

void handle084970a4(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084970a4);
    trace.info(m084970a4, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n084970a4, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 0))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08497234 __asm__("d_09cdd2c8");
extern const char m08497234[] __asm__("s_09525da8");
extern const char n08497234[] __asm__("s_09524cd0");
void handle08497234(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08497234");

void handle08497234(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08497234);
    trace.info(m08497234, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08497234, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 8))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084972e4 __asm__("d_09cdd2b0");
extern const char m084972e4[] __asm__("s_09525dec");
extern const char n084972e4[] __asm__("s_09524cd0");
void handle084972e4(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084972e4");

void handle084972e4(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084972e4);
    trace.info(m084972e4, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n084972e4, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 12))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08497554 __asm__("d_09cdd250");
extern const char m08497554[] __asm__("s_09525ebc");
extern const char n08497554[] __asm__("s_09524cd0");
void handle08497554(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08497554");

void handle08497554(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08497554);
    trace.info(m08497554, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08497554, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 28))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084976e4 __asm__("d_09cdd220");
extern const char m084976e4[] __asm__("s_09525f3c");
extern const char n084976e4[] __asm__("s_09524cd0");
void handle084976e4(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084976e4");

void handle084976e4(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084976e4);
    trace.info(m084976e4, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n084976e4, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 36))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084978b8 __asm__("d_09cdd1f0");
extern const char m084978b8[] __asm__("s_09525fd4");
extern const char n084978b8[] __asm__("s_09524cd0");
void handle084978b8(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084978b8");

void handle084978b8(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084978b8);
    trace.info(m084978b8, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n084978b8, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 44))(self, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08497968 __asm__("d_09cdd1d8");
extern const char m08497968[] __asm__("s_09526014");
extern const char n08497968[] __asm__("s_09524cd0");
void handle08497968(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08497968");

void handle08497968(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08497968);
    trace.info(m08497968, gcf);
    CArg08493fc4 a0;
    if (gcf == 0) {
        if (!msg->getArg(n08497968, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 48))(self, a0.value(), gcf, x);
}
