/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFilePhonebook[] __asm__("s_09663148");

class CBthsPhonebook;

class CBthsPhonebookProxy {
public:
    void req1() __asm__("FUN_09142cb8");
    void req2() __asm__("FUN_09142ce0");
    void req3() __asm__("FUN_09142d14");
    int req4(CBthsPhonebook *l, int a) __asm__("FUN_091258fc");
    int req5(CBthsPhonebook *l, int a) __asm__("FUN_09125c10");
    int req6(CBthsPhonebook *l, int a) __asm__("FUN_0912666c");
    int req7(CBthsPhonebook *l, int a) __asm__("FUN_09125e8c");
    int req8(CBthsPhonebook *l, int a) __asm__("FUN_091a0360");
    int req9(CBthsPhonebook *l, int a, int b) __asm__("FUN_091259c0");
    int req10(CBthsPhonebook *l, int a, int b) __asm__("FUN_09125ae0");
    int req11(CBthsPhonebook *l, int a, int b) __asm__("FUN_09125bac");
    int req12(CBthsPhonebook *l, int a, int b) __asm__("FUN_09125d5c");
    int req13(CBthsPhonebook *l, int a, int b) __asm__("FUN_09125e28");
};

class CBthsPhonebook {
public:
    void fwd1() __asm__("FUN_088362d8");
    void fwd2() __asm__("FUN_0883630c");
    void fwd3() __asm__("FUN_08836340");
    int fwd4(int a) __asm__("FUN_08836374");
    int fwd5(int a) __asm__("FUN_08836584");
    int fwd6(int a) __asm__("FUN_08836600");
    int fwd7(int a) __asm__("FUN_08836710");
    int fwd8(int a) __asm__("FUN_0883678c");
    int fwd9(int a, int b) __asm__("FUN_088363f4");
    int fwd10(int a, int b) __asm__("FUN_088364b4");
    int fwd11(int a, int b) __asm__("FUN_08836540");
    int fwd12(int a, int b) __asm__("FUN_08836640");
    int fwd13(int a, int b) __asm__("FUN_088366cc");

private:
    int m_0[5];
    CBthsPhonebookProxy *m_proxy;
};

void CBthsPhonebook::fwd1()
{
    if (m_proxy == 0)
        hbAssertFailed(0x189, sourceFilePhonebook);
    else
        m_proxy->req1();
}

void CBthsPhonebook::fwd2()
{
    if (m_proxy == 0)
        hbAssertFailed(0x194, sourceFilePhonebook);
    else
        m_proxy->req2();
}

void CBthsPhonebook::fwd3()
{
    if (m_proxy == 0)
        hbAssertFailed(0x19f, sourceFilePhonebook);
    else
        m_proxy->req3();
}

int CBthsPhonebook::fwd4(int a)
{
    if (m_proxy)
        return m_proxy->req4(this, a);
    hbAssertFailed(0x38c, sourceFilePhonebook);
    return 0;
}

int CBthsPhonebook::fwd5(int a)
{
    if (m_proxy)
        return m_proxy->req5(this, a);
    hbAssertFailed(0x407, sourceFilePhonebook);
    return 0;
}

int CBthsPhonebook::fwd6(int a)
{
    if (m_proxy)
        return m_proxy->req6(this, a);
    hbAssertFailed(0x462, sourceFilePhonebook);
    return 0;
}

int CBthsPhonebook::fwd7(int a)
{
    if (m_proxy)
        return m_proxy->req7(this, a);
    hbAssertFailed(0x498, sourceFilePhonebook);
    return 0;
}

int CBthsPhonebook::fwd8(int a)
{
    if (m_proxy)
        return m_proxy->req8(this, a);
    hbAssertFailed(0x2ca, sourceFilePhonebook);
    return 0;
}

int CBthsPhonebook::fwd9(int a, int b)
{
    if (m_proxy)
        return m_proxy->req9(this, a, b);
    hbAssertFailed(0x3ac, sourceFilePhonebook);
    return 0;
}

int CBthsPhonebook::fwd10(int a, int b)
{
    if (m_proxy)
        return m_proxy->req10(this, a, b);
    hbAssertFailed(0x3dc, sourceFilePhonebook);
    return 0;
}

int CBthsPhonebook::fwd11(int a, int b)
{
    if (m_proxy)
        return m_proxy->req11(this, a, b);
    hbAssertFailed(0x3fc, sourceFilePhonebook);
    return 0;
}

int CBthsPhonebook::fwd12(int a, int b)
{
    if (m_proxy)
        return m_proxy->req12(this, a, b);
    hbAssertFailed(0x472, sourceFilePhonebook);
    return 0;
}

int CBthsPhonebook::fwd13(int a, int b)
{
    if (m_proxy)
        return m_proxy->req13(this, a, b);
    hbAssertFailed(0x48d, sourceFilePhonebook);
    return 0;
}


void copyArrayCBthsPhonebook(int *dst, const int *src, int n) __asm__("FUN_08839c54");

void copyArrayCBthsPhonebook(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFilePhonebook);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
