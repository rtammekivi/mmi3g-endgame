/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileSMS[] __asm__("s_09661030");

class CBthsSMS;

class CBthsSMSProxy {
public:
    int req1(CBthsSMS *l, int a) __asm__("FUN_091a8248");
    int req2(CBthsSMS *l, int a) __asm__("FUN_091a83a0");
    int req3(CBthsSMS *l, int a) __asm__("FUN_091a8454");
    int req4(CBthsSMS *l, int a) __asm__("FUN_091a84b8");
    int req5(CBthsSMS *l, int a) __asm__("FUN_091a8510");
    int req6(CBthsSMS *l, int a) __asm__("FUN_091a8568");
    int req7(CBthsSMS *l, int a) __asm__("FUN_0895d8d0");
    int req8(CBthsSMS *l, int a) __asm__("FUN_0895d9ac");
    int req9(CBthsSMS *l, int a, int b) __asm__("FUN_091a83f0");
    int req10(CBthsSMS *l, int a, int b) __asm__("FUN_0895d934");
};

class CBthsSMS {
public:
    int fwd1(int a) __asm__("FUN_08832168");
    int fwd2(int a) __asm__("FUN_088321a8");
    int fwd3(int a) __asm__("FUN_0883222c");
    int fwd4(int a) __asm__("FUN_0883226c");
    int fwd5(int a) __asm__("FUN_088322ac");
    int fwd6(int a) __asm__("FUN_088322ec");
    int fwd7(int a) __asm__("FUN_0883232c");
    int fwd8(int a) __asm__("FUN_088323b0");
    int fwd9(int a, int b) __asm__("FUN_088321e8");
    int fwd10(int a, int b) __asm__("FUN_0883236c");

private:
    int m_0[5];
    CBthsSMSProxy *m_proxy;
};

int CBthsSMS::fwd1(int a)
{
    if (m_proxy)
        return m_proxy->req1(this, a);
    hbAssertFailed(0x249, sourceFileSMS);
    return 0;
}

int CBthsSMS::fwd2(int a)
{
    if (m_proxy)
        return m_proxy->req2(this, a);
    hbAssertFailed(0x279, sourceFileSMS);
    return 0;
}

int CBthsSMS::fwd3(int a)
{
    if (m_proxy)
        return m_proxy->req3(this, a);
    hbAssertFailed(0x299, sourceFileSMS);
    return 0;
}

int CBthsSMS::fwd4(int a)
{
    if (m_proxy)
        return m_proxy->req4(this, a);
    hbAssertFailed(0x2a9, sourceFileSMS);
    return 0;
}

int CBthsSMS::fwd5(int a)
{
    if (m_proxy)
        return m_proxy->req5(this, a);
    hbAssertFailed(0x2b9, sourceFileSMS);
    return 0;
}

int CBthsSMS::fwd6(int a)
{
    if (m_proxy)
        return m_proxy->req6(this, a);
    hbAssertFailed(0x2c9, sourceFileSMS);
    return 0;
}

int CBthsSMS::fwd7(int a)
{
    if (m_proxy)
        return m_proxy->req7(this, a);
    hbAssertFailed(0x11f, sourceFileSMS);
    return 0;
}

int CBthsSMS::fwd8(int a)
{
    if (m_proxy)
        return m_proxy->req8(this, a);
    hbAssertFailed(0x144, sourceFileSMS);
    return 0;
}

int CBthsSMS::fwd9(int a, int b)
{
    if (m_proxy)
        return m_proxy->req9(this, a, b);
    hbAssertFailed(0x289, sourceFileSMS);
    return 0;
}

int CBthsSMS::fwd10(int a, int b)
{
    if (m_proxy)
        return m_proxy->req10(this, a, b);
    hbAssertFailed(0x12f, sourceFileSMS);
    return 0;
}

void copyArrayCBthsSMS(int *dst, const int *src, int n) __asm__("FUN_08834d98");

void copyArrayCBthsSMS(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileSMS);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
