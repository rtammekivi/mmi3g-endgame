/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CArg_0848164cC1Ev=0x0848164c _ZN13CArg_0848164cD1Ev=0x08481674 _ZN13CArg_084878b0C1Ev=0x084878b0 _ZN13CArg_084878b0D1Ev=0x084878d8 _ZN13CArg_08493fc4C1Ev=0x08493fc4 _ZN13CArg_08493fc4D1Ev=0x08493fec _ZN13CArg_08494108C1Ev=0x08494108 _ZN13CArg_08494108D1Ev=0x08494130 _ZN13CArg_0849ec5cC1Ev=0x0849ec5c _ZN13CArg_0849ec5cD1Ev=0x0849ec84 _ZN13CArg_084a19f8C1Ev=0x084a19f8 _ZN13CArg_084a19f8D1Ev=0x084a1a20 _ZN13CArg_084a1cc4C1Ev=0x084a1cc4 _ZN13CArg_084a1cc4D1Ev=0x084a1ca4 _ZN13CArg_084ac52cC1Ev=0x084ac52c _ZN13CArg_084ac52cD1Ev=0x084ac554 _ZN13CArg_084ac8b8C1Ev=0x084ac8b8 _ZN13CArg_084ac8b8D1Ev=0x084ac8e0 _ZN13CArg_084ae200C1Ev=0x084ae200 _ZN13CArg_084ae200D1Ev=0x084ae228 _ZN13CArg_084bdc80C1Ev=0x084bdc80 _ZN13CArg_084bdc80D1Ev=0x084bdca8 _ZN13CObj_080642b0C1Ev=0x080642b0 _ZN13CObj_080642b0D1Ev=0x0804d4b0 _ZN13CObj_08099b5cC1Ev=0x08099b5c _ZN13CObj_08099b5cD1Ev=0x080728e0 _ZN13CObj_08482a00C1Ev=0x08482a00 _ZN13CObj_08482a00D1Ev=0x084828e0 _ZN13CObj_08498710C1Ev=0x08498710 _ZN13CObj_08498710D1Ev=0x08498a4c _ZN13CObj_084a2c54C1Ev=0x084a2c54 _ZN13CObj_084a2c54D1Ev=0x084a2c18 _ZN13CObj_084a3038C1Ev=0x084a3038 _ZN13CObj_084a3038D1Ev=0x084a30b8 _ZN13CObj_084a3230C1Ev=0x084a3230 _ZN13CObj_084a3230D1Ev=0x084a32b0 _ZN13CObj_084b3dacC1Ev=0x084b3dac _ZN13CObj_084b3dacD1Ev=0x084b3e2c _ZN13CObj_084beb44C1Ev=0x084beb44 _ZN13CObj_084beb44D1Ev=0x084beb08 _ZN13CObj_084bec7cC1Ev=0x084bec7c _ZN13CObj_084bec7cD1Ev=0x084becb8 _ZN13CObj_084befa0C1Ev=0x084befa0 _ZN13CObj_084befa0D1Ev=0x084bf020 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class CArg_0848164c {
public:
    CArg_0848164c();
    ~CArg_0848164c();
    int f08481694() __asm__("FUN_08481694");

private:
    char m_0[12];
};

class CArg_084878b0 {
public:
    CArg_084878b0();
    ~CArg_084878b0();
    int f084878f8() __asm__("FUN_084878f8");

private:
    char m_0[12];
};

class CArg_08493fc4 {
public:
    CArg_08493fc4();
    ~CArg_08493fc4();
    int f0849400c() __asm__("FUN_0849400c");

private:
    char m_0[12];
};

class CArg_08494108 {
public:
    CArg_08494108();
    ~CArg_08494108();
    int f08494150() __asm__("FUN_08494150");

private:
    char m_0[12];
};

class CArg_0849ec5c {
public:
    CArg_0849ec5c();
    ~CArg_0849ec5c();
    int f0849eca4() __asm__("FUN_0849eca4");

private:
    char m_0[12];
};

class CArg_084a19f8 {
public:
    CArg_084a19f8();
    ~CArg_084a19f8();
    int f084a1a40() __asm__("FUN_084a1a40");

private:
    char m_0[12];
};

class CArg_084a1cc4 {
public:
    CArg_084a1cc4();
    ~CArg_084a1cc4();
    int f084a1cec() __asm__("FUN_084a1cec");

private:
    char m_0[12];
};

class CArg_084ac52c {
public:
    CArg_084ac52c();
    ~CArg_084ac52c();
    int f084ac584() __asm__("FUN_084ac584");

private:
    char m_0[12];
};

class CArg_084ac8b8 {
public:
    CArg_084ac8b8();
    ~CArg_084ac8b8();
    int f084ac900() __asm__("FUN_084ac900");

private:
    char m_0[12];
};

class CArg_084ae200 {
public:
    CArg_084ae200();
    ~CArg_084ae200();
    int f084ae248() __asm__("FUN_084ae248");

private:
    char m_0[12];
};

class CArg_084bdc80 {
public:
    CArg_084bdc80();
    ~CArg_084bdc80();
    int f084bdcc8() __asm__("FUN_084bdcc8");

private:
    char m_0[12];
};

class CObj_080642b0 {
public:
    CObj_080642b0();
    ~CObj_080642b0();

private:
    char m_0[16];
};

class CObj_08099b5c {
public:
    CObj_08099b5c();
    ~CObj_08099b5c();

private:
    char m_0[16];
};

class CObj_08482a00 {
public:
    CObj_08482a00();
    ~CObj_08482a00();
    int f08482d4c() __asm__("FUN_08482d4c");

private:
    char m_0[44];
};

class CObj_08498710 {
public:
    CObj_08498710();
    ~CObj_08498710();

private:
    char m_0[28];
};

class CObj_084a2c54 {
public:
    CObj_084a2c54();
    ~CObj_084a2c54();
    int f084a3a10() __asm__("FUN_084a3a10");

private:
    char m_0[44];
};

class CObj_084a3038 {
public:
    CObj_084a3038();
    ~CObj_084a3038();
    int f084a3f5c() __asm__("FUN_084a3f5c");

private:
    char m_0[44];
};

class CObj_084a3230 {
public:
    CObj_084a3230();
    ~CObj_084a3230();
    int f084a4398() __asm__("FUN_084a4398");

private:
    char m_0[44];
};

class CObj_084b3dac {
public:
    CObj_084b3dac();
    ~CObj_084b3dac();
    int f084b5d24() __asm__("FUN_084b5d24");

private:
    char m_0[44];
};

class CObj_084beb44 {
public:
    CObj_084beb44();
    ~CObj_084beb44();
    int f084bf988() __asm__("FUN_084bf988");

private:
    char m_0[44];
};

class CObj_084bec7c {
public:
    CObj_084bec7c();
    ~CObj_084bec7c();
    int f084c0198() __asm__("FUN_084c0198");

private:
    char m_0[44];
};

class CObj_084befa0 {
public:
    CObj_084befa0();
    ~CObj_084befa0();
    int f084bfed4() __asm__("FUN_084bfed4");

private:
    char m_0[44];
};

class CBSSArgsB : public CBSSArgs {
public:
    int get08f71964(const char *name, CObj_080642b0 *value) __asm__("FUN_08f71964");
    int get08f71a28(const char *name, CObj_08099b5c *value) __asm__("FUN_08f71a28");
    int get08f71310(const char *name, CObj_08482a00 *value) __asm__("FUN_08f71310");
    int get08f71a84(const char *name, CObj_08498710 *value) __asm__("FUN_08f71a84");
    int get08f71310(const char *name, CObj_084a2c54 *value) __asm__("FUN_08f71310");
    int get08f71310(const char *name, CObj_084a3038 *value) __asm__("FUN_08f71310");
    int get08f71310(const char *name, CObj_084a3230 *value) __asm__("FUN_08f71310");
    int get08f71310(const char *name, CObj_084b3dac *value) __asm__("FUN_08f71310");
    int get08f71310(const char *name, CObj_084beb44 *value) __asm__("FUN_08f71310");
    int get08f71310(const char *name, CObj_084bec7c *value) __asm__("FUN_08f71310");
    int get08f71310(const char *name, CObj_084befa0 *value) __asm__("FUN_08f71310");
};

typedef void (*Resp08481ff8)(void *, const CObj_080642b0 &, const CObj_080642b0 &, const int &, int, int);
extern const CHBTraceInfo t08481ff8 __asm__("d_09cdca7c");
extern const char m08481ff8[] __asm__("s_0951f7c4");
extern const char n08481ff8_0[] __asm__("s_0951f810");
extern const char n08481ff8_1[] __asm__("s_0951f820");
extern const char n08481ff8_2[] __asm__("s_0951f48c");
void handle08481ff8(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08481ff8");

void handle08481ff8(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08481ff8);
    trace.info(m08481ff8, gcf);
    CObj_080642b0 x0;
    CObj_080642b0 x1;
    CArg_0848164c x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71964(n08481ff8_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71964(n08481ff8_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08481ff8_2, &x2))
            gcf = 1;
    }
    (*(Resp08481ff8 *)(*(char **)self + 0 + 28))(self, x0, x1, x2.f08481694(), gcf, x);
}

typedef void (*Resp08482114)(void *, const CObj_080642b0 &, const CObj_080642b0 &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t08482114 __asm__("d_09cdca64");
extern const char m08482114[] __asm__("s_0951f830");
extern const char n08482114_0[] __asm__("s_0951f820");
extern const char n08482114_1[] __asm__("s_0951f878");
extern const char n08482114_2[] __asm__("s_0951f888");
extern const char n08482114_3[] __asm__("s_0951f48c");
void handle08482114(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08482114");

void handle08482114(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08482114);
    trace.info(m08482114, gcf);
    CObj_080642b0 x0;
    CObj_080642b0 x1;
    CObj_08099b5c x2;
    CArg_0848164c x3;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71964(n08482114_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71964(n08482114_1, &x1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && msg->get08f71a28(n08482114_2, &x2))
            ok2 = 1;
        int good = ok2 != 0;
        if (!good || !msg->getArg(n08482114_3, &x3))
            gcf = 1;
    }
    (*(Resp08482114 *)(*(char **)self + 0 + 32))(self, x0, x1, x2, x3.f08481694(), gcf, x);
}

typedef void (*Resp08482dc8)(void *, int, const CObj_080642b0 &, const int &, int, int);
extern const CHBTraceInfo t08482dc8 __asm__("d_09cdc9ec");
extern const char m08482dc8[] __asm__("s_0951fbb8");
extern const char n08482dc8_0[] __asm__("s_0951fc04");
extern const char n08482dc8_1[] __asm__("s_0951f820");
extern const char n08482dc8_2[] __asm__("s_0951f48c");
void handle08482dc8(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08482dc8");

void handle08482dc8(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08482dc8);
    trace.info(m08482dc8, gcf);
    CObj_08482a00 x0;
    CObj_080642b0 x1;
    CArg_0848164c x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71310(n08482dc8_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71964(n08482dc8_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08482dc8_2, &x2))
            gcf = 1;
    }
    (*(Resp08482dc8 *)(*(char **)self + 0 + 52))(self, x0.f08482d4c(), x1, x2.f08481694(), gcf, x);
}

typedef void (*Resp08487b2c)(void *, const int &, const CHBString &, int, int);
extern const CHBTraceInfo t08487b2c __asm__("d_09cdcf44");
extern const char m08487b2c[] __asm__("s_09522854");
extern const char n08487b2c_0[] __asm__("s_095228a0");
extern const char n08487b2c_1[] __asm__("s_095228b8");
void handle08487b2c(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08487b2c");

void handle08487b2c(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08487b2c);
    trace.info(m08487b2c, gcf);
    CArg_084878b0 x0;
    CHBString x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(n08487b2c_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getString(n08487b2c_1, &x1))
            gcf = 1;
    }
    (*(Resp08487b2c *)(*(char **)self + 0 + 32))(self, x0.f084878f8(), x1, gcf, x);
}

typedef void (*Resp08487e3c)(void *, const int &, const int &, int, int);
extern const CHBTraceInfo t08487e3c __asm__("d_09cdcee4");
extern const char m08487e3c[] __asm__("s_09522a00");
extern const char n08487e3c_0[] __asm__("s_09522a50");
extern const char n08487e3c_1[] __asm__("s_09522a6c");
void handle08487e3c(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08487e3c");

void handle08487e3c(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08487e3c);
    trace.info(m08487e3c, gcf);
    CArg_084878b0 x0;
    int x1 = 0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(n08487e3c_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getInt(n08487e3c_1, &x1))
            gcf = 1;
    }
    (*(Resp08487e3c *)(*(char **)self + 0 + 48))(self, x0.f084878f8(), x1, gcf, x);
}

typedef void (*Resp0849401c)(void *, const CHBString &, const int &, int, int);
extern const CHBTraceInfo t0849401c __asm__("d_09cdd9e8");
extern const char m0849401c[] __asm__("s_09524c84");
extern const char n0849401c_0[] __asm__("s_09524cc4");
extern const char n0849401c_1[] __asm__("s_09524cd0");
void handle0849401c(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_0849401c");

void handle0849401c(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t0849401c);
    trace.info(m0849401c, gcf);
    CHBString x0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(n0849401c_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n0849401c_1, &x1))
            gcf = 1;
    }
    (*(Resp0849401c *)(*(char **)self + 0 + 20))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp08494160)(void *, const int &, const int &, int, int);
extern const CHBTraceInfo t08494160 __asm__("d_09cdd9d0");
extern const char m08494160[] __asm__("s_09524cd8");
extern const char n08494160_0[] __asm__("s_09524d14");
extern const char n08494160_1[] __asm__("s_09524cd0");
void handle08494160(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08494160");

void handle08494160(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08494160);
    trace.info(m08494160, gcf);
    CArg_08494108 x0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(n08494160_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n08494160_1, &x1))
            gcf = 1;
    }
    (*(Resp08494160 *)(*(char **)self + 0 + 24))(self, x0.f08494150(), x1.f0849400c(), gcf, x);
}

typedef void (*Resp08494304)(void *, const int &, const int &, int, int);
extern const CHBTraceInfo t08494304 __asm__("d_09cdd9a0");
extern const char m08494304[] __asm__("s_09524d58");
extern const char n08494304_0[] __asm__("s_09524d9c");
extern const char n08494304_1[] __asm__("s_09524cd0");
void handle08494304(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08494304");

void handle08494304(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08494304);
    trace.info(m08494304, gcf);
    int x0 = 0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08494304_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n08494304_1, &x1))
            gcf = 1;
    }
    (*(Resp08494304 *)(*(char **)self + 0 + 32))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp084943e0)(void *, const CHBString &, const int &, int, int);
extern const CHBTraceInfo t084943e0 __asm__("d_09cdd970");
extern const char m084943e0[] __asm__("s_09524db0");
extern const char n084943e0_0[] __asm__("s_09524df0");
extern const char n084943e0_1[] __asm__("s_09524cd0");
void handle084943e0(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084943e0");

void handle084943e0(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084943e0);
    trace.info(m084943e0, gcf);
    CHBString x0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(n084943e0_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n084943e0_1, &x1))
            gcf = 1;
    }
    (*(Resp084943e0 *)(*(char **)self + 0 + 40))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp084944cc)(void *, const int &, const int &, int, int);
extern const CHBTraceInfo t084944cc __asm__("d_09cdd958");
extern const char m084944cc[] __asm__("s_09524dfc");
extern const char n084944cc_0[] __asm__("s_09524e40");
extern const char n084944cc_1[] __asm__("s_09524cd0");
void handle084944cc(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084944cc");

void handle084944cc(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084944cc);
    trace.info(m084944cc, gcf);
    int x0 = 0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084944cc_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n084944cc_1, &x1))
            gcf = 1;
    }
    (*(Resp084944cc *)(*(char **)self + 0 + 44))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp084947ac)(void *, const int &, const int &, int, int);
extern const CHBTraceInfo t084947ac __asm__("d_09cdd8f8");
extern const char m084947ac[] __asm__("s_09524f1c");
extern const char n084947ac_0[] __asm__("s_09524e40");
extern const char n084947ac_1[] __asm__("s_09524cd0");
void handle084947ac(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084947ac");

void handle084947ac(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084947ac);
    trace.info(m084947ac, gcf);
    int x0 = 0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084947ac_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n084947ac_1, &x1))
            gcf = 1;
    }
    (*(Resp084947ac *)(*(char **)self + 0 + 60))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp08494964)(void *, const int &, const CHBString &, const CHBString &, const int &, int, int);
extern const CHBTraceInfo t08494964 __asm__("d_09cdd8b0");
extern const char m08494964[] __asm__("s_09524fa0");
extern const char n08494964_0[] __asm__("s_09524e40");
extern const char n08494964_1[] __asm__("s_09524fe0");
extern const char n08494964_2[] __asm__("s_09524fe8");
extern const char n08494964_3[] __asm__("s_09524cd0");
void handle08494964(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08494964");

void handle08494964(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08494964);
    trace.info(m08494964, gcf);
    int x0 = 0;
    CHBString x1;
    CHBString x2;
    CArg_08493fc4 x3;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08494964_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getString(n08494964_1, &x1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && msg->getString(n08494964_2, &x2))
            ok2 = 1;
        int good = ok2 != 0;
        if (!good || !msg->getArg(n08494964_3, &x3))
            gcf = 1;
    }
    (*(Resp08494964 *)(*(char **)self + 64 + 8))(self, x0, x1, x2, x3.f0849400c(), gcf, x);
}

typedef void (*Resp08494e64)(void *, const CHBString &, const CHBString &, const int &, int, int);
extern const CHBTraceInfo t08494e64 __asm__("d_09cdd808");
extern const char m08494e64[] __asm__("s_09525148");
extern const char n08494e64_0[] __asm__("s_09525188");
extern const char n08494e64_1[] __asm__("s_095251a0");
extern const char n08494e64_2[] __asm__("s_09524cd0");
void handle08494e64(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08494e64");

void handle08494e64(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08494e64);
    trace.info(m08494e64, gcf);
    CHBString x0;
    CHBString x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(n08494e64_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getString(n08494e64_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08494e64_2, &x2))
            gcf = 1;
    }
    (*(Resp08494e64 *)(*(char **)self + 64 + 36))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08494f7c)(void *, const CHBString &, const int &, int, int);
extern const CHBTraceInfo t08494f7c __asm__("d_09cdd7f0");
extern const char m08494f7c[] __asm__("s_095251b8");
extern const char n08494f7c_0[] __asm__("s_095251a0");
extern const char n08494f7c_1[] __asm__("s_09524cd0");
void handle08494f7c(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08494f7c");

void handle08494f7c(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08494f7c);
    trace.info(m08494f7c, gcf);
    CHBString x0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(n08494f7c_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n08494f7c_1, &x1))
            gcf = 1;
    }
    (*(Resp08494f7c *)(*(char **)self + 64 + 40))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp08495424)(void *, const CHBString &, const int &, int, int);
extern const CHBTraceInfo t08495424 __asm__("d_09cdd748");
extern const char m08495424[] __asm__("s_09525368");
extern const char n08495424_0[] __asm__("s_095253ac");
extern const char n08495424_1[] __asm__("s_09524cd0");
void handle08495424(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08495424");

void handle08495424(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08495424);
    trace.info(m08495424, gcf);
    CHBString x0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(n08495424_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n08495424_1, &x1))
            gcf = 1;
    }
    (*(Resp08495424 *)(*(char **)self + 124 + 8))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp084958cc)(void *, const int &, const int &, const int &, const CHBString &, const int &, int, int);
extern const CHBTraceInfo t084958cc __asm__("d_09cdd6a0");
extern const char m084958cc[] __asm__("s_09525520");
extern const char n084958cc_0[] __asm__("s_09525074");
extern const char n084958cc_1[] __asm__("s_09525440");
extern const char n084958cc_2[] __asm__("s_09525560");
extern const char n084958cc_3[] __asm__("s_09524fe8");
extern const char n084958cc_4[] __asm__("s_09524cd0");
void handle084958cc(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084958cc");

void handle084958cc(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084958cc);
    trace.info(m084958cc, gcf);
    int x0 = 0;
    int x1 = 0;
    int x2 = 0;
    CHBString x3;
    CArg_08493fc4 x4;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084958cc_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getInt(n084958cc_1, &x1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && msg->getInt(n084958cc_2, &x2))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && msg->getString(n084958cc_3, &x3))
            ok3 = 1;
        int good = ok3 != 0;
        if (!good || !msg->getArg(n084958cc_4, &x4))
            gcf = 1;
    }
    (*(Resp084958cc *)(*(char **)self + 124 + 36))(self, x0, x1, x2, x3, x4.f0849400c(), gcf, x);
}

typedef void (*Resp084965b0)(void *, const int &, const CHBString &, const int &, int, int);
extern const CHBTraceInfo t084965b0 __asm__("d_09cdd460");
extern const char m084965b0[] __asm__("s_095259a0");
extern const char n084965b0_0[] __asm__("s_095259e0");
extern const char n084965b0_1[] __asm__("s_095259ec");
extern const char n084965b0_2[] __asm__("s_09524cd0");
void handle084965b0(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084965b0");

void handle084965b0(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084965b0);
    trace.info(m084965b0, gcf);
    int x0 = 0;
    CHBString x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084965b0_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getString(n084965b0_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084965b0_2, &x2))
            gcf = 1;
    }
    (*(Resp084965b0 *)(*(char **)self + 252 + 4))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08496aa4)(void *, const int &, const int &, const int &, int, int);
extern const CHBTraceInfo t08496aa4 __asm__("d_09cdd3b8");
extern const char m08496aa4[] __asm__("s_09525b48");
extern const char n08496aa4_0[] __asm__("s_095259e0");
extern const char n08496aa4_1[] __asm__("s_095259ec");
extern const char n08496aa4_2[] __asm__("s_09524cd0");
void handle08496aa4(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08496aa4");

void handle08496aa4(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08496aa4);
    trace.info(m08496aa4, gcf);
    int x0 = 0;
    int x1 = 0;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08496aa4_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getInt(n08496aa4_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08496aa4_2, &x2))
            gcf = 1;
    }
    (*(Resp08496aa4 *)(*(char **)self + 252 + 32))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08496f80)(void *, const int &, const CHBString &, const int &, int, int);
extern const CHBTraceInfo t08496f80 __asm__("d_09cdd310");
extern const char m08496f80[] __asm__("s_09525cdc");
extern const char n08496f80_0[] __asm__("s_095259e0");
extern const char n08496f80_1[] __asm__("s_095259ec");
extern const char n08496f80_2[] __asm__("s_09524cd0");
void handle08496f80(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08496f80");

void handle08496f80(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08496f80);
    trace.info(m08496f80, gcf);
    int x0 = 0;
    CHBString x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08496f80_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getString(n08496f80_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08496f80_2, &x2))
            gcf = 1;
    }
    (*(Resp08496f80 *)(*(char **)self + 252 + 60))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08497794)(void *, const int &, const CHBString &, const int &, int, int);
extern const CHBTraceInfo t08497794 __asm__("d_09cdd208");
extern const char m08497794[] __asm__("s_09525f88");
extern const char n08497794_0[] __asm__("s_09525fd0");
extern const char n08497794_1[] __asm__("s_095259ec");
extern const char n08497794_2[] __asm__("s_09524cd0");
void handle08497794(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08497794");

void handle08497794(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08497794);
    trace.info(m08497794, gcf);
    int x0 = 0;
    CHBString x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08497794_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getString(n08497794_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08497794_2, &x2))
            gcf = 1;
    }
    (*(Resp08497794 *)(*(char **)self + 316 + 40))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08497a18)(void *, const int &, const int &, const int &, int, int);
extern const CHBTraceInfo t08497a18 __asm__("d_09cdd1c0");
extern const char m08497a18[] __asm__("s_09526058");
extern const char n08497a18_0[] __asm__("s_09526098");
extern const char n08497a18_1[] __asm__("s_0952609c");
extern const char n08497a18_2[] __asm__("s_09524cd0");
void handle08497a18(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08497a18");

void handle08497a18(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08497a18);
    trace.info(m08497a18, gcf);
    int x0 = 0;
    int x1 = 0;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08497a18_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getInt(n08497a18_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08497a18_2, &x2))
            gcf = 1;
    }
    (*(Resp08497a18 *)(*(char **)self + 316 + 52))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08497c00)(void *, const int &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t08497c00 __asm__("d_09cdd280");
extern const char m08497c00[] __asm__("s_095260f0");
extern const char n08497c00_0[] __asm__("s_09525fd0");
extern const char n08497c00_1[] __asm__("s_09526130");
extern const char n08497c00_2[] __asm__("s_09524cd0");
void handle08497c00(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08497c00");

void handle08497c00(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08497c00);
    trace.info(m08497c00, gcf);
    int x0 = 0;
    CObj_08099b5c x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08497c00_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n08497c00_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08497c00_2, &x2))
            gcf = 1;
    }
    (*(Resp08497c00 *)(*(char **)self + 316 + 20))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08497d24)(void *, const int &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t08497d24 __asm__("d_09cdd328");
extern const char m08497d24[] __asm__("s_09526138");
extern const char n08497d24_0[] __asm__("s_09525fd0");
extern const char n08497d24_1[] __asm__("s_09526130");
extern const char n08497d24_2[] __asm__("s_09524cd0");
void handle08497d24(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08497d24");

void handle08497d24(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08497d24);
    trace.info(m08497d24, gcf);
    int x0 = 0;
    CObj_08099b5c x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08497d24_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n08497d24_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08497d24_2, &x2))
            gcf = 1;
    }
    (*(Resp08497d24 *)(*(char **)self + 252 + 56))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08497e48)(void *, const int &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t08497e48 __asm__("d_09cdd3d0");
extern const char m08497e48[] __asm__("s_0952617c");
extern const char n08497e48_0[] __asm__("s_09525fd0");
extern const char n08497e48_1[] __asm__("s_09526130");
extern const char n08497e48_2[] __asm__("s_09524cd0");
void handle08497e48(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08497e48");

void handle08497e48(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08497e48);
    trace.info(m08497e48, gcf);
    int x0 = 0;
    CObj_08099b5c x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08497e48_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n08497e48_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08497e48_2, &x2))
            gcf = 1;
    }
    (*(Resp08497e48 *)(*(char **)self + 252 + 28))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08497f6c)(void *, const int &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t08497f6c __asm__("d_09cdd478");
extern const char m08497f6c[] __asm__("s_095261c0");
extern const char n08497f6c_0[] __asm__("s_09525fd0");
extern const char n08497f6c_1[] __asm__("s_09526130");
extern const char n08497f6c_2[] __asm__("s_09524cd0");
void handle08497f6c(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08497f6c");

void handle08497f6c(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08497f6c);
    trace.info(m08497f6c, gcf);
    int x0 = 0;
    CObj_08099b5c x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08497f6c_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n08497f6c_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08497f6c_2, &x2))
            gcf = 1;
    }
    (*(Resp08497f6c *)(*(char **)self + 252 + 0))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08498090)(void *, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t08498090 __asm__("d_09cdd598");
extern const char m08498090[] __asm__("s_09526204");
extern const char n08498090_0[] __asm__("s_09526130");
extern const char n08498090_1[] __asm__("s_09524cd0");
void handle08498090(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08498090");

void handle08498090(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08498090);
    trace.info(m08498090, gcf);
    CObj_08099b5c x0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71a28(n08498090_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n08498090_1, &x1))
            gcf = 1;
    }
    (*(Resp08498090 *)(*(char **)self + 188 + 16))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp08498184)(void *, const int &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t08498184 __asm__("d_09cdd6b8");
extern const char m08498184[] __asm__("s_09526248");
extern const char n08498184_0[] __asm__("s_09525fd0");
extern const char n08498184_1[] __asm__("s_09526130");
extern const char n08498184_2[] __asm__("s_09524cd0");
void handle08498184(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08498184");

void handle08498184(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08498184);
    trace.info(m08498184, gcf);
    int x0 = 0;
    CObj_08099b5c x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n08498184_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n08498184_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08498184_2, &x2))
            gcf = 1;
    }
    (*(Resp08498184 *)(*(char **)self + 124 + 32))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp084982a0)(void *, const int &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t084982a0 __asm__("d_09cdd760");
extern const char m084982a0[] __asm__("s_09526288");
extern const char n084982a0_0[] __asm__("s_09525fd0");
extern const char n084982a0_1[] __asm__("s_09526130");
extern const char n084982a0_2[] __asm__("s_09524cd0");
void handle084982a0(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084982a0");

void handle084982a0(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084982a0);
    trace.info(m084982a0, gcf);
    int x0 = 0;
    CObj_08099b5c x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084982a0_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n084982a0_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084982a0_2, &x2))
            gcf = 1;
    }
    (*(Resp084982a0 *)(*(char **)self + 124 + 4))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp084983bc)(void *, const int &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t084983bc __asm__("d_09cdd820");
extern const char m084983bc[] __asm__("s_095262cc");
extern const char n084983bc_0[] __asm__("s_09525fd0");
extern const char n084983bc_1[] __asm__("s_09526130");
extern const char n084983bc_2[] __asm__("s_09524cd0");
void handle084983bc(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084983bc");

void handle084983bc(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084983bc);
    trace.info(m084983bc, gcf);
    int x0 = 0;
    CObj_08099b5c x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084983bc_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n084983bc_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084983bc_2, &x2))
            gcf = 1;
    }
    (*(Resp084983bc *)(*(char **)self + 64 + 32))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp084984d8)(void *, const int &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t084984d8 __asm__("d_09cdd8c8");
extern const char m084984d8[] __asm__("s_09526310");
extern const char n084984d8_0[] __asm__("s_09525fd0");
extern const char n084984d8_1[] __asm__("s_09526130");
extern const char n084984d8_2[] __asm__("s_09524cd0");
void handle084984d8(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084984d8");

void handle084984d8(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084984d8);
    trace.info(m084984d8, gcf);
    int x0 = 0;
    CObj_08099b5c x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084984d8_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n084984d8_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084984d8_2, &x2))
            gcf = 1;
    }
    (*(Resp084984d8 *)(*(char **)self + 64 + 4))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp084985f4)(void *, const int &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t084985f4 __asm__("d_09cdd988");
extern const char m084985f4[] __asm__("s_09526350");
extern const char n084985f4_0[] __asm__("s_09525fd0");
extern const char n084985f4_1[] __asm__("s_09526130");
extern const char n084985f4_2[] __asm__("s_09524cd0");
void handle084985f4(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084985f4");

void handle084985f4(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084985f4);
    trace.info(m084985f4, gcf);
    int x0 = 0;
    CObj_08099b5c x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084985f4_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n084985f4_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084985f4_2, &x2))
            gcf = 1;
    }
    (*(Resp084985f4 *)(*(char **)self + 0 + 36))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08498730)(void *, const CObj_080642b0 &, const int &, int, int);
extern const CHBTraceInfo t08498730 __asm__("d_09cdd580");
extern const char m08498730[] __asm__("s_09526394");
extern const char n08498730_0[] __asm__("s_095263d4");
extern const char n08498730_1[] __asm__("s_09524cd0");
void handle08498730(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08498730");

void handle08498730(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08498730);
    trace.info(m08498730, gcf);
    CObj_080642b0 x0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71964(n08498730_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n08498730_1, &x1))
            gcf = 1;
    }
    (*(Resp08498730 *)(*(char **)self + 188 + 20))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp08498824)(void *, const CObj_080642b0 &, const int &, int, int);
extern const CHBTraceInfo t08498824 __asm__("d_09cdd5c8");
extern const char m08498824[] __asm__("s_095263e0");
extern const char n08498824_0[] __asm__("s_095263d4");
extern const char n08498824_1[] __asm__("s_09524cd0");
void handle08498824(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08498824");

void handle08498824(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08498824);
    trace.info(m08498824, gcf);
    CObj_080642b0 x0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71964(n08498824_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n08498824_1, &x1))
            gcf = 1;
    }
    (*(Resp08498824 *)(*(char **)self + 188 + 8))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp08498918)(void *, const CObj_08099b5c &, const CObj_080642b0 &, const int &, int, int);
extern const CHBTraceInfo t08498918 __asm__("d_09cdd5e0");
extern const char m08498918[] __asm__("s_09526428");
extern const char n08498918_0[] __asm__("s_0952646c");
extern const char n08498918_1[] __asm__("s_09526480");
extern const char n08498918_2[] __asm__("s_09524cd0");
void handle08498918(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08498918");

void handle08498918(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08498918);
    trace.info(m08498918, gcf);
    CObj_08099b5c x0;
    CObj_080642b0 x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71a28(n08498918_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71964(n08498918_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08498918_2, &x2))
            gcf = 1;
    }
    (*(Resp08498918 *)(*(char **)self + 188 + 4))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp08498aa4)(void *, const CObj_08498710 &, const int &, int, int);
extern const CHBTraceInfo t08498aa4 __asm__("d_09cdd4a8");
extern const char m08498aa4[] __asm__("s_09526490");
extern const char n08498aa4_0[] __asm__("s_095264dc");
extern const char n08498aa4_1[] __asm__("s_09524cd0");
void handle08498aa4(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08498aa4");

void handle08498aa4(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08498aa4);
    trace.info(m08498aa4, gcf);
    CObj_08498710 x0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71a84(n08498aa4_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n08498aa4_1, &x1))
            gcf = 1;
    }
    (*(Resp08498aa4 *)(*(char **)self + 188 + 56))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp08498b98)(void *, const CObj_08498710 &, const int &, int, int);
extern const CHBTraceInfo t08498b98 __asm__("d_09cdd4c0");
extern const char m08498b98[] __asm__("s_095264ec");
extern const char n08498b98_0[] __asm__("s_095264dc");
extern const char n08498b98_1[] __asm__("s_09524cd0");
void handle08498b98(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08498b98");

void handle08498b98(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08498b98);
    trace.info(m08498b98, gcf);
    CObj_08498710 x0;
    CArg_08493fc4 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71a84(n08498b98_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n08498b98_1, &x1))
            gcf = 1;
    }
    (*(Resp08498b98 *)(*(char **)self + 188 + 52))(self, x0, x1.f0849400c(), gcf, x);
}

typedef void (*Resp08498c8c)(void *, const CObj_08099b5c &, const CObj_08498710 &, const int &, int, int);
extern const CHBTraceInfo t08498c8c __asm__("d_09cdd4d8");
extern const char m08498c8c[] __asm__("s_09526530");
extern const char n08498c8c_0[] __asm__("s_0952646c");
extern const char n08498c8c_1[] __asm__("s_095264dc");
extern const char n08498c8c_2[] __asm__("s_09524cd0");
void handle08498c8c(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_08498c8c");

void handle08498c8c(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t08498c8c);
    trace.info(m08498c8c, gcf);
    CObj_08099b5c x0;
    CObj_08498710 x1;
    CArg_08493fc4 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71a28(n08498c8c_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a84(n08498c8c_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n08498c8c_2, &x2))
            gcf = 1;
    }
    (*(Resp08498c8c *)(*(char **)self + 188 + 48))(self, x0, x1, x2.f0849400c(), gcf, x);
}

typedef void (*Resp0849f298)(void *, const CObj_08099b5c &, const CObj_080642b0 &, const CObj_080642b0 &, const CObj_080642b0 &, const CObj_08099b5c &, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t0849f298 __asm__("d_09cdda34");
extern const char m0849f298[] __asm__("s_0952bc88");
extern const char n0849f298_0[] __asm__("s_0952bccc");
extern const char n0849f298_1[] __asm__("s_0952bcd0");
extern const char n0849f298_2[] __asm__("d_0952bc18");
extern const char n0849f298_3[] __asm__("s_0952bcdc");
extern const char n0849f298_4[] __asm__("s_0952bce8");
extern const char n0849f298_5[] __asm__("s_0952bcf0");
extern const char n0849f298_6[] __asm__("s_0952baa4");
void handle0849f298(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_0849f298");

void handle0849f298(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t0849f298);
    trace.info(m0849f298, gcf);
    CObj_08099b5c x0;
    CObj_080642b0 x1;
    CObj_080642b0 x2;
    CObj_080642b0 x3;
    CObj_08099b5c x4;
    CObj_08099b5c x5;
    CArg_0849ec5c x6;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71a28(n0849f298_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71964(n0849f298_1, &x1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && msg->get08f71964(n0849f298_2, &x2))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && msg->get08f71964(n0849f298_3, &x3))
            ok3 = 1;
        int ok4 = 0;
        if (ok3 && msg->get08f71a28(n0849f298_4, &x4))
            ok4 = 1;
        int ok5 = 0;
        if (ok4 && msg->get08f71a28(n0849f298_5, &x5))
            ok5 = 1;
        int good = ok5 != 0;
        if (!good || !msg->getArg(n0849f298_6, &x6))
            gcf = 1;
    }
    (*(Resp0849f298 *)(*(char **)self + 0 + 32))(self, x0, x1, x2, x3, x4, x5, x6.f0849eca4(), gcf, x);
}

typedef void (*Resp084a1cfc)(void *, const int &, const int &, const int &, int, int);
extern const CHBTraceInfo t084a1cfc __asm__("d_09cddb9c");
extern const char m084a1cfc[] __asm__("s_0952ce84");
extern const char n084a1cfc_0[] __asm__("s_0952ceb8");
extern const char n084a1cfc_1[] __asm__("s_0952cec8");
extern const char n084a1cfc_2[] __asm__("s_0952ce00");
void handle084a1cfc(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084a1cfc");

void handle084a1cfc(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084a1cfc);
    trace.info(m084a1cfc, gcf);
    CArg_084a1cc4 x0;
    int x1 = 0;
    CArg_084a19f8 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(n084a1cfc_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getInt(n084a1cfc_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084a1cfc_2, &x2))
            gcf = 1;
    }
    (*(Resp084a1cfc *)(*(char **)self + 0 + 52))(self, x0.f084a1cec(), x1, x2.f084a1a40(), gcf, x);
}

typedef void (*Resp084a2c90)(void *, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t084a2c90 __asm__("d_09cddbfc");
extern const char m084a2c90[] __asm__("s_0952d2cc");
extern const char n084a2c90_0[] __asm__("s_0952d304");
extern const char n084a2c90_1[] __asm__("s_0952ce00");
void handle084a2c90(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084a2c90");

void handle084a2c90(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084a2c90);
    trace.info(m084a2c90, gcf);
    CObj_08099b5c x0;
    CArg_084a19f8 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71a28(n084a2c90_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n084a2c90_1, &x1))
            gcf = 1;
    }
    (*(Resp084a2c90 *)(*(char **)self + 0 + 36))(self, x0, x1.f084a1a40(), gcf, x);
}

typedef void (*Resp084a3a8c)(void *, int, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t084a3a8c __asm__("d_09cddc2c");
extern const char m084a3a8c[] __asm__("s_0952d39c");
extern const char n084a3a8c_0[] __asm__("s_0952d050");
extern const char n084a3a8c_1[] __asm__("s_0952d304");
extern const char n084a3a8c_2[] __asm__("s_0952ce00");
void handle084a3a8c(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084a3a8c");

void handle084a3a8c(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084a3a8c);
    trace.info(m084a3a8c, gcf);
    CObj_084a2c54 x0;
    CObj_08099b5c x1;
    CArg_084a19f8 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71310(n084a3a8c_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n084a3a8c_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084a3a8c_2, &x2))
            gcf = 1;
    }
    (*(Resp084a3a8c *)(*(char **)self + 0 + 28))(self, x0.f084a3a10(), x1, x2.f084a1a40(), gcf, x);
}

typedef void (*Resp084a3bd0)(void *, int, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t084a3bd0 __asm__("d_09cddc44");
extern const char m084a3bd0[] __asm__("s_0952d3e0");
extern const char n084a3bd0_0[] __asm__("s_0952d050");
extern const char n084a3bd0_1[] __asm__("s_0952d304");
extern const char n084a3bd0_2[] __asm__("s_0952ce00");
void handle084a3bd0(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084a3bd0");

void handle084a3bd0(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084a3bd0);
    trace.info(m084a3bd0, gcf);
    CObj_084a2c54 x0;
    CObj_08099b5c x1;
    CArg_084a19f8 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71310(n084a3bd0_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n084a3bd0_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084a3bd0_2, &x2))
            gcf = 1;
    }
    (*(Resp084a3bd0 *)(*(char **)self + 0 + 24))(self, x0.f084a3a10(), x1, x2.f084a1a40(), gcf, x);
}

typedef void (*Resp084a3fd8)(void *, const int &, int, const CObj_08099b5c &, const CObj_08099b5c &, int, int);
extern const CHBTraceInfo t084a3fd8 __asm__("d_09cddc14");
extern const char m084a3fd8[] __asm__("s_0952d424");
extern const char n084a3fd8_0[] __asm__("s_0952ce00");
extern const char n084a3fd8_1[] __asm__("s_0952d468");
extern const char n084a3fd8_2[] __asm__("s_0952d474");
extern const char n084a3fd8_3[] __asm__("s_0952d480");
void handle084a3fd8(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084a3fd8");

void handle084a3fd8(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084a3fd8);
    trace.info(m084a3fd8, gcf);
    CArg_084a19f8 x0;
    CObj_084a3038 x1;
    CObj_08099b5c x2;
    CObj_08099b5c x3;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(n084a3fd8_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71310(n084a3fd8_1, &x1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && msg->get08f71a28(n084a3fd8_2, &x2))
            ok2 = 1;
        int good = ok2 != 0;
        if (!good || !msg->get08f71a28(n084a3fd8_3, &x3))
            gcf = 1;
    }
    (*(Resp084a3fd8 *)(*(char **)self + 0 + 32))(self, x0.f084a1a40(), x1.f084a3f5c(), x2, x3, gcf, x);
}

typedef void (*Resp084a4414)(void *, int, const int &, int, int);
extern const CHBTraceInfo t084a4414 __asm__("d_09cddbe4");
extern const char m084a4414[] __asm__("s_0952d48c");
extern const char n084a4414_0[] __asm__("s_0952d4c4");
extern const char n084a4414_1[] __asm__("s_0952ce00");
void handle084a4414(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084a4414");

void handle084a4414(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084a4414);
    trace.info(m084a4414, gcf);
    CObj_084a3230 x0;
    CArg_084a19f8 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71310(n084a4414_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n084a4414_1, &x1))
            gcf = 1;
    }
    (*(Resp084a4414 *)(*(char **)self + 0 + 40))(self, x0.f084a4398(), x1.f084a1a40(), gcf, x);
}

typedef void (*Resp084ac910)(void *, const int &, const int &, int, int);
extern const CHBTraceInfo t084ac910 __asm__("d_09cde1e4");
extern const char m084ac910[] __asm__("s_0953240c");
extern const char n084ac910_0[] __asm__("s_0953244c");
extern const char n084ac910_1[] __asm__("s_09532364");
void handle084ac910(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084ac910");

void handle084ac910(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084ac910);
    trace.info(m084ac910, gcf);
    CArg_084ac8b8 x0;
    CArg_084ac52c x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(n084ac910_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n084ac910_1, &x1))
            gcf = 1;
    }
    (*(Resp084ac910 *)(*(char **)self + 0 + 32))(self, x0.f084ac900(), x1.f084ac584(), gcf, x);
}

typedef void (*Resp084ae258)(void *, const int &, const int &, int, int);
extern const CHBTraceInfo t084ae258 __asm__("d_09cddf2c");
extern const char m084ae258[] __asm__("s_09532b28");
extern const char n084ae258_0[] __asm__("s_09532b6c");
extern const char n084ae258_1[] __asm__("s_09532364");
void handle084ae258(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084ae258");

void handle084ae258(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084ae258);
    trace.info(m084ae258, gcf);
    CArg_084ae200 x0;
    CArg_084ac52c x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(n084ae258_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n084ae258_1, &x1))
            gcf = 1;
    }
    (*(Resp084ae258 *)(*(char **)self + 124 + 24))(self, x0.f084ae248(), x1.f084ac584(), gcf, x);
}

typedef void (*Resp084b09f0)(void *, const int &, const CObj_080642b0 &, const int &, int, int);
extern const CHBTraceInfo t084b09f0 __asm__("d_09cde0f4");
extern const char m084b09f0[] __asm__("s_09533624");
extern const char n084b09f0_0[] __asm__("s_0953366c");
extern const char n084b09f0_1[] __asm__("s_09533674");
extern const char n084b09f0_2[] __asm__("s_09532364");
void handle084b09f0(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084b09f0");

void handle084b09f0(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084b09f0);
    trace.info(m084b09f0, gcf);
    int x0 = 0;
    CObj_080642b0 x1;
    CArg_084ac52c x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(n084b09f0_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71964(n084b09f0_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084b09f0_2, &x2))
            gcf = 1;
    }
    (*(Resp084b09f0 *)(*(char **)self + 64 + 8))(self, x0, x1, x2.f084ac584(), gcf, x);
}

typedef void (*Resp084b5e40)(void *, int, const int &, int, int);
extern const CHBTraceInfo t084b5e40 __asm__("d_09cde0ac");
extern const char m084b5e40[] __asm__("s_09534424");
extern const char n084b5e40_0[] __asm__("s_09534414");
extern const char n084b5e40_1[] __asm__("s_09532364");
void handle084b5e40(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084b5e40");

void handle084b5e40(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084b5e40);
    trace.info(m084b5e40, gcf);
    CObj_084b3dac x0;
    CArg_084ac52c x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71310(n084b5e40_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n084b5e40_1, &x1))
            gcf = 1;
    }
    (*(Resp084b5e40 *)(*(char **)self + 64 + 20))(self, x0.f084b5d24(), x1.f084ac584(), gcf, x);
}

typedef void (*Resp084be954)(void *, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t084be954 __asm__("d_09cde334");
extern const char m084be954[] __asm__("s_09538d70");
extern const char n084be954_0[] __asm__("s_09538b44");
extern const char n084be954_1[] __asm__("s_0953894c");
void handle084be954(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084be954");

void handle084be954(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084be954);
    trace.info(m084be954, gcf);
    CObj_08099b5c x0;
    CArg_084bdc80 x1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71a28(n084be954_0, &x0))
            ok0 = 1;
        int good = ok0 != 0;
        if (!good || !msg->getArg(n084be954_1, &x1))
            gcf = 1;
    }
    (*(Resp084be954 *)(*(char **)self + 0 + 36))(self, x0, x1.f084bdcc8(), gcf, x);
}

typedef void (*Resp084bfa04)(void *, int, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t084bfa04 __asm__("d_09cde364");
extern const char m084bfa04[] __asm__("s_09538ec0");
extern const char n084bfa04_0[] __asm__("s_09538b34");
extern const char n084bfa04_1[] __asm__("s_09538b44");
extern const char n084bfa04_2[] __asm__("s_0953894c");
void handle084bfa04(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084bfa04");

void handle084bfa04(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084bfa04);
    trace.info(m084bfa04, gcf);
    CObj_084beb44 x0;
    CObj_08099b5c x1;
    CArg_084bdc80 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71310(n084bfa04_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n084bfa04_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084bfa04_2, &x2))
            gcf = 1;
    }
    (*(Resp084bfa04 *)(*(char **)self + 0 + 28))(self, x0.f084bf988(), x1, x2.f084bdcc8(), gcf, x);
}

typedef void (*Resp084bfb48)(void *, int, const CObj_08099b5c &, const int &, int, int);
extern const CHBTraceInfo t084bfb48 __asm__("d_09cde37c");
extern const char m084bfb48[] __asm__("s_09538f0c");
extern const char n084bfb48_0[] __asm__("s_09538b34");
extern const char n084bfb48_1[] __asm__("s_09538b44");
extern const char n084bfb48_2[] __asm__("s_0953894c");
void handle084bfb48(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084bfb48");

void handle084bfb48(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084bfb48);
    trace.info(m084bfb48, gcf);
    CObj_084beb44 x0;
    CObj_08099b5c x1;
    CArg_084bdc80 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71310(n084bfb48_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71a28(n084bfb48_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084bfb48_2, &x2))
            gcf = 1;
    }
    (*(Resp084bfb48 *)(*(char **)self + 0 + 24))(self, x0.f084bf988(), x1, x2.f084bdcc8(), gcf, x);
}

typedef void (*Resp084c0214)(void *, int, int, const int &, int, int);
extern const CHBTraceInfo t084c0214 __asm__("d_09cde34c");
extern const char m084c0214[] __asm__("s_09538f58");
extern const char n084c0214_0[] __asm__("s_09538f98");
extern const char n084c0214_1[] __asm__("s_09538fac");
extern const char n084c0214_2[] __asm__("s_0953894c");
void handle084c0214(char *self, CBSSArgsB *msg, int gcf, int x) __asm__("FUN_084c0214");

void handle084c0214(char *self, CBSSArgsB *msg, int gcf, int x)
{
    CHBTrace trace(&t084c0214);
    trace.info(m084c0214, gcf);
    CObj_084befa0 x0;
    CObj_084bec7c x1;
    CArg_084bdc80 x2;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->get08f71310(n084c0214_0, &x0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->get08f71310(n084c0214_1, &x1))
            ok1 = 1;
        int good = ok1 != 0;
        if (!good || !msg->getArg(n084c0214_2, &x2))
            gcf = 1;
    }
    (*(Resp084c0214 *)(*(char **)self + 0 + 32))(self, x0.f084bfed4(), x1.f084c0198(), x2.f084bdcc8(), gcf, x);
}

