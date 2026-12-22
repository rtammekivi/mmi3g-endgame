/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094f0940");
extern const char s_on[] __asm__("s_094f0958");
extern const char s_off[] __asm__("s_094f095c");
extern const char s_antiAliasing[] __asm__("s_094f0960");
extern const char s_defaultStyleSheet[] __asm__("s_094f0978");
extern const char s_useDefaultCss[] __asm__("s_094f0994");
extern const char s_frameSet[] __asm__("s_094f09ac");
extern const char s_fileAccess[] __asm__("s_094f09c4");
extern const char s_focusOutlineWidth[] __asm__("s_094f09d8");
extern const char s_true[] __asm__("s_094f09fc");
extern const char s_false[] __asm__("s_094f0a04");
extern const char s_httpAccess[] __asm__("s_094f0a0c");
extern const char s_acceptPrefix[] __asm__("s_094f0a20");
extern const char s_lineEnd[] __asm__("d_094f0a2c");
extern const char s_userAgent[] __asm__("s_094f0a30");
extern const char s_fullAgent[] __asm__("s_094f0a44");
extern const char s_connectTimeout[] __asm__("s_094f0a70");
extern const char s_requestTimeout[] __asm__("s_094f0a8c");
extern const char s_responseTimeout[] __asm__("s_094f0aa4");
extern const char s_l1ContentSize[] __asm__("s_094f0abc");
extern const char s_l1Entries[] __asm__("s_094f0ad4");
extern const char s_l1TotalSize[] __asm__("s_094f0ae8");
extern const char s_l2ContentSize[] __asm__("s_094f0afc");
extern const char s_l2Entries[] __asm__("s_094f0b14");
extern const char s_l2TotalSize[] __asm__("s_094f0b28");
extern const char s_histories[] __asm__("s_094f0b3c");
extern const char s_runJavaScript[] __asm__("s_094f0b54");
extern const char s_scriptDisables[] __asm__("s_094f0b6c");
extern const char s_startPage[] __asm__("s_094f0b84");
extern const char s_useProxy[] __asm__("s_094f0b98");
extern const char s_proxyHost[] __asm__("s_094f0bac");
extern const char s_proxyHttpPort[] __asm__("s_094f0bc0");
extern const char s_proxyHttpsPort[] __asm__("s_094f0bd8");
extern const char s_bookmarkPath[] __asm__("s_094f0bf0");
extern const char s_webDataPath[] __asm__("s_094f0c08");
extern const char s_authDataPath[] __asm__("s_094f0c1c");
extern const char s_visitDataPath[] __asm__("s_094f0c34");
extern const char s_cookieDataPath[] __asm__("s_094f0c4c");
extern const char s_scrollbarSize[] __asm__("s_094f0c64");
extern const char s_scrollRange[] __asm__("s_094f0c7c");
extern const char s_cookieMode[] __asm__("s_094f0c90");
extern const char s_ask[] __asm__("s_094f0ca4");
extern const char s_acceptAlways[] __asm__("s_094f0ca8");
extern const char s_acceptNever[] __asm__("s_094f0cb8");
extern const char s_defaultCookie[] __asm__("s_094f0cc8");
extern const char s_popupBlockMode[] __asm__("s_094f0ce0");
extern const char s_blockNone[] __asm__("s_094f0cf8");
extern const char s_blockAll[] __asm__("s_094f0d08");
extern const char s_blockUnwanted[] __asm__("s_094f0d14");
extern const char s_defaultPopup[] __asm__("s_094f0d24");
extern const char s_cacheMode[] __asm__("s_094f0d40");
extern const char s_noCache[] __asm__("s_094f0d54");
extern const char s_netFirst[] __asm__("s_094f0d5c");
extern const char s_netFirstOnce[] __asm__("s_094f0d68");
extern const char s_cacheFirst[] __asm__("s_094f0d78");
extern const char s_cacheOnly[] __asm__("s_094f0d84");
extern const char s_defaultCache[] __asm__("s_094f0d90");
extern const char s_progressive[] __asm__("s_094f0da8");
extern const char s_useIdn[] __asm__("s_094f0dc8");
extern const char s_streams[] __asm__("s_094f0dd8");
extern const char s_noFrameBorder[] __asm__("s_094f0dec");
extern const char s_noScrollbar[] __asm__("s_094f0e04");
extern const char s_proxyKeepAlive[] __asm__("s_094f0e1c");
extern const char s_l2CacheDirectory[] __asm__("s_094f0e34");
extern const char s_cacheInUse[] __asm__("s_094f0e48");
extern const char s_invalidArgument[] __asm__("s_094f0e68");
extern const char s_noText[] __asm__("d_094f0e8c");
extern const char s_unknownResult[] __asm__("s_094f0e90");
extern const char s_cacheFailed[] __asm__("s_094f0ea8");
extern const char s_minimumFontSize[] __asm__("s_094f0ec4");
extern const char s_maximumFontSize[] __asm__("s_094f0ed8");
extern const char s_automaticFocusing[] __asm__("s_094f0eec");
extern const char s_enabled[] __asm__("s_094f0f08");
extern const char s_disabled[] __asm__("s_094f0f10");
extern const char s_askLeaveSecure[] __asm__("s_094f0f1c");
extern const char s_active[] __asm__("s_094f0f40");
extern const char s_inactive[] __asm__("s_094f0f48");
extern const char s_scrollbarMode[] __asm__("s_094f0f54");
extern const char s_closeConnections[] __asm__("s_094f0f6c");
extern const char s_whitePageSuppression[] __asm__("s_094f0f98");

extern const CHBTraceInfo tracePreferences __asm__("d_09cd9a20");

struct BrowserPreferences {
    int m_0;
    int m_httpAccess;
    int m_8[15];
    int m_cacheMode;
    int m_72[4];
    int m_cookieMode;
    int m_92[8];
    char *m_styleSheet;
    int m_128;
    int m_fileDenied;
    int m_136[11];
    int m_frameSet;
    int m_184[7];
    int m_focusOutlineWidth;
    int m_216[3];
    int m_connectTimeout;
    int m_232[4];
    int m_requestTimeout;
    int m_responseTimeout;
    int m_256;
    int m_retries;
    int m_pipelining;
    int m_maximumPipelines;
    int m_272[10];
    int m_l1ContentSize;
    int m_l1Entries;
    int m_l1TotalSize;
    int m_l2ContentSize;
    int m_l2Entries;
    int m_l2TotalSize;
    int m_336[6];
    int m_histories;
    int m_364[11];
    int m_streams;
    int m_412[21];
    char *m_userAgent;
    int m_500[13];
    int m_progressive;
    int m_proxyHttpPort;
    int m_proxyHttpsPort;
    void *m_proxyHost;
    int m_568[3];
    int m_runJavaScript;
    int m_584;
    int m_scriptDisables;
    int m_592[2];
    int m_proxyKeepAlive;
    int m_604[3];
    void *m_startPage;
    int m_620[9];
    int m_useIdn;
    int m_useProxy;
    int m_664[10];
    int m_hasHttpAccess;
    int m_708[15];
    int m_hasCacheMode;
    int m_772[4];
    int m_hasCookieMode;
    int m_792[8];
    int m_hasStyleSheet;
    int m_828;
    int m_hasFileDenied;
    int m_836[11];
    int m_hasFrameSet;
    int m_884[7];
    int m_hasFocusOutlineWidth;
    int m_916[3];
    int m_hasConnectTimeout;
    int m_932[4];
    int m_hasRequestTimeout;
    int m_hasResponseTimeout;
    int m_956;
    int m_hasRetries;
    int m_hasPipelining;
    int m_hasMaximumPipelines;
    int m_972[10];
    int m_hasL1ContentSize;
    int m_hasL1Entries;
    int m_hasL1TotalSize;
    int m_hasL2ContentSize;
    int m_hasL2Entries;
    int m_hasL2TotalSize;
    int m_1036[6];
    int m_hasHistories;
    int m_1064[11];
    int m_hasStreams;
    int m_1112[21];
    int m_hasUserAgent;
    int m_1200[13];
    int m_hasProgressive;
    int m_hasProxyHttpPort;
    int m_hasProxyHttpsPort;
    int m_hasProxyHost;
    int m_1268[3];
    int m_hasRunJavaScript;
    int m_1284;
    int m_hasScriptDisables;
    int m_1292[2];
    int m_hasProxyKeepAlive;
    int m_1304[3];
    int m_hasStartPage;
    int m_1320[9];
    int m_hasUseIdn;
    int m_hasUseProxy;
    int m_1364[9];
};

struct BrowserWindowStyle {
    int m_0[5];
    int m_popupBlockMode;
    int m_24[3];
    int m_scrollbarSize;
    int m_40[3];
    char *m_bookmarkPath;
    char *m_cookieDataPath;
    char *m_webDataPath;
    char *m_authDataPath;
    int m_68;
    char *m_visitDataPath;
    int m_76[21];
    int m_hasPopupBlockMode;
    int m_164[3];
    int m_hasScrollbarSize;
    int m_180[3];
    int m_hasBookmarkPath;
    int m_hasCookieDataPath;
    int m_hasWebDataPath;
    int m_hasAuthDataPath;
    int m_208;
    int m_hasVisitDataPath;
    int m_216[16];
};

struct BrowserFrameStyle {
    int m_0[26];
};

void readPreferences(CBrowserFront *front, BrowserPreferences *preferences, int panel) __asm__("FUN_083ac1d4");
void readStyle(CBrowserFront *front, BrowserWindowStyle *style, int panel) __asm__("FUN_083ac204");
void writePreferences(CBrowserFront *front, BrowserPreferences *preferences, BrowserWindowStyle *style)
    __asm__("FUN_083ac234");
void releasePreferences(CBrowserFront *front, BrowserPreferences *preferences) __asm__("FUN_083ac1ec");
void releaseStyle(CBrowserFront *front, BrowserWindowStyle *style) __asm__("FUN_083ac21c");
CHBString lastCharacters(const CHBString &text, int count) __asm__("FUN_0807923c");
void *frontRoot(CBrowserFront *front) __asm__("FUN_083ac174");
char *copyText(const char *text) __asm__("FUN_08b8f6ec");
void freeText(char *text) __asm__("FUN_08b03ec4");
void *createText(const char *text) __asm__("FUN_08aeea14");
void useDefaultCss(void *browser) __asm__("FUN_08a119d4");
int windowView(void *window) __asm__("FUN_08a01530");
int setScrollRange(int view, int unit, int range) __asm__("FUN_089f9358");
void initializeFrameStyle(BrowserFrameStyle *style) __asm__("FUN_08a3839c");
void setFrameBorder(BrowserFrameStyle *style, int width, int color, int flags) __asm__("FUN_08a383e4");
void applyFrameStyle(void *root, BrowserFrameStyle *style) __asm__("FUN_08a383cc");
void releaseFrameStyle(BrowserFrameStyle *style) __asm__("FUN_08a383b4");
int changeCacheDirectory(void *browser, const char *path, int length) __asm__("FUN_08a41014");
void getHorizontalScroll(int panel, int *position, int *page, int *extent, int *line) __asm__("FUN_08a11ad0");
void getVerticalScroll(int panel, int *position, int *page, int *extent, int *line) __asm__("FUN_08a11a20");

struct BrowserInstance {
    char m_0[12688];
    char *m_accept;
};

int CHBEZWorkerThread::applyPreferences(const CBrowserPreferences &preferences)
{
    CHBTrace trace(&tracePreferences);
    int result = 2;
    if ((!m_front && (hbAssertFailed(40, s_file), 1)) || (!m_fonts && (hbAssertFailed(40, s_file), 1)) ||
        (!m_observer && (hbAssertFailed(40, s_file), 1)))
        return result;
    if (m_initialized == 1 && (preferences.m_hasDefaultStyleSheet || preferences.m_hasFrameSet)) {
        result = 1;
    } else {
        int agentChanged = 0;
        BrowserPreferences engine;
        readPreferences(m_front, &engine, 0);
        BrowserWindowStyle style;
        readStyle(m_front, &style, 0);
        if (preferences.m_hasAntiAliasing) {
            trace.info(s_antiAliasing, preferences.m_antiAliasing ? s_on : s_off);
            m_fonts->setConfig(0, preferences.m_antiAliasing);
        }
        if (preferences.m_hasDefaultStyleSheet) {
            trace.info(s_defaultStyleSheet, preferences.m_defaultStyleSheet.c_str());
            engine.m_styleSheet = copyText(preferences.m_defaultStyleSheet.c_str());
            engine.m_hasStyleSheet = 1;
        }
        if (preferences.m_hasUseDefaultCss && preferences.m_useDefaultCss) {
            useDefaultCss(m_front->browser());
            trace.info(s_useDefaultCss);
        }
        if (preferences.m_hasFrameSet) {
            trace.info(s_frameSet, preferences.m_frameSet ? s_on : s_off);
            engine.m_frameSet = preferences.m_frameSet;
            engine.m_hasFrameSet = 1;
        }
        if (preferences.m_hasFileAccess) {
            trace.info(s_fileAccess, preferences.m_fileAccess ? s_on : s_off);
            engine.m_fileDenied = preferences.m_fileAccess ^ 1;
            engine.m_hasFileDenied = 1;
        }
        if (preferences.m_hasFocusOutlineWidth) {
            trace.info(s_focusOutlineWidth, preferences.m_focusOutlineWidth);
            engine.m_focusOutlineWidth = preferences.m_focusOutlineWidth;
            engine.m_hasFocusOutlineWidth = 1;
        }
        if (preferences.m_hasHttpAccess) {
            trace.info(s_httpAccess, preferences.m_httpAccess ? s_true : s_false);
            engine.m_httpAccess = preferences.m_httpAccess;
            engine.m_hasHttpAccess = 1;
        }
        if (preferences.m_hasAccept && !preferences.m_accept.isEmpty()) {
            CHBString prefix(s_acceptPrefix);
            CHBString lineEnd(s_lineEnd);
            CHBString accept;
            if (((BrowserInstance *)m_front->browser())->m_accept)
                freeText(((BrowserInstance *)m_front->browser())->m_accept);
            if (preferences.m_accept.left(8) == prefix) {
                accept = preferences.m_accept;
            } else {
                accept = prefix;
                accept += preferences.m_accept;
            }
            if (lastCharacters(preferences.m_accept, 1) != lineEnd)
                accept += lineEnd;
            ((BrowserInstance *)m_front->browser())->m_accept = copyText(accept.c_str());
        }
        if (preferences.m_hasUserAgent) {
            trace.info(s_userAgent, preferences.m_userAgent.c_str());
            m_homePage.setAgent(preferences.m_userAgent);
            agentChanged = 1;
        }
        if (preferences.m_hasHeaders) {
            int count = preferences.m_headers.count();
            for (int i = 0; i < count; i++)
                m_homePage.addHeader(preferences.m_headers.name(i), preferences.m_headers.value(i));
            agentChanged = 1;
        }
        if (agentChanged) {
            trace.info(s_fullAgent, m_homePage.text().c_str());
            engine.m_userAgent = copyText(m_homePage.text().c_str()), engine.m_hasUserAgent = 1;
        }
        if (preferences.m_hasConnectTimeout) {
            trace.info(s_connectTimeout, preferences.m_connectTimeout);
            if (!m_files)
                hbAssertFailed(173, s_file);
            else
                m_files->m_timeout = preferences.m_connectTimeout;
            engine.m_connectTimeout = preferences.m_connectTimeout;
            engine.m_hasConnectTimeout = 1;
        }
        if (preferences.m_hasRequestTimeout) {
            trace.info(s_requestTimeout, preferences.m_requestTimeout);
            engine.m_requestTimeout = preferences.m_requestTimeout;
            engine.m_hasRequestTimeout = 1;
        }
        if (preferences.m_hasResponseTimeout) {
            trace.info(s_responseTimeout, preferences.m_responseTimeout);
            engine.m_responseTimeout = preferences.m_responseTimeout;
            engine.m_hasResponseTimeout = 1;
        }
        if (preferences.m_hasL1ContentSize) {
            trace.info(s_l1ContentSize, preferences.m_l1ContentSize);
            engine.m_l1ContentSize = preferences.m_l1ContentSize;
            engine.m_hasL1ContentSize = 1;
        }
        if (preferences.m_hasL1Entries) {
            trace.info(s_l1Entries, preferences.m_l1Entries);
            engine.m_l1Entries = preferences.m_l1Entries;
            engine.m_hasL1Entries = 1;
        }
        if (preferences.m_hasL1TotalSize) {
            trace.info(s_l1TotalSize, preferences.m_l1TotalSize);
            engine.m_l1TotalSize = preferences.m_l1TotalSize;
            engine.m_hasL1TotalSize = 1;
        }
        if (preferences.m_hasL2ContentSize) {
            trace.info(s_l2ContentSize, preferences.m_l2ContentSize);
            engine.m_l2ContentSize = preferences.m_l2ContentSize;
            engine.m_hasL2ContentSize = 1;
        }
        if (preferences.m_hasL2Entries) {
            trace.info(s_l2Entries, preferences.m_l2Entries);
            engine.m_l2Entries = preferences.m_l2Entries;
            engine.m_hasL2Entries = 1;
        }
        if (preferences.m_hasL2TotalSize) {
            trace.info(s_l2TotalSize, preferences.m_l2TotalSize);
            engine.m_l2TotalSize = preferences.m_l2TotalSize;
            engine.m_hasL2TotalSize = 1;
        }
        if (preferences.m_hasHistories) {
            trace.info(s_histories, preferences.m_histories);
            engine.m_histories = preferences.m_histories;
            engine.m_hasHistories = 1;
        }
        if (preferences.m_hasRunJavaScript) {
            trace.info(s_runJavaScript, preferences.m_runJavaScript ? s_on : s_off);
            engine.m_runJavaScript = preferences.m_runJavaScript;
            engine.m_hasRunJavaScript = 1;
        }
        if (preferences.m_hasScriptDisables) {
            trace.info(s_scriptDisables, preferences.m_scriptDisables ? s_on : s_off);
            engine.m_scriptDisables = preferences.m_scriptDisables;
            engine.m_hasScriptDisables = 1;
        }
        if (preferences.m_hasStartPage) {
            trace.info(s_startPage, preferences.m_startPage.c_str());
            engine.m_startPage = createText(preferences.m_startPage.c_str());
            engine.m_hasStartPage = 1;
        }
        if (preferences.m_hasUseProxy) {
            trace.info(s_useProxy, preferences.m_useProxy ? s_on : s_off);
            engine.m_useProxy = preferences.m_useProxy;
            engine.m_hasUseProxy = 1;
        }
        if (preferences.m_hasProxyHost) {
            trace.info(s_proxyHost, preferences.m_proxyHost.c_str());
            engine.m_proxyHost = createText(preferences.m_proxyHost.c_str());
            engine.m_hasProxyHost = 1;
        }
        if (preferences.m_hasProxyHttpPort) {
            trace.info(s_proxyHttpPort, preferences.m_proxyHttpPort);
            engine.m_proxyHttpPort = preferences.m_proxyHttpPort;
            engine.m_hasProxyHttpPort = 1;
        }
        if (preferences.m_hasProxyHttpsPort) {
            trace.info(s_proxyHttpsPort, preferences.m_proxyHttpsPort);
            engine.m_proxyHttpsPort = preferences.m_proxyHttpsPort;
            engine.m_hasProxyHttpsPort = 1;
        }
        if (preferences.m_hasBookmarkPath) {
            trace.info(s_bookmarkPath, preferences.m_bookmarkPath.c_str());
            style.m_bookmarkPath = copyText(preferences.m_bookmarkPath.c_str());
            style.m_hasBookmarkPath = 1;
        }
        if (preferences.m_hasWebDataPath) {
            trace.info(s_webDataPath, preferences.m_webDataPath.c_str());
            style.m_webDataPath = copyText(preferences.m_webDataPath.c_str());
            style.m_hasWebDataPath = 1;
        }
        if (preferences.m_hasAuthDataPath) {
            trace.info(s_authDataPath, preferences.m_authDataPath.c_str());
            style.m_authDataPath = copyText(preferences.m_authDataPath.c_str());
            style.m_hasAuthDataPath = 1;
        }
        if (preferences.m_hasVisitDataPath) {
            trace.info(s_visitDataPath, preferences.m_visitDataPath.c_str());
            style.m_visitDataPath = copyText(preferences.m_visitDataPath.c_str());
            style.m_hasVisitDataPath = 1;
        }
        if (preferences.m_hasCookieDataPath) {
            trace.info(s_cookieDataPath, preferences.m_cookieDataPath.c_str());
            style.m_cookieDataPath = copyText(preferences.m_cookieDataPath.c_str());
            style.m_hasCookieDataPath = 1;
        }
        if (preferences.m_hasScrollbarSize) {
            trace.info(s_scrollbarSize, preferences.m_scrollbarSize);
            style.m_scrollbarSize = preferences.m_scrollbarSize;
            style.m_hasScrollbarSize = 1;
        }
        if (preferences.m_hasScrollRange) {
            trace.info(s_scrollRange, preferences.m_scrollRange);
            setScrollRange(windowView(m_front->window()), 10, preferences.m_scrollRange);
        }
        if (preferences.m_hasCookieMode) {
            int mode = 1;
            switch (preferences.m_cookieMode) {
            case 0:
                mode = 0;
                trace.info(s_cookieMode, s_ask);
                break;
            case 1:
                trace.info(s_cookieMode, s_acceptAlways);
                break;
            case 2:
                mode = 2;
                trace.info(s_cookieMode, s_acceptNever);
                break;
            default:
                mode = 1;
                trace.info(s_cookieMode, s_defaultCookie);
                break;
            }
            engine.m_cookieMode = mode;
            engine.m_hasCookieMode = 1;
        }
        if (preferences.m_hasPopupBlockMode) {
            int mode = 0;
            switch (preferences.m_popupBlockMode) {
            case 0:
                trace.info(s_popupBlockMode, s_blockNone);
                break;
            case 1:
                mode = 1;
                trace.info(s_popupBlockMode, s_blockAll);
                break;
            case 2:
                mode = 2;
                trace.info(s_popupBlockMode, s_blockUnwanted);
                break;
            default:
                mode = 0;
                trace.info(s_popupBlockMode, s_defaultPopup);
                break;
            }
            style.m_popupBlockMode = mode;
            style.m_hasPopupBlockMode = 1;
        }
        if (preferences.m_hasCacheMode) {
            int mode;
            switch (preferences.m_cacheMode) {
            case 0:
                mode = 0x200;
                trace.info(s_cacheMode, s_noCache);
                break;
            case 1:
                mode = 0x300;
                trace.info(s_cacheMode, s_netFirst);
                break;
            case 2:
                mode = 0x400;
                trace.info(s_cacheMode, s_netFirstOnce);
                break;
            case 3:
                mode = 0x500;
                trace.info(s_cacheMode, s_cacheFirst);
                break;
            case 4:
                mode = 0x600;
                trace.info(s_cacheMode, s_cacheOnly);
                break;
            default:
                mode = 0x400;
                trace.info(s_cacheMode, s_defaultCache);
                break;
            }
            engine.m_cacheMode = mode;
            engine.m_hasCacheMode = 1;
        }
        if (preferences.m_hasProgressiveRendering) {
            int progressive;
            if (preferences.m_progressiveRendering)
                progressive = 1;
            else
                progressive = 0;
            trace.info(s_progressive, preferences.m_progressiveRendering ? s_on : s_off);
            engine.m_progressive = progressive;
            engine.m_hasProgressive = 1;
        }
        if (preferences.m_hasUseIdn) {
            trace.info(s_useIdn, preferences.m_useIdn ? s_on : s_off);
            engine.m_useIdn = preferences.m_useIdn;
            engine.m_hasUseIdn = 1;
        }
        if (preferences.m_hasStreams) {
            trace.info(s_streams, preferences.m_streams);
            engine.m_streams = preferences.m_streams;
            engine.m_hasStreams = 1;
        }
        if (preferences.m_hasFrameBorder && !preferences.m_frameBorder) {
            trace.info(s_noFrameBorder);
            BrowserFrameStyle frame;
            initializeFrameStyle(&frame);
            setFrameBorder(&frame, 0, 0xff0000, 131);
            applyFrameStyle(frontRoot(m_front), &frame);
            releaseFrameStyle(&frame);
        }
        if (m_observer->m_scrollbars != 2) {
            trace.info(s_noScrollbar);
            style.m_scrollbarSize = 0;
            style.m_hasScrollbarSize = 1;
        }
        if (preferences.m_hasProxyKeepAlive) {
            trace.info(s_proxyKeepAlive, preferences.m_proxyKeepAlive ? s_on : s_off);
            engine.m_proxyKeepAlive = preferences.m_proxyKeepAlive;
            engine.m_hasProxyKeepAlive = 1;
        }
        engine.m_maximumPipelines = -1;
        engine.m_hasMaximumPipelines = 1;
        engine.m_pipelining = 0;
        engine.m_hasPipelining = 1;
        engine.m_retries = 15;
        engine.m_hasRetries = 1;
        writePreferences(m_front, &engine, &style);
        releasePreferences(m_front, &engine);
        releaseStyle(m_front, &style);
        if (preferences.m_hasL2CacheDirectory) {
            trace.info(s_l2CacheDirectory, preferences.m_l2CacheDirectory.c_str());
            int status = changeCacheDirectory(m_front->browser(), preferences.m_l2CacheDirectory.c_str(),
                preferences.m_l2CacheDirectory.length());
            CHBString text;
            switch (status) {
            case 0:
                break;
            case -2:
                text = CHBString(s_cacheInUse);
                break;
            case -1:
                text = CHBString(s_invalidArgument);
                break;
            case -6:
                text = CHBString(s_noText);
                break;
            default:
                text = CHBString(s_unknownResult);
                break;
            }
            if (status)
                trace.warning(s_cacheFailed, text.c_str());
        }
        if (preferences.m_hasMinimumFontSize) {
            trace.info(s_minimumFontSize, preferences.m_minimumFontSize);
            m_fonts->setConfig(5, preferences.m_minimumFontSize);
        }
        if (preferences.m_hasMaximumFontSize) {
            trace.info(s_maximumFontSize, preferences.m_maximumFontSize);
            m_fonts->setConfig(4, preferences.m_maximumFontSize);
        }
        if (preferences.m_hasAutomaticFocusing) {
            trace.info(s_automaticFocusing, preferences.m_automaticFocusing ? s_on : s_off);
            if (preferences.m_automaticFocusing)
                m_observer->m_focusEnabled = 1;
            else
                m_observer->m_focusEnabled = 0;
            m_observer->m_focus.m_element = 0;
            m_observer->m_focus.m_pending = 0;
        }
        if (preferences.m_hasAskLeaveSecure) {
            trace.info(s_askLeaveSecure, preferences.m_askLeaveSecure ? s_enabled : s_disabled);
            if (preferences.m_askLeaveSecure)
                m_observer->m_askLeaveSecure = 1;
            else
                m_observer->m_askLeaveSecure = 0;
        }
        if (preferences.m_hasScrollbarMode) {
            trace.info(s_scrollbarMode, preferences.m_scrollbarMode == 0 ? s_active : s_inactive);
            m_observer->m_scrollRange = preferences.m_scrollbarMode;
            if (m_engine && m_observer->m_scrollbars == 1) {
                int position;
                int page;
                int extent;
                int line;
                getHorizontalScroll(m_front->m_panel, &position, &page, &extent, &line);
                if (m_observer->m_verticalBar)
                    m_observer->m_verticalBar->update(position, extent, m_observer->m_scrollRange, 1, 0);
                getVerticalScroll(m_front->m_panel, &position, &page, &extent, &line);
                if (m_observer->m_horizontalBar)
                    m_observer->m_horizontalBar->update(position, extent, m_observer->m_scrollRange, 1, 0);
            }
        }
        if (preferences.m_hasCloseConnections) {
            trace.info(s_closeConnections, preferences.m_closeConnections ? s_on : s_off);
            m_closeConnections = preferences.m_closeConnections;
        }
        if (preferences.m_hasWhitePageSuppression) {
            trace.info(s_whitePageSuppression, preferences.m_whitePageSuppression ? s_on : s_off);
            m_waitReady = preferences.m_whitePageSuppression;
        }
        result = 0;
    }
    return result;
}
