/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_096524d0");

class CBrowserPresCtrlProxy {
public:
    void req088116cc() __asm__("FUN_08f6a2e0");
    void req08811744() __asm__("FUN_08f6a390");
    void req08811778() __asm__("FUN_08f6a3d0");
    void req08811818() __asm__("FUN_08f6a4d8");
    void req0881189c() __asm__("FUN_08f6a5c4");
    void req088118d0() __asm__("FUN_08f6a5fc");
    void req08811904() __asm__("FUN_08f6a644");
    void req08811938() __asm__("FUN_08f6a67c");
    void req0881196c() __asm__("FUN_08f6a6b4");
    void req088119a0() __asm__("FUN_08f6a6dc");
    void req088119d4() __asm__("FUN_08f6a728");
    void req08811a08() __asm__("FUN_08f6a778");
    void req08811a3c() __asm__("FUN_08f6a7b0");
};

class CBrowserPresCtrl {
public:
    void fwd088116cc() __asm__("FUN_088116cc");
    void fwd08811744() __asm__("FUN_08811744");
    void fwd08811778() __asm__("FUN_08811778");
    void fwd08811818() __asm__("FUN_08811818");
    void fwd0881189c() __asm__("FUN_0881189c");
    void fwd088118d0() __asm__("FUN_088118d0");
    void fwd08811904() __asm__("FUN_08811904");
    void fwd08811938() __asm__("FUN_08811938");
    void fwd0881196c() __asm__("FUN_0881196c");
    void fwd088119a0() __asm__("FUN_088119a0");
    void fwd088119d4() __asm__("FUN_088119d4");
    void fwd08811a08() __asm__("FUN_08811a08");
    void fwd08811a3c() __asm__("FUN_08811a3c");

private:
    int m_0[5];
    CBrowserPresCtrlProxy *m_proxy;
};

void CBrowserPresCtrl::fwd088116cc()
{
    if (m_proxy == 0)
        hbAssertFailed(978, sourceFile);
    else
        m_proxy->req088116cc();
}

void CBrowserPresCtrl::fwd08811744()
{
    if (m_proxy == 0)
        hbAssertFailed(1124, sourceFile);
    else
        m_proxy->req08811744();
}

void CBrowserPresCtrl::fwd08811778()
{
    if (m_proxy == 0)
        hbAssertFailed(1135, sourceFile);
    else
        m_proxy->req08811778();
}

void CBrowserPresCtrl::fwd08811818()
{
    if (m_proxy == 0)
        hbAssertFailed(1173, sourceFile);
    else
        m_proxy->req08811818();
}

void CBrowserPresCtrl::fwd0881189c()
{
    if (m_proxy == 0)
        hbAssertFailed(1260, sourceFile);
    else
        m_proxy->req0881189c();
}

void CBrowserPresCtrl::fwd088118d0()
{
    if (m_proxy == 0)
        hbAssertFailed(1271, sourceFile);
    else
        m_proxy->req088118d0();
}

void CBrowserPresCtrl::fwd08811904()
{
    if (m_proxy == 0)
        hbAssertFailed(1282, sourceFile);
    else
        m_proxy->req08811904();
}

void CBrowserPresCtrl::fwd08811938()
{
    if (m_proxy == 0)
        hbAssertFailed(1293, sourceFile);
    else
        m_proxy->req08811938();
}

void CBrowserPresCtrl::fwd0881196c()
{
    if (m_proxy == 0)
        hbAssertFailed(1331, sourceFile);
    else
        m_proxy->req0881196c();
}

void CBrowserPresCtrl::fwd088119a0()
{
    if (m_proxy == 0)
        hbAssertFailed(1342, sourceFile);
    else
        m_proxy->req088119a0();
}

void CBrowserPresCtrl::fwd088119d4()
{
    if (m_proxy == 0)
        hbAssertFailed(1380, sourceFile);
    else
        m_proxy->req088119d4();
}

void CBrowserPresCtrl::fwd08811a08()
{
    if (m_proxy == 0)
        hbAssertFailed(1407, sourceFile);
    else
        m_proxy->req08811a08();
}

void CBrowserPresCtrl::fwd08811a3c()
{
    if (m_proxy == 0)
        hbAssertFailed(1418, sourceFile);
    else
        m_proxy->req08811a3c();
}
