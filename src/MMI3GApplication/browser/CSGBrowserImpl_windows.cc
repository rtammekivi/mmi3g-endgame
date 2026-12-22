/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CBrowserInitMsgC1EiRKiS1_S1_RK18CBrowserInitParamsRK16CBrowserFontListRK17CBrowserProxyListS1_S1_S1_S1_S1_S1_=0x083a6584 _ZN17CBrowserWindowMsgC1Eiii=0x083a6750 _ZN17CBrowserWindowSetC1ERKS_=0x08f668c4 _ZN17CBrowserWindowSetD1Ev=0x08f668f4 _ZN20CBrowserNewWindowMsgC1EiiiiRK17CBrowserWindowSet=0x083a695c _ZN21CBrowserCanOpenWndMsgC1Eiiii=0x083a76f8 _ZN22CBrowserWindowCallbackC1ER16CBrowserQueuePtr=0x0839ef20 _ZN22CBrowserWindowCallbackD1Ev=0x0839ef38 _ZN7CHBListI22CBrowserConnectRequestE5clearEv=0x0839e9d0 _ZN7CHBListIiE6resizeEiRKi=0x0806de7c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CSGBrowserImpl.h"

extern const char s_empty[] __asm__("s_094e8c64");
extern const char s_scrollbarOff[] __asm__("s_094e8c68");
extern const char s_scrollbarProject[] __asm__("s_094e8c70");
extern const char s_scrollbarBrowser[] __asm__("s_094e8c7c");
extern const char s_initWindow[] __asm__("s_094e8c88");
extern const char s_initFont[] __asm__("s_094e8cbc");
extern const char s_initMemory[] __asm__("s_094e8cf0");
extern const char s_initVersion[] __asm__("s_094e8d58");
extern const char s_versionId[] __asm__("s_094e8d6c");
extern const char s_versionChange[] __asm__("s_094e8df8");
extern const char s_restartBrowser[] __asm__("s_094e9bc8");
extern const char s_canOpenWindow[] __asm__("s_094e9be0");
extern const char s_newWindow[] __asm__("s_094e9c1c");
extern const char s_noWindow[] __asm__("s_094e9c58");

void CSGBrowserImpl::initBrowser(const int &width, const int &height, const int &cid,
                                 const CBrowserInitParams &params, const CBrowserFontList &fonts,
                                 const CBrowserProxyList &proxies, const int &memorySize, const int &scrollbar,
                                 const int &skinIndex, const int &memHandling, const int &screenWidth,
                                 const int &screenHeight)
{
    CHBTrace trace(&traceDevCtrl);
    CHBString scrollbarName(s_empty);
    switch (scrollbar) {
    case 0:
        scrollbarName = s_scrollbarOff;
        break;
    case 1:
        scrollbarName = s_scrollbarProject;
        break;
    case 2:
        scrollbarName = s_scrollbarBrowser;
        break;
    default:
        scrollbarName = s_unknown;
        break;
    }
    trace.info(s_initWindow, width, height, cid);
    trace.info(s_initFont, fonts.family(fonts.count() - 1).c_str(), fonts.font(fonts.count() - 1).c_str(),
               fonts.count());
    trace.info(s_initMemory, memorySize, scrollbarName.c_str(), skinIndex, memHandling, screenWidth, screenHeight);
    trace.info(s_initVersion, s_versionId);
    trace.info(s_initVersion, s_versionChange);
    if (params.m_hasHomeUrl)
        m_homeUrl = params.m_homeUrl;
    CBrowserInitMsg *msg = new CBrowserInitMsg(5, width, height, cid, params, fonts, proxies, memorySize, scrollbar,
                                               skinIndex, memHandling, screenWidth, screenHeight);
    m_queue->post(0, msg);
}

void CSGBrowserImpl::restartBrowser()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(s_restartBrowser);
    CBrowserWindowMsg *msg = new CBrowserWindowMsg(2, 5, 0);
    m_queue->post(0, msg);
    if (m_dnsThread)
        m_dnsThread->cancelAll();
    if (m_netReadThread) {
        m_netReadThread->cancelAll();
        CHBMutexGuard guard(&m_readMutex);
        m_readDescriptors.resize(0, 0);
    }
    if (m_netConnectThread) {
        m_netConnectThread->cancelAll();
        CHBMutexGuard guard(&m_connectMutex);
        m_connectRequests.clear();
    }
    m_windows->closeAll();
}

void CSGBrowserImpl::processEvent(const CBrowserCanOpenWndEvent &event)
{
    CHBTrace trace(&traceEvent);
    const CBrowserCanOpenWndData &data = event.data();
    CHBString role = data.m_role.get();
    int width = data.m_width;
    int height = data.m_height;
    m_windows->openWindow(role, width, height, 0, CBrowserWindowCallback(m_queue));
    if (!m_windows->window(0)) {
        hbAssertFailed(1203, s_file);
    } else {
        int open = data.m_open;
        CBrowserCanOpenWndMsg *msg = new CBrowserCanOpenWndMsg(1, open, width, height);
        m_queue->post(0, msg);
        const char *openText = data.m_open ? s_true : s_false;
        trace.info(s_canOpenWindow, width, height, openText);
    }
}

void CSGBrowserImpl::newWindow(const CHBString &role, const int &width, const int &height, const int &cid,
                               const CBrowserWindowSet &settings)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(s_newWindow, role.c_str(), width, height, cid);
    m_windows->openWindow(role, width, height, cid, CBrowserWindowCallback(m_queue));
    if (m_windows->window(0)) {
        CBrowserNewWindowMsg *msg;
        {
            CBrowserWindowSet copy(settings);
            msg = new CBrowserNewWindowMsg(12, width, height, cid, copy);
        }
        m_queue->post(0, msg);
    } else {
        hbAssertFailed(956, s_file);
        trace.warning(s_noWindow);
    }
}
