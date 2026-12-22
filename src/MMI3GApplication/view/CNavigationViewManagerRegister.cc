/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CView {
private:
    int m_0;
};

class CNavigationViewManager {
public:
    void registerViews(unsigned char mode, int passive) __asm__("FUN_08757cd8");

private:
    void registerView(CView *view) __asm__("FUN_08091478");
    int setActive(int active) __asm__("FUN_0808fa64");
    void setModes(unsigned char first, unsigned char second, unsigned char third)
    {
        m_172 = first;
        m_173 = second;
        m_174 = third;
    }

    int m_0;
    unsigned char m_4;
    char m_5[167];
    unsigned char m_172;
    unsigned char m_173;
    unsigned char m_174;
    char m_175[8137];
    CView m_8312;
    char m_8316[468];
    CView m_8784;
    char m_8788[376];
    CView m_9164;
    char m_9168[400];
    CView m_9568;
    char m_9572[272];
    CView m_9844;
    char m_9848[400];
    CView m_10248;
    char m_10252[376];
    CView m_10628;
    char m_10632[320];
    CView m_10952;
    char m_10956[560];
    CView m_11516;
    char m_11520[376];
    CView m_11896;
    char m_11900[400];
    CView m_12300;
    char m_12304[472];
    CView m_12776;
    char m_12780[352];
    CView m_13132;
    char m_13136[352];
    CView m_13488;
    char m_13492[352];
    CView m_13844;
    char m_13848[376];
    CView m_14224;
    char m_14228[400];
    CView m_14628;
    char m_14632[492];
    CView m_15124;
    char m_15128[600];
    CView m_15728;
};

void CNavigationViewManager::registerViews(unsigned char mode, int passive)
{
    m_4 = mode;
    if (!passive)
        setActive(1);
    registerView(&m_8312);
    registerView(&m_8784);
    registerView(&m_9164);
    registerView(&m_9568);
    registerView(&m_9844);
    registerView(&m_10248);
    registerView(&m_10628);
    registerView(&m_10952);
    registerView(&m_11516);
    registerView(&m_11896);
    registerView(&m_12300);
    registerView(&m_12776);
    registerView(&m_13132);
    registerView(&m_13488);
    registerView(&m_13844);
    registerView(&m_14224);
    registerView(&m_14628);
    registerView(&m_15124);
    registerView(&m_15728);
    setModes(2, 0, 0);
}
