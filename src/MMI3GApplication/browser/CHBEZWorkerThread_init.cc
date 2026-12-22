/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CBrowserFontListD1Ev=0x08f6f58c _ZN16CBrowserInitDataC1ERKi=0x083a505c _ZN16CBrowserInitDataD1Ev=0x083a506e _ZN17CBrowserErrorDataC1ERKii=0x083a54fc _ZN17CBrowserErrorDataD1Ev=0x083a5510 _ZN19CBrowserPreferencesD1Ev=0x08f664c4 _ZN23CBrowserScrollbarConfigC1ERKS_=0x08f66b20 _ZN23CBrowserScrollbarConfigD1Ev=0x08f66b5c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094ece74");
extern const char s_true[] __asm__("s_094ecef4");
extern const char s_false[] __asm__("s_094ecefc");
extern const char s_bottom[] __asm__("s_094ee124");
extern const char s_top[] __asm__("s_094ee12c");
extern const char s_right[] __asm__("s_094ee130");
extern const char s_left[] __asm__("s_094ee138");
extern const char s_scrollbars[] __asm__("s_094ee140");
extern const char s_startFailed[] __asm__("s_094ee194");
extern const char s_fontCount[] __asm__("s_094ee1bc");
extern const char s_registerFailed[] __asm__("s_094ee1d4");
extern const char s_notActivated[] __asm__("s_094ee1f8");
extern const char s_pluginType[] __asm__("s_094ee218");
extern const char s_pluginSuffixes[] __asm__("s_094ee234");
extern const char s_pluginFailed[] __asm__("s_094ee240");

extern const CHBTraceInfo traceInit __asm__("d_09cd9978");

class CBrowserErrorData {
public:
    CBrowserErrorData(const int &code, int detail);
    ~CBrowserErrorData();

private:
    int m_0[2];
};

class CBrowserInitData {
public:
    CBrowserInitData(const int &result);
    ~CBrowserInitData();

private:
    int m_0[1];
};

class CHBBrowserSkin {
public:
    static CHBBrowserSkin *instance() __asm__("FUN_083c7a3c");
    virtual ~CHBBrowserSkin();
    virtual void setSkin(int index);
    virtual void attach(void *browser, int index);
};

struct CBrowserInstance {
    int m_0[9];
    int m_plugins;
};

void postEvent(const CBrowserErrorData &data) __asm__("FUN_083af190");
void postEvent(const CBrowserInitData &data) __asm__("FUN_083b153c");
void *browserAllocate(unsigned size) __asm__("FUN_083ad5b0");
void browserFree(void *address) __asm__("FUN_083ad5ec");
void browserCallback(void *window, int event, int argument) __asm__("FUN_083ad65c");
void setProxyPorts(int http, int https, int other) __asm__("FUN_08a119f8");
int registerPlugin(int *plugins, const char *type, const char *suffixes, int index, int a, int b)
    __asm__("FUN_08b0557c");
void setWindowCallback(void *window, void (*callback)(void *, int, int), int argument) __asm__("FUN_08a018a4");
void initializeCallbacks(CBrowserCallbacks *callbacks, int a) __asm__("FUN_08a11990");
CBrowserCallbacks *installCallbacks(void *browser, CBrowserCallbacks *callbacks) __asm__("FUN_08a018e0");
CBrowserScrollbar *createVScrollbar(CHBEZPlusWave *wave, int screenWidth, int screenHeight,
                                    CBrowserScrollbarConfig config, int skin) __asm__("FUN_083c7798");
CBrowserScrollbar *createHScrollbar(CHBEZPlusWave *wave, int screenWidth, int screenHeight,
                                    CBrowserScrollbarConfig config, int skin) __asm__("FUN_083c7848");

void CHBEZWorkerThread::processInit(const CBrowserInitMsg *msg)
{
    CHBTrace trace(&traceInit);
    int result = 2;
    if (!isInitialized() && msg) {
        CBrowserScrollbarConfig scrollbars = msg->scrollbars();
        int handling = msg->m_memoryHandling;
        int size = msg->m_memorySize;
        CBrowserPreferences preferences = msg->preferences();
        m_width = msg->m_width;
        m_height = msg->m_height;
        m_horizontalBar = 0;
        m_verticalBar = 0;
        int memorySize = m_memory.configure(size, handling);
        if (restartBrowser()) {
            if (!m_observer) {
                hbAssertFailed(295, s_file);
                postEvent(CBrowserErrorData(0x80000001, 0));
                return;
            }
            m_observer->m_scrollbars = msg->m_showScrollbars;
            m_observer->m_horizontalSize = scrollbars.m_horizontal.m_thickness;
            m_observer->m_verticalSize = scrollbars.m_vertical.m_thickness;
            m_observer->m_hideHorizontal = scrollbars.m_horizontal.m_hidden;
            m_observer->m_hideVertical = scrollbars.m_vertical.m_hidden;
            m_observer->m_horizontalLocation = scrollbars.m_horizontal.m_location;
            m_observer->m_verticalLocation = scrollbars.m_vertical.m_location;
            trace.info(s_scrollbars, m_observer->m_scrollbars ? s_true : s_false, m_observer->m_horizontalSize,
                       m_observer->m_hideHorizontal ? s_true : s_false,
                       m_observer->m_horizontalLocation == 3 ? s_bottom : s_top, m_observer->m_verticalSize,
                       m_observer->m_hideVertical ? s_true : s_false,
                       m_observer->m_verticalLocation == 1 ? s_right : s_left);
            CHBEZPlusWave *engine = m_engine;
            if (engine) {
                int context = msg->m_context;
                engine->setContext(context);
                engine->setPreferredSize(msg->m_screenWidth, msg->m_screenHeight);
                m_pool->initialize();
                m_skinIndex = msg->m_skinIndex;
                CHBBrowserSkin::instance()->setSkin(m_skinIndex);
                CBrowserStartup startup;
                startup.m_0 = 0;
                startup.m_24 = 0;
                startup.m_allocate = browserAllocate;
                startup.m_memorySize = memorySize;
                startup.m_12 = 1;
                startup.m_free = browserFree;
                void *browser = m_front->start(m_observer, startup);
                if (!browser) {
                    trace.error(s_startFailed);
                    deleteBrowser(true);
                    m_memory.releaseAll();
                } else {
                    if (preferences.m_212)
                        setProxyPorts(preferences.m_456[0], preferences.m_456[1], preferences.m_456[2]);
                    if (preferences.m_184 && !preferences.m_428)
                        m_firstWindow = 1;
                    CBrowserFontList fonts = msg->fonts();
                    unsigned count = fonts.count();
                    trace.info(s_fontCount, count);
                    for (unsigned i = 0; i < count; i++) {
                        int failed = m_fonts->registerFamily(fonts.family(i), fonts.fileName(i), fonts.style(i)) ^ 1;
                        if (failed)
                            trace.warning(s_registerFailed);
                    }
                    setDefaultPreferences();
                    if (applyPreferences(preferences))
                        trace.info(s_notActivated);
                    if (registerPlugin(&((CBrowserInstance *)m_front->browser())->m_plugins, s_pluginType,
                                       s_pluginSuffixes, -1, 0, 1) == -1)
                        trace.warning(s_pluginFailed);
                    setWindowCallback(m_front->window(), browserCallback, 0);
                    result = 0;
                    if (m_observer->m_scrollbars == 1) {
                        m_observer->m_verticalBar =
                            createVScrollbar(engine, m_width, m_height, scrollbars, m_skinIndex);
                        m_observer->m_horizontalBar =
                            createHScrollbar(engine, m_width, m_height, scrollbars, m_skinIndex);
                    }
                    initializeCallbacks(&m_callbacks, 0);
                    installCallbacks(browser, &m_callbacks);
                    m_initialized = 1;
                    m_certificateCount = 0;
                }
            }
        }
    } else {
        result = 1;
    }
    postEvent(CBrowserInitData(result));
}
