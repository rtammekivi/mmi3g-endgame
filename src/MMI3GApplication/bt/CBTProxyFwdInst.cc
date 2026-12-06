/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char file0881168c[] __asm__("s_096524d0");

struct C0881168c;

struct P0881168c {
    int req(C0881168c *l, int a0) __asm__("FUN_08f6a28c");
};

struct C0881168c {
    int fwd(int a0) __asm__("FUN_0881168c");
    char m_0[20];
    P0881168c *m_proxy;
};

int C0881168c::fwd(int a0)
{
    if (m_proxy)
        return m_proxy->req(this, a0);
    hbAssertFailed(962, file0881168c);
    return 0;
}

extern const char file08811700[] __asm__("s_096524d0");

struct C08811700;

struct P08811700 {
    int req(C08811700 *l, int a0, int a1) __asm__("FUN_08f6a318");
};

struct C08811700 {
    int fwd(int a0, int a1) __asm__("FUN_08811700");
    char m_0[20];
    P08811700 *m_proxy;
};

int C08811700::fwd(int a0, int a1)
{
    if (m_proxy)
        return m_proxy->req(this, a0, a1);
    hbAssertFailed(989, file08811700);
    return 0;
}

extern const char file08811a8c[] __asm__("s_096524d0");

struct C08811a8c;

struct P08811a8c {
    void req(int a0, int a1, int a2, int a3) __asm__("FUN_0917b5b0");
};

struct C08811a8c {
    void fwd(int a0, int a1, int a2, int a3) __asm__("FUN_08811a8c");
    char m_0[20];
    P08811a8c *m_proxy;
};

void C08811a8c::fwd(int a0, int a1, int a2, int a3)
{
    if (m_proxy == 0)
        hbAssertFailed(515, file08811a8c);
    else
        m_proxy->req(a0, a1, a2, a3);
}

extern const char file08970040[] __asm__("s_096f0818");

struct C08970040;

struct P08970040 {
    int req(C08970040 *l, int a0) __asm__("FUN_08fdfe30");
};

struct C08970040 {
    int fwd(int a0) __asm__("FUN_08970040");
    char m_0[20];
    P08970040 *m_proxy;
};

int C08970040::fwd(int a0)
{
    if (m_proxy)
        return m_proxy->req(this, a0);
    hbAssertFailed(701, file08970040);
    return 0;
}

extern const char file08970080[] __asm__("s_096f0818");

struct C08970080;

struct P08970080 {
    int req(C08970080 *l, int a0) __asm__("FUN_08fdfe84");
};

struct C08970080 {
    int fwd(int a0) __asm__("FUN_08970080");
    char m_0[20];
    P08970080 *m_proxy;
};

int C08970080::fwd(int a0)
{
    if (m_proxy)
        return m_proxy->req(this, a0);
    hbAssertFailed(717, file08970080);
    return 0;
}

extern const char file089700c0[] __asm__("s_096f0818");

struct C089700c0;

struct P089700c0 {
    int req(C089700c0 *l, int a0, int a1, int a2) __asm__("FUN_08fdfed8");
};

struct C089700c0 {
    int fwd(int a0, int a1, int a2) __asm__("FUN_089700c0");
    char m_0[20];
    P089700c0 *m_proxy;
};

int C089700c0::fwd(int a0, int a1, int a2)
{
    if (m_proxy)
        return m_proxy->req(this, a0, a1, a2);
    hbAssertFailed(733, file089700c0);
    return 0;
}

extern const char file08970108[] __asm__("s_096f0818");

struct C08970108;

struct P08970108 {
    int req(C08970108 *l, int a0, int a1) __asm__("FUN_08fdff3c");
};

struct C08970108 {
    int fwd(int a0, int a1) __asm__("FUN_08970108");
    char m_0[20];
    P08970108 *m_proxy;
};

int C08970108::fwd(int a0, int a1)
{
    if (m_proxy)
        return m_proxy->req(this, a0, a1);
    hbAssertFailed(754, file08970108);
    return 0;
}

extern const char file08970188[] __asm__("s_096f0818");

struct C08970188;

struct P08970188 {
    int req(C08970188 *l, int a0, int a1) __asm__("FUN_08fdffe4");
};

struct C08970188 {
    int fwd(int a0, int a1) __asm__("FUN_08970188");
    char m_0[20];
    P08970188 *m_proxy;
};

int C08970188::fwd(int a0, int a1)
{
    if (m_proxy)
        return m_proxy->req(this, a0, a1);
    hbAssertFailed(786, file08970188);
    return 0;
}

extern const char file0897baf8[] __asm__("s_096f4310");

struct C0897baf8;

struct P0897baf8 {
    void req() __asm__("FUN_0871997c");
};

struct C0897baf8 {
    void fwd() __asm__("FUN_0897baf8");
    char m_0[20];
    P0897baf8 *m_proxy;
};

void C0897baf8::fwd()
{
    if (m_proxy == 0)
        hbAssertFailed(752, file0897baf8);
    else
        m_proxy->req();
}

extern const char file0897bb48[] __asm__("s_096f4310");

struct C0897bb48;

struct P0897bb48 {
    int req(C0897bb48 *l, int a0) __asm__("FUN_0846fa3c");
};

struct C0897bb48 {
    int fwd(int a0) __asm__("FUN_0897bb48");
    char m_0[20];
    P0897bb48 *m_proxy;
};

int C0897bb48::fwd(int a0)
{
    if (m_proxy)
        return m_proxy->req(this, a0);
    hbAssertFailed(1605, file0897bb48);
    return 0;
}

extern const char file0897bb88[] __asm__("s_096f4310");

struct C0897bb88;

struct P0897bb88 {
    int req(C0897bb88 *l, int a0, int a1) __asm__("FUN_0846fa94");
};

struct C0897bb88 {
    int fwd(int a0, int a1) __asm__("FUN_0897bb88");
    char m_0[20];
    P0897bb88 *m_proxy;
};

int C0897bb88::fwd(int a0, int a1)
{
    if (m_proxy)
        return m_proxy->req(this, a0, a1);
    hbAssertFailed(1621, file0897bb88);
    return 0;
}

extern const char file0897bbcc[] __asm__("s_096f4310");

struct C0897bbcc;

struct P0897bbcc {
    int req(C0897bbcc *l, int a0, int a1, int a2) __asm__("FUN_0846fb08");
};

struct C0897bbcc {
    int fwd(int a0, int a1, int a2) __asm__("FUN_0897bbcc");
    char m_0[20];
    P0897bbcc *m_proxy;
};

int C0897bbcc::fwd(int a0, int a1, int a2)
{
    if (m_proxy)
        return m_proxy->req(this, a0, a1, a2);
    hbAssertFailed(1637, file0897bbcc);
    return 0;
}

extern const char file0897bc14[] __asm__("s_096f4310");

struct C0897bc14;

struct P0897bc14 {
    void req() __asm__("FUN_0846fb84");
};

struct C0897bc14 {
    void fwd() __asm__("FUN_0897bc14");
    char m_0[20];
    P0897bc14 *m_proxy;
};

void C0897bc14::fwd()
{
    if (m_proxy == 0)
        hbAssertFailed(1697, file0897bc14);
    else
        m_proxy->req();
}

extern const char file0897bc48[] __asm__("s_096f4310");

struct C0897bc48;

struct P0897bc48 {
    void req() __asm__("FUN_0846fbac");
};

struct C0897bc48 {
    void fwd() __asm__("FUN_0897bc48");
    char m_0[20];
    P0897bc48 *m_proxy;
};

void C0897bc48::fwd()
{
    if (m_proxy == 0)
        hbAssertFailed(1746, file0897bc48);
    else
        m_proxy->req();
}

extern const char file0897bc7c[] __asm__("s_096f4310");

struct C0897bc7c;

struct P0897bc7c {
    void req() __asm__("FUN_0846fbe4");
};

struct C0897bc7c {
    void fwd() __asm__("FUN_0897bc7c");
    char m_0[20];
    P0897bc7c *m_proxy;
};

void C0897bc7c::fwd()
{
    if (m_proxy == 0)
        hbAssertFailed(1757, file0897bc7c);
    else
        m_proxy->req();
}

extern const char file0897bcb0[] __asm__("s_096f4310");

struct C0897bcb0;

struct P0897bcb0 {
    int req(C0897bcb0 *l, int a0) __asm__("FUN_0846fc74");
};

struct C0897bcb0 {
    int fwd(int a0) __asm__("FUN_0897bcb0");
    char m_0[20];
    P0897bcb0 *m_proxy;
};

int C0897bcb0::fwd(int a0)
{
    if (m_proxy)
        return m_proxy->req(this, a0);
    hbAssertFailed(1896, file0897bcb0);
    return 0;
}

extern const char file0897bcf0[] __asm__("s_096f4310");

struct C0897bcf0;

struct P0897bcf0 {
    void req() __asm__("FUN_0846fcd8");
};

struct C0897bcf0 {
    void fwd() __asm__("FUN_0897bcf0");
    char m_0[20];
    P0897bcf0 *m_proxy;
};

void C0897bcf0::fwd()
{
    if (m_proxy == 0)
        hbAssertFailed(1907, file0897bcf0);
    else
        m_proxy->req();
}

extern const char file0897bd24[] __asm__("s_096f4310");

struct C0897bd24;

struct P0897bd24 {
    int req(C0897bd24 *l, int a0, int a1) __asm__("FUN_084d7ac0");
};

struct C0897bd24 {
    int fwd(int a0, int a1) __asm__("FUN_0897bd24");
    char m_0[20];
    P0897bd24 *m_proxy;
};

int C0897bd24::fwd(int a0, int a1)
{
    if (m_proxy)
        return m_proxy->req(this, a0, a1);
    hbAssertFailed(1682, file0897bd24);
    return 0;
}

extern const char file0897bd68[] __asm__("s_096f4310");

struct C0897bd68;

struct P0897bd68 {
    void req() __asm__("FUN_084d7b30");
};

struct C0897bd68 {
    void fwd() __asm__("FUN_0897bd68");
    char m_0[20];
    P0897bd68 *m_proxy;
};

void C0897bd68::fwd()
{
    if (m_proxy == 0)
        hbAssertFailed(1698, file0897bd68);
    else
        m_proxy->req();
}

extern const char file0897bd9c[] __asm__("s_096f4310");

struct C0897bd9c;

struct P0897bd9c {
    void req() __asm__("FUN_084d7bac");
};

struct C0897bd9c {
    void fwd() __asm__("FUN_0897bd9c");
    char m_0[20];
    P0897bd9c *m_proxy;
};

void C0897bd9c::fwd()
{
    if (m_proxy == 0)
        hbAssertFailed(1725, file0897bd9c);
    else
        m_proxy->req();
}

extern const char file0897be0c[] __asm__("s_096f4310");

struct C0897be0c;

struct P0897be0c {
    int req(C0897be0c *l, int a0) __asm__("FUN_084d7cf4");
};

struct C0897be0c {
    int fwd(int a0) __asm__("FUN_0897be0c");
    char m_0[20];
    P0897be0c *m_proxy;
};

int C0897be0c::fwd(int a0)
{
    if (m_proxy)
        return m_proxy->req(this, a0);
    hbAssertFailed(1832, file0897be0c);
    return 0;
}

extern const char file0897be4c[] __asm__("s_096f4310");

struct C0897be4c;

struct P0897be4c {
    int req(C0897be4c *l, int a0, int a1) __asm__("FUN_084d8958");
};

struct C0897be4c {
    int fwd(int a0, int a1) __asm__("FUN_0897be4c");
    char m_0[20];
    P0897be4c *m_proxy;
};

int C0897be4c::fwd(int a0, int a1)
{
    if (m_proxy)
        return m_proxy->req(this, a0, a1);
    hbAssertFailed(1848, file0897be4c);
    return 0;
}

extern const char file0897be90[] __asm__("s_096f4310");

struct C0897be90;

struct P0897be90 {
    int req(C0897be90 *l, int a0, int a1) __asm__("FUN_084d7d48");
};

struct C0897be90 {
    int fwd(int a0, int a1) __asm__("FUN_0897be90");
    char m_0[20];
    P0897be90 *m_proxy;
};

int C0897be90::fwd(int a0, int a1)
{
    if (m_proxy)
        return m_proxy->req(this, a0, a1);
    hbAssertFailed(1869, file0897be90);
    return 0;
}

extern const char file0897bed4[] __asm__("s_096f4310");

struct C0897bed4;

struct P0897bed4 {
    void req() __asm__("FUN_084d7dac");
};

struct C0897bed4 {
    void fwd() __asm__("FUN_0897bed4");
    char m_0[20];
    P0897bed4 *m_proxy;
};

void C0897bed4::fwd()
{
    if (m_proxy == 0)
        hbAssertFailed(1911, file0897bed4);
    else
        m_proxy->req();
}

extern const char file0897bf5c[] __asm__("s_096f4310");

struct C0897bf5c;

struct P0897bf5c {
    int req(C0897bf5c *l, int a0, int a1) __asm__("FUN_084d7e48");
};

struct C0897bf5c {
    int fwd(int a0, int a1) __asm__("FUN_0897bf5c");
    char m_0[20];
    P0897bf5c *m_proxy;
};

int C0897bf5c::fwd(int a0, int a1)
{
    if (m_proxy)
        return m_proxy->req(this, a0, a1);
    hbAssertFailed(2005, file0897bf5c);
    return 0;
}

extern const char file0897bfa0[] __asm__("s_096f4310");

struct C0897bfa0;

struct P0897bfa0 {
    int req(C0897bfa0 *l, int a0) __asm__("FUN_084d7ebc");
};

struct C0897bfa0 {
    int fwd(int a0) __asm__("FUN_0897bfa0");
    char m_0[20];
    P0897bfa0 *m_proxy;
};

int C0897bfa0::fwd(int a0)
{
    if (m_proxy)
        return m_proxy->req(this, a0);
    hbAssertFailed(2095, file0897bfa0);
    return 0;
}

extern const char file0897bfe0[] __asm__("s_096f4310");

struct C0897bfe0;

struct P0897bfe0 {
    int req(C0897bfe0 *l, int a0) __asm__("FUN_084d7f20");
};

struct C0897bfe0 {
    int fwd(int a0) __asm__("FUN_0897bfe0");
    char m_0[20];
    P0897bfe0 *m_proxy;
};

int C0897bfe0::fwd(int a0)
{
    if (m_proxy)
        return m_proxy->req(this, a0);
    hbAssertFailed(2111, file0897bfe0);
    return 0;
}

extern const char file0897c2b4[] __asm__("s_096f4310");

struct C0897c2b4;

struct P0897c2b4 {
    int req(C0897c2b4 *l, int a0) __asm__("FUN_084d82e0");
};

struct C0897c2b4 {
    int fwd(int a0) __asm__("FUN_0897c2b4");
    char m_0[20];
    P0897c2b4 *m_proxy;
};

int C0897c2b4::fwd(int a0)
{
    if (m_proxy)
        return m_proxy->req(this, a0);
    hbAssertFailed(2319, file0897c2b4);
    return 0;
}

extern const char file0898df84[] __asm__("s_096ff720");

struct C0898df84;

struct P0898df84 {
    int req(C0898df84 *l, int a0) __asm__("FUN_084d7b58");
};

struct C0898df84 {
    int fwd(int a0) __asm__("FUN_0898df84");
    char m_0[20];
    P0898df84 *m_proxy;
};

int C0898df84::fwd(int a0)
{
    if (m_proxy)
        return m_proxy->req(this, a0);
    hbAssertFailed(1709, file0898df84);
    return 0;
}
