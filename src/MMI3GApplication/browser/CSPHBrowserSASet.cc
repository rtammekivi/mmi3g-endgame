/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CSPHBrowserSAT806d7e8 {
    bool eq(const CSPHBrowserSAT806d7e8 &v) __asm__("FUN_0806d7e8");
    int assign(const CSPHBrowserSAT806d7e8 &v) __asm__("FUN_080641d0");
    char m_raw[4];
};

class CSPHBrowserSA {
public:
    void setc0000004(int v) __asm__("FUN_0913d974");
    void setc0000003(int v) __asm__("FUN_0913d9b0");
    void setc0000002(const CSPHBrowserSAT806d7e8 &v) __asm__("FUN_0913d9ec");
    void setc0000001(const CSPHBrowserSAT806d7e8 &v) __asm__("FUN_0913da48");
    void notify913d78c(unsigned id) __asm__("FUN_0913d78c");

private:
    char m_0[112];
    CSPHBrowserSAT806d7e8 m_70;
    CSPHBrowserSAT806d7e8 m_74;
    int m_78;
    int m_7c;
    char m_80[36];
    int m_a4;
    int m_a8;
    int m_ac;
    int m_b0;
};

void CSPHBrowserSA::setc0000004(int v)
{
    if (m_b0 != 2 || m_7c != v) {
        m_7c = v;
        notify913d78c(0xc0000004);
    }
}

void CSPHBrowserSA::setc0000003(int v)
{
    if (m_ac != 2 || m_78 != v) {
        m_78 = v;
        notify913d78c(0xc0000003);
    }
}

void CSPHBrowserSA::setc0000002(const CSPHBrowserSAT806d7e8 &v)
{
    if (m_a8 != 2 || !m_74.eq(v)) {
        m_74.assign(v);
        notify913d78c(0xc0000002);
    }
}

void CSPHBrowserSA::setc0000001(const CSPHBrowserSAT806d7e8 &v)
{
    if (m_a4 != 2 || !m_70.eq(v)) {
        m_70.assign(v);
        notify913d78c(0xc0000001);
    }
}
