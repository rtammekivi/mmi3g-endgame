/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBProxyC2EPKci=0x0806f134 _ZN16CSGBrowserWindowC1Ev=0x08f66b88 _ZN19CSGBrowserSelectionC1Ev=0x08f66bda _ZN14CSGBrowserPageC1ERKS_=0x08f6b26c _ZN10CSGBrowserC1Ev=0x08f688fc _ZTV10CSGBrowser=0x09930df8 */
#pragma interface "CSGBrowser.cc"
#include "CHBString.h"

struct CSGBrowserWindow {
    CSGBrowserWindow();
    CSGBrowserWindow &operator=(const CSGBrowserWindow &other) __asm__("FUN_08f66b9c");
    int m_first;
    int m_count;
};

struct CSGBrowserSelection {
    CSGBrowserSelection();
    CSGBrowserSelection &operator=(const CSGBrowserSelection &other) __asm__("FUN_08f66bee");
    int m_first;
    int m_count;
};

struct CSGBrowserPage {
    CSGBrowserPage(const CSGBrowserPage &other);
    CSGBrowserWindow m_window;
    CSGBrowserSelection m_selection;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    CHBString m_title;
    CHBString m_path;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
};

CSGBrowserPage::CSGBrowserPage(const CSGBrowserPage &other)
{
    m_window = other.m_window;
    m_selection = other.m_selection;
    m_16 = other.m_16;
    m_20 = other.m_20;
    m_24 = other.m_24;
    m_28 = other.m_28;
    m_32 = other.m_32;
    m_36 = other.m_36;
    m_title = other.m_title;
    m_path = other.m_path;
    m_48 = other.m_48;
    m_52 = other.m_52;
    m_56 = other.m_56;
    m_60 = other.m_60;
    m_64 = other.m_64;
    m_68 = other.m_68;
}

class CHBProxy {
public:
    CHBProxy(const char *interfaceName, int messageCount);
    virtual ~CHBProxy();

private:
    int m_4[26];
};

class CSGBrowser : public CHBProxy {
public:
    CSGBrowser();
    virtual ~CSGBrowser();

private:
    CSGBrowserWindow m_window;
    CSGBrowserSelection m_selection;
    int m_windowState;
    int m_selectionState;
};

extern const char browserInterface[] __asm__("s_09930f44");

CSGBrowser::CSGBrowser() : CHBProxy(browserInterface, 58), m_windowState(0), m_selectionState(0)
{
}
