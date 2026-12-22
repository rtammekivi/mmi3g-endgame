/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CView {
private:
    int m_0;
};

class CSetupViewManager {
public:
    void registerViews() __asm__("FUN_0874ce34");

private:
    void registerView(CView *view) __asm__("FUN_08091478");
    void setModes(unsigned char first, unsigned char second, unsigned char third)
    {
        m_172 = first;
        m_173 = second;
        m_174 = third;
    }

    int m_0;
    char m_4[168];
    unsigned char m_172;
    unsigned char m_173;
    unsigned char m_174;
    char m_175[9];
    CView m_184;
    char m_188[420];
    CView m_608;
    char m_612[444];
    CView m_1056;
    char m_1060[468];
    CView m_1528;
};

void CSetupViewManager::registerViews()
{
    registerView(&m_184);
    registerView(&m_608);
    registerView(&m_1056);
    registerView(&m_1528);
    setModes(1, 1, 0);
}
