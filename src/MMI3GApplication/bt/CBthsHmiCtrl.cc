/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileHmiCtrl[] __asm__("s_09659c44");

class CBthsHmiCtrl;

class CBthsHmiProxy {
public:
    int req1(CBthsHmiCtrl *l, int a, int b) __asm__("FUN_087319f8");
    int req2(CBthsHmiCtrl *l, int a, int b) __asm__("FUN_08731b44");
    int req3(CBthsHmiCtrl *l, int a) __asm__("FUN_08731bbc");
    int req4(CBthsHmiCtrl *l, int a) __asm__("FUN_08731c14");
    void req5() __asm__("FUN_08731c68");
    void req6() __asm__("FUN_08731ca0");
    void req7() __asm__("FUN_08731dc0");
    int req8(CBthsHmiCtrl *l, int a, int b, int c) __asm__("FUN_08731e04");
    int req9(CBthsHmiCtrl *l, int a, int b, int c) __asm__("FUN_08731e80");
    void req10() __asm__("FUN_08731f7c");
    void req11() __asm__("FUN_08732c48");
    void req12() __asm__("FUN_08732ddc");
    void req13() __asm__("FUN_08731fc0");
    int req14(CBthsHmiCtrl *l, int a) __asm__("FUN_08731ff8");
    void req15() __asm__("FUN_0913bda8");
    int req16(CBthsHmiCtrl *l, int a) __asm__("FUN_09139a04");
};

class CBthsHmiCtrl {
public:
    int fwd1(int a, int b) __asm__("FUN_08824c98");
    int fwd2(int a, int b) __asm__("FUN_08824d18");
    int fwd3(int a) __asm__("FUN_08824d5c");
    int fwd4(int a) __asm__("FUN_08824d9c");
    void fwd5() __asm__("FUN_08824ddc");
    void fwd6() __asm__("FUN_08824e10");
    void fwd7() __asm__("FUN_08824ebc");
    int fwd8(int a, int b, int c) __asm__("FUN_08824ef0");
    int fwd9(int a, int b, int c) __asm__("FUN_08824f38");
    void fwd10() __asm__("FUN_08824f80");
    void fwd11() __asm__("FUN_08824fb4");
    void fwd12() __asm__("FUN_08824fe8");
    void fwd13() __asm__("FUN_0882501c");
    int fwd14(int a) __asm__("FUN_08825050");
    void fwd15() __asm__("FUN_08825090");
    int fwd16(int a) __asm__("FUN_08825100");
    int one1() __asm__("FUN_088253cc");
    int one2() __asm__("FUN_088253ec");
    unsigned char flag585() const __asm__("FUN_08825314");
    int convertA(const int &in, int &out) __asm__("FUN_08827e88");
    int convertB(const int &in, int &out) __asm__("FUN_08827fd4");
    int convertC(const int &in, int &out) __asm__("FUN_08828288");

private:
    int m_0[5];
    CBthsHmiProxy *m_proxy;
    char m_18[0x585 - 24];
    unsigned char m_585;
};

int CBthsHmiCtrl::one1()
{
    return 1;
}

int CBthsHmiCtrl::one2()
{
    return 1;
}

unsigned char CBthsHmiCtrl::flag585() const
{
    return m_585;
}

int CBthsHmiCtrl::convertA(const int &in, int &out)
{
    switch (in) {
    case 0:
        out = 0;
        break;
    case 1:
        out = 2;
        break;
    case 2:
        out = 5;
        break;
    case 3:
        out = 3;
        break;
    case 4:
        out = 3;
        break;
    case 5:
        out = 4;
        break;
    default:
        return 0;
    }
    return 1;
}

int CBthsHmiCtrl::convertB(const int &in, int &out)
{
    switch (in) {
    case 1:
    case 2:
    case 3:
        out = 1;
        break;
    case 0:
    case 4:
        out = 0;
        break;
    default:
        return 0;
    }
    return 1;
}

int CBthsHmiCtrl::convertC(const int &in, int &out)
{
    switch (in) {
    case 0:
        out = 18;
        break;
    case 1:
        out = 11;
        break;
    case 2:
        out = 0;
        break;
    case 9:
        out = 13;
        break;
    case 10:
        out = 14;
        break;
    case 3:
        out = 1;
        break;
    case 4:
        out = 2;
        break;
    case 5:
        out = 3;
        break;
    case 6:
        out = 4;
        break;
    case 7:
        out = 5;
        break;
    case 8:
        out = 6;
        break;
    case 11:
        out = 8;
        break;
    default:
        return 0;
    }
    return 1;
}

int CBthsHmiCtrl::fwd1(int a, int b)
{
    if (m_proxy)
        return m_proxy->req1(this, a, b);
    hbAssertFailed(0x4b5, sourceFileHmiCtrl);
    return 0;
}

int CBthsHmiCtrl::fwd2(int a, int b)
{
    if (m_proxy)
        return m_proxy->req2(this, a, b);
    hbAssertFailed(0x4f5, sourceFileHmiCtrl);
    return 0;
}

int CBthsHmiCtrl::fwd3(int a)
{
    if (m_proxy)
        return m_proxy->req3(this, a);
    hbAssertFailed(0x505, sourceFileHmiCtrl);
    return 0;
}

int CBthsHmiCtrl::fwd4(int a)
{
    if (m_proxy)
        return m_proxy->req4(this, a);
    hbAssertFailed(0x515, sourceFileHmiCtrl);
    return 0;
}

void CBthsHmiCtrl::fwd5()
{
    if (m_proxy == 0)
        hbAssertFailed(0x525, sourceFileHmiCtrl);
    else
        m_proxy->req5();
}

void CBthsHmiCtrl::fwd6()
{
    if (m_proxy == 0)
        hbAssertFailed(0x530, sourceFileHmiCtrl);
    else
        m_proxy->req6();
}

void CBthsHmiCtrl::fwd7()
{
    if (m_proxy == 0)
        hbAssertFailed(0x56b, sourceFileHmiCtrl);
    else
        m_proxy->req7();
}

int CBthsHmiCtrl::fwd8(int a, int b, int c)
{
    if (m_proxy)
        return m_proxy->req8(this, a, b, c);
    hbAssertFailed(0x576, sourceFileHmiCtrl);
    return 0;
}

int CBthsHmiCtrl::fwd9(int a, int b, int c)
{
    if (m_proxy)
        return m_proxy->req9(this, a, b, c);
    hbAssertFailed(0x586, sourceFileHmiCtrl);
    return 0;
}

void CBthsHmiCtrl::fwd10()
{
    if (m_proxy == 0)
        hbAssertFailed(0x5b1, sourceFileHmiCtrl);
    else
        m_proxy->req10();
}

void CBthsHmiCtrl::fwd11()
{
    if (m_proxy == 0)
        hbAssertFailed(0x5c1, sourceFileHmiCtrl);
    else
        m_proxy->req11();
}

void CBthsHmiCtrl::fwd12()
{
    if (m_proxy == 0)
        hbAssertFailed(0x5d1, sourceFileHmiCtrl);
    else
        m_proxy->req12();
}

void CBthsHmiCtrl::fwd13()
{
    if (m_proxy == 0)
        hbAssertFailed(0x5e1, sourceFileHmiCtrl);
    else
        m_proxy->req13();
}

int CBthsHmiCtrl::fwd14(int a)
{
    if (m_proxy)
        return m_proxy->req14(this, a);
    hbAssertFailed(0x5f1, sourceFileHmiCtrl);
    return 0;
}

void CBthsHmiCtrl::fwd15()
{
    if (m_proxy == 0)
        hbAssertFailed(0x121, sourceFileHmiCtrl);
    else
        m_proxy->req15();
}

int CBthsHmiCtrl::fwd16(int a)
{
    if (m_proxy)
        return m_proxy->req16(this, a);
    hbAssertFailed(0x1f8, sourceFileHmiCtrl);
    return 0;
}

void copyArrayCBthsHmiCtrl(int *dst, const int *src, int n) __asm__("FUN_0882cabc");

void copyArrayCBthsHmiCtrl(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileHmiCtrl);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

int thunkTarget1(char *self) __asm__("FUN_0883758c");
int thunkTarget2(char *self) __asm__("FUN_08832c98");
int thunkTarget3(char *self) __asm__("FUN_08833040");
int thunkTarget4(char *self, int a) __asm__("FUN_088361b0");
int thunkTarget5(char *self, int a) __asm__("FUN_08836194");

int thunk1(char *self) __asm__("FUN_08828dd8");
int thunk2(char *self) __asm__("FUN_08829304");
int thunk3(char *self) __asm__("FUN_08829394");
int thunk4(char *self, const int &a) __asm__("FUN_0882a42c");
int thunk5(char *self, const int &a) __asm__("FUN_0882af60");

int thunk1(char *self)
{
    return thunkTarget1(self + 0x18c);
}

int thunk2(char *self)
{
    return thunkTarget2(self + 0x4ac);
}

int thunk3(char *self)
{
    return thunkTarget3(self + 0x4ac);
}

int thunk4(char *self, const int &a)
{
    return thunkTarget4(self + 0x498, a);
}

int thunk5(char *self, const int &a)
{
    return thunkTarget5(self + 0x498, a);
}
