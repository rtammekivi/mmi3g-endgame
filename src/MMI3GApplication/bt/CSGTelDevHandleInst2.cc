/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CArg08493fc4C1Ev=0x08493fc4 _ZN12CArg08493fc4D1Ev=0x08493fec */
#include "CHBTrace.h"
#include "CTelDevApi.h"

class CArg08493fc4 {
public:
    CArg08493fc4();
    ~CArg08493fc4();
    int value() __asm__("FUN_0849400c");

private:
    char m_0[12];
};

typedef void (*HandleFn)(void *self, const int &v0, const int &v1, int gcf, int x);

extern const CHBTraceInfo t08494888 __asm__("d_09cdd8e0");
extern const char m08494888[] __asm__("s_09524f5c");
extern const char n08494888[] __asm__("s_09524d9c");
extern const char g08494888[] __asm__("s_09524cd0");
void handle08494888(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08494888");

void handle08494888(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08494888);
    trace.info(m08494888, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08494888, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08494888, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 0))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08494b54 __asm__("d_09cdd880");
extern const char m08494b54[] __asm__("s_09525034");
extern const char n08494b54[] __asm__("s_09525074");
extern const char g08494b54[] __asm__("s_09524cd0");
void handle08494b54(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08494b54");

void handle08494b54(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08494b54);
    trace.info(m08494b54, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08494b54, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08494b54, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 16))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08494d88 __asm__("d_09cdd838");
extern const char m08494d88[] __asm__("s_09525104");
extern const char n08494d88[] __asm__("s_09524d9c");
extern const char g08494d88[] __asm__("s_09524cd0");
void handle08494d88(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08494d88");

void handle08494d88(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08494d88);
    trace.info(m08494d88, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08494d88, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08494d88, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 28))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495114 __asm__("d_09cdd7c0");
extern const char m08495114[] __asm__("s_09525244");
extern const char n08495114[] __asm__("s_09525284");
extern const char g08495114[] __asm__("s_09524cd0");
void handle08495114(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495114");

void handle08495114(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495114);
    trace.info(m08495114, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08495114, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08495114, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 48))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495348 __asm__("d_09cdd778");
extern const char m08495348[] __asm__("s_09525320");
extern const char n08495348[] __asm__("s_09524d9c");
extern const char g08495348[] __asm__("s_09524cd0");
void handle08495348(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495348");

void handle08495348(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495348);
    trace.info(m08495348, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08495348, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08495348, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 64 + 60))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084955bc __asm__("d_09cdd718");
extern const char m084955bc[] __asm__("s_095253fc");
extern const char n084955bc[] __asm__("s_09525440");
extern const char g084955bc[] __asm__("s_09524cd0");
void handle084955bc(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084955bc");

void handle084955bc(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084955bc);
    trace.info(m084955bc, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084955bc, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g084955bc, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 16))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084957f0 __asm__("d_09cdd6d0");
extern const char m084957f0[] __asm__("s_095254dc");
extern const char n084957f0[] __asm__("s_09524d9c");
extern const char g084957f0[] __asm__("s_09524cd0");
void handle084957f0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084957f0");

void handle084957f0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084957f0);
    trace.info(m084957f0, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084957f0, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g084957f0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 28))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495ad4 __asm__("d_09cdd670");
extern const char m08495ad4[] __asm__("s_095255ac");
extern const char n08495ad4[] __asm__("s_095255ec");
extern const char g08495ad4[] __asm__("s_09524cd0");
void handle08495ad4(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495ad4");

void handle08495ad4(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495ad4);
    trace.info(m08495ad4, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08495ad4, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08495ad4, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 44))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495d08 __asm__("d_09cdd628");
extern const char m08495d08[] __asm__("s_0952567c");
extern const char n08495d08[] __asm__("s_09525560");
extern const char g08495d08[] __asm__("s_09524cd0");
void handle08495d08(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495d08");

void handle08495d08(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495d08);
    trace.info(m08495d08, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08495d08, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08495d08, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 56))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495de4 __asm__("d_09cdd610");
extern const char m08495de4[] __asm__("s_095256c8");
extern const char n08495de4[] __asm__("s_09525560");
extern const char g08495de4[] __asm__("s_09524cd0");
void handle08495de4(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495de4");

void handle08495de4(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495de4);
    trace.info(m08495de4, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08495de4, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08495de4, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 124 + 60))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495ec0 __asm__("d_09cdd5f8");
extern const char m08495ec0[] __asm__("s_09525718");
extern const char n08495ec0[] __asm__("s_09525760");
extern const char g08495ec0[] __asm__("s_09524cd0");
void handle08495ec0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495ec0");

void handle08495ec0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495ec0);
    trace.info(m08495ec0, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08495ec0, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08495ec0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 188 + 0))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08495fa0 __asm__("d_09cdd5b0");
extern const char m08495fa0[] __asm__("s_09525774");
extern const char n08495fa0[] __asm__("s_09524d9c");
extern const char g08495fa0[] __asm__("s_09524cd0");
void handle08495fa0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08495fa0");

void handle08495fa0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08495fa0);
    trace.info(m08495fa0, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08495fa0, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08495fa0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 188 + 12))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084961e0 __asm__("d_09cdd538");
extern const char m084961e0[] __asm__("s_0952583c");
extern const char n084961e0[] __asm__("s_0952587c");
extern const char g084961e0[] __asm__("s_09524cd0");
void handle084961e0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084961e0");

void handle084961e0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084961e0);
    trace.info(m084961e0, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084961e0, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g084961e0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 188 + 32))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084964d0 __asm__("d_09cdd490");
extern const char m084964d0[] __asm__("s_0952595c");
extern const char n084964d0[] __asm__("s_09524d9c");
extern const char g084964d0[] __asm__("s_09524cd0");
void handle084964d0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084964d0");

void handle084964d0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084964d0);
    trace.info(m084964d0, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084964d0, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g084964d0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 188 + 60))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496784 __asm__("d_09cdd430");
extern const char m08496784[] __asm__("s_09525a34");
extern const char n08496784[] __asm__("s_0952587c");
extern const char g08496784[] __asm__("s_09524cd0");
void handle08496784(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496784");

void handle08496784(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496784);
    trace.info(m08496784, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08496784, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08496784, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 252 + 12))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t084969c4 __asm__("d_09cdd3e8");
extern const char m084969c4[] __asm__("s_09525b00");
extern const char n084969c4[] __asm__("s_09524d9c");
extern const char g084969c4[] __asm__("s_09524cd0");
void handle084969c4(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_084969c4");

void handle084969c4(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t084969c4);
    trace.info(m084969c4, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084969c4, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g084969c4, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 252 + 24))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496c60 __asm__("d_09cdd388");
extern const char m08496c60[] __asm__("s_09525bc8");
extern const char n08496c60[] __asm__("s_0952587c");
extern const char g08496c60[] __asm__("s_09524cd0");
void handle08496c60(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496c60");

void handle08496c60(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496c60);
    trace.info(m08496c60, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08496c60, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08496c60, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 252 + 40))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08496ea0 __asm__("d_09cdd340");
extern const char m08496ea0[] __asm__("s_09525c94");
extern const char n08496ea0[] __asm__("s_09524d9c");
extern const char g08496ea0[] __asm__("s_09524cd0");
void handle08496ea0(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08496ea0");

void handle08496ea0(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08496ea0);
    trace.info(m08496ea0, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08496ea0, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08496ea0, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 252 + 52))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08497154 __asm__("d_09cdd2e0");
extern const char m08497154[] __asm__("s_09525d64");
extern const char n08497154[] __asm__("s_0952587c");
extern const char g08497154[] __asm__("s_09524cd0");
void handle08497154(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08497154");

void handle08497154(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08497154);
    trace.info(m08497154, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08497154, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08497154, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 4))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08497394 __asm__("d_09cdd298");
extern const char m08497394[] __asm__("s_09525e34");
extern const char n08497394[] __asm__("s_09524d9c");
extern const char g08497394[] __asm__("s_09524cd0");
void handle08497394(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08497394");

void handle08497394(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08497394);
    trace.info(m08497394, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08497394, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08497394, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 16))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08497474 __asm__("d_09cdd268");
extern const char m08497474[] __asm__("s_09525e78");
extern const char n08497474[] __asm__("s_095259e0");
extern const char g08497474[] __asm__("s_09524cd0");
void handle08497474(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08497474");

void handle08497474(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08497474);
    trace.info(m08497474, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08497474, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08497474, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 24))(self, v0, a0.value(), gcf, x);
}

extern const CHBTraceInfo t08497604 __asm__("d_09cdd238");
extern const char m08497604[] __asm__("s_09525efc");
extern const char n08497604[] __asm__("s_0952587c");
extern const char g08497604[] __asm__("s_09524cd0");
void handle08497604(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_08497604");

void handle08497604(char *self, CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&t08497604);
    trace.info(m08497604, gcf);
    int v0 = 0;
    CArg08493fc4 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08497604, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g08497604, &a0))
            gcf = 1;
    }
    (*(HandleFn *)(*(char **)self + 316 + 32))(self, v0, a0.value(), gcf, x);
}
