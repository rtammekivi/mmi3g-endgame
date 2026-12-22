/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CBrowserConfigC1Ev=0x0882383c _ZN14CBrowserConfigD1Ev=0x088237d0 _ZN13CHBBrowserMapC1Ev=0x08f6f5c0 _ZN13CHBBrowserMapD1Ev=0x08f6f58c _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo configTrace __asm__("d_09cfc470");
extern const char sourceFile[] __asm__("s_096524d0");
extern const char emptyText[] __asm__("s_096527bc");
extern const char keySlsMode[] __asm__("s_0965316c");
extern const char keyWorkingMemory[] __asm__("s_09653178");
extern const char defaultBookmarkPath[] __asm__("s_09653188");
extern const char keyBookmarkPath[] __asm__("s_096531ac");
extern const char defaultCookiePath[] __asm__("s_096531bc");
extern const char keyCookiePathname[] __asm__("s_096531e4");
extern const char keyProxy[] __asm__("s_096531f4");
extern const char proxyHB[] __asm__("s_096531fc");
extern const char proxyHBAddress[] __asm__("s_09653200");
extern const char keyL1cacheContentsize[] __asm__("s_0965320c");
extern const char keyL1cacheEntries[] __asm__("s_09653220");
extern const char keyL1cacheTotalsize[] __asm__("s_09653230");
extern const char keyLayerX[] __asm__("s_09653244");
extern const char keyLayerY[] __asm__("s_0965324c");
extern const char keyLayerWidth[] __asm__("s_09653254");
extern const char keyLayerHeight[] __asm__("s_09653260");
extern const char keyWindowWidth[] __asm__("s_09653270");
extern const char keyWindowHeight[] __asm__("s_09653280");
extern const char keyTimeoutConnect[] __asm__("s_09653290");
extern const char keyTimeoutRequest[] __asm__("s_096532a0");
extern const char keyTimeoutResponse[] __asm__("s_096532b0");
extern const char keyDynamicMediaChange[] __asm__("s_096532c4");
extern const char keySkipNonexistingFiles[] __asm__("s_096532dc");
extern const char msgCreatingFontMap[] __asm__("s_096532f4");
extern const char msgFontMapDeleted[] __asm__("s_0965330c");
extern const char keyFontPathN[] __asm__("s_09653324");
extern const char keyFontFamilyN[] __asm__("s_09653334");
extern const char msgFontAdded[] __asm__("s_09653344");
extern const char msgDefaultFontAdded[] __asm__("s_09653368");
extern const char msgHomeUrlRead[] __asm__("s_096533a0");
extern const char keyHomeUrl[] __asm__("s_09653394");
extern const char msgMetafileValid[] __asm__("s_096533c8");
extern const char msgLanguageAvailable[] __asm__("s_096533f0");
extern const char msgHomeUrl[] __asm__("s_09653414");
extern const char msgMetafileInvalid[] __asm__("s_09653424");
extern const char msgLanguageMissing[] __asm__("s_0965344c");
extern const char msgHomeUrlFromConfig[] __asm__("s_09653474");
extern const char defaultUrlTemplate[] __asm__("s_09653494");
extern const char keyUrlTemplate[] __asm__("s_096534ac");
extern const char keyFilenotfoundUrl[] __asm__("s_096534bc");
extern const char keyScrollbarStyle[] __asm__("s_096534d8");
extern const char defaultStyle[] __asm__("s_096534d0");
extern const char keyScrollbarSize[] __asm__("s_096534e8");
extern const char keyScrollbarHorColorFg[] __asm__("s_096534f8");
extern const char keyScrollbarHorColorBg[] __asm__("s_09653510");
extern const char keyScrollbarVerColorFg[] __asm__("s_09653528");
extern const char keyScrollbarVerColorBg[] __asm__("s_09653540");
extern const char keyScrollbarCornerColorBg[] __asm__("s_09653558");
extern const char keyScrollbarHorImgHead[] __asm__("s_09653574");
extern const char keyScrollbarHorImgBody[] __asm__("s_0965358c");
extern const char keyScrollbarHorImgTail[] __asm__("s_096535a4");
extern const char keyScrollbarVerImgHead[] __asm__("s_096535bc");
extern const char keyScrollbarVerImgBody[] __asm__("s_096535d4");
extern const char keyScrollbarVerImgTail[] __asm__("s_096535ec");
extern const char keyScrollbarHorMarginLeft[] __asm__("s_09653604");
extern const char keyScrollbarHorMarginRight[] __asm__("s_09653620");
extern const char keyScrollbarHorMarginTop[] __asm__("s_0965363c");
extern const char keyScrollbarHorMarginBottom[] __asm__("s_09653658");
extern const char keyScrollbarHorHeadSize[] __asm__("s_09653674");
extern const char keyScrollbarHorBodyMinSize[] __asm__("s_0965368c");
extern const char keyScrollbarHorTailSize[] __asm__("s_096536a8");
extern const char keyScrollbarVerMarginLeft[] __asm__("s_096536c0");
extern const char keyScrollbarVerMarginRight[] __asm__("s_096536dc");
extern const char keyScrollbarVerMarginTop[] __asm__("s_096536f8");
extern const char keyScrollbarVerMarginBottom[] __asm__("s_09653714");
extern const char keyScrollbarVerHeadSize[] __asm__("s_09653730");
extern const char keyScrollbarVerBodyMinSize[] __asm__("s_09653748");
extern const char keyScrollbarVerTailSize[] __asm__("s_09653764");
extern const char keyScrollbarHorSize[] __asm__("s_0965377c");
extern const char keyScrollbarVerSize[] __asm__("s_09653790");
extern const char msgSettingParameters[] __asm__("s_096537a4");
extern const char keyWindowLayout[] __asm__("s_096537c8");
extern const char keyProgressiveRendering[] __asm__("s_096537d8");
extern const char keyAntiAlias[] __asm__("s_096537f0");
extern const char keyDeleteImageContent[] __asm__("s_096537fc");
extern const char defaultInput[] __asm__("s_09653814");
extern const char keyDefaultInput[] __asm__("s_0965381c");
extern const char keyZoomInitial[] __asm__("s_0965382c");
extern const char keyZoomMin[] __asm__("s_0965383c");
extern const char keyZoomMax[] __asm__("s_09653848");
extern const char keyZoomFactor[] __asm__("s_09653854");
extern const char keyScrollDxFactor[] __asm__("s_09653860");
extern const char keyScrollDyFactor[] __asm__("s_09653874");
extern const char keyScrollDxMin[] __asm__("s_09653888");
extern const char keyScrollDyMin[] __asm__("s_09653898");
extern const char keyScrollDxMax[] __asm__("s_096538a8");
extern const char keyScrollDyMax[] __asm__("s_096538b8");
extern const char keyScrollSteps[] __asm__("s_096538c8");
extern const char keyScrollTimerInterval[] __asm__("s_096538d8");
extern const char keyFocusReverse[] __asm__("s_096538f0");
extern const char keyDefaultCss[] __asm__("s_09653900");
extern const char keyTopLinkSel[] __asm__("s_0965390c");
extern const char keyTopLinkSelDelay[] __asm__("s_0965391c");
extern const int maxFonts __asm__("d_09657394");
extern const char *defaultFontFamily __asm__("d_09a3ba90");
extern const char *defaultFontPath __asm__("d_09a3ba8c");
extern const char *styleProject __asm__("d_09a3ba80");
extern const char *styleNative __asm__("d_09a3ba78");
extern const char *styleImage __asm__("d_09a3ba7c");
extern const CHBString downloadInstance __asm__("d_09cfc264");
void assertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CBrowserConfig {
public:
    CBrowserConfig();
    ~CBrowserConfig();
    int load(const char *fileName) __asm__("FUN_088242a8");
    int getBool(const char *name, int defaultValue) __asm__("FUN_0882397c");
    int getInt32(const char *name, int defaultValue) __asm__("FUN_08823b70");
    CHBString getString(const char *name, const char *defaultValue) __asm__("FUN_08823d18");

private:
    int m_0[8];
};

class CHBBrowserMap {
public:
    CHBBrowserMap();
    ~CHBBrowserMap();
    void set(const CHBString &name, const CHBString &file, int size) __asm__("FUN_08f6f7c8");

private:
    int m_0[12];
};

struct SBrowserLanguage {
    CHBString m_name;
    CHBString m_title;
    CHBString m_homeUrl;
};

class CBrowserMedium {
public:
    int isValid() const __asm__("FUN_0881f7a8");
    int hasLanguage(CHBString language) const __asm__("FUN_08820074");
    const SBrowserLanguage &language(CHBString language) const __asm__("FUN_0881ffd4");
};

class CBrowserMediaMgr {
public:
    CBrowserMedium *currentMedium() __asm__("FUN_088225c4");

private:
    int m_0[33];
};

class CBrowserActivation {
public:
    const char *name() const __asm__("FUN_0881f348");

private:
    int m_0[3];
};

class CBrowserPresCtrl {
public:
    void loadConfig(const CHBString &fileName) __asm__("FUN_08814abc");

private:
    CHBString currentLanguage() __asm__("FUN_08812218");

    int m_0[172];
    CHBBrowserMap *m_fontMap;
    int m_slsMode;
    int m_696[2];
    int m_workingMemory;
    int m_scrollbarStyle;
    int m_horColorFg;
    int m_horColorBg;
    int m_verColorFg;
    int m_verColorBg;
    int m_cornerColorBg;
    CHBString m_horImageHead;
    CHBString m_horImageBody;
    CHBString m_horImageTail;
    CHBString m_verImageHead;
    CHBString m_verImageBody;
    CHBString m_verImageTail;
    int m_horMarginLeft;
    int m_horMarginRight;
    int m_horMarginTop;
    int m_horMarginBottom;
    int m_horHeadSize;
    int m_horBodyMinSize;
    int m_horTailSize;
    int m_verMarginLeft;
    int m_verMarginRight;
    int m_verMarginTop;
    int m_verMarginBottom;
    int m_verHeadSize;
    int m_verBodyMinSize;
    int m_verTailSize;
    int m_horSize;
    int m_verSize;
    int m_scrollbarSize;
    CHBString m_bookmarkPath;
    CHBString m_cookiePath;
    CHBString m_homeUrl;
    CHBString m_urlTemplate;
    CHBString m_fileNotFoundUrl;
    CHBString m_proxy;
    int m_useProxy;
    CHBString m_defaultInput;
    int m_windowLayout;
    int m_progressiveRendering;
    int m_antiAlias;
    int m_deleteImageContent;
    int m_872;
    int m_zoomInitial;
    int m_zoomMin;
    int m_zoomMax;
    int m_zoomFactor;
    int m_892;
    int m_cacheContentSize;
    int m_cacheEntries;
    int m_cacheTotalSize;
    int m_connectTimeout;
    int m_requestTimeout;
    int m_responseTimeout;
    int m_dynamicMediaChange;
    int m_checkFiles;
    CHBString m_defaultCss;
    int m_topLinkSelection;
    int m_936[3];
    CBrowserMediaMgr m_mediaMgr;
    CBrowserActivation m_activation;
    int m_1092;
    int m_layerX;
    int m_layerY;
    int m_layerWidth;
    int m_layerHeight;
    int m_windowWidth;
    int m_windowHeight;
    int m_1120[9];
    int m_focusReverse;
    int m_1160[3];
    int m_scrollSteps;
    int m_1176[2];
    int m_scrollDxFactor;
    int m_scrollDyFactor;
    int m_scrollDxMin;
    int m_scrollDxMax;
    int m_scrollDyMin;
    int m_scrollDyMax;
    int m_scrollInterval;
    int m_1212[9];
    int m_topLinkDelay;
};

void CBrowserPresCtrl::loadConfig(const CHBString &fileName)
{
    CHBTrace trace(&configTrace);
    CBrowserConfig config;
    config.load(fileName.c_str());
    m_slsMode = config.getBool(keySlsMode, 0);
    m_workingMemory = config.getInt32(keyWorkingMemory, 4);
    m_bookmarkPath = config.getString(keyBookmarkPath, defaultBookmarkPath);
    m_cookiePath = config.getString(keyCookiePathname, defaultCookiePath);
    m_proxy = config.getString(keyProxy, emptyText);
    m_proxy = CHBString(proxyHB) == m_proxy ? CHBString(proxyHBAddress) : m_proxy;
    m_useProxy = CHBString(emptyText) != m_proxy;
    m_cacheContentSize = config.getInt32(keyL1cacheContentsize, 0);
    m_cacheEntries = config.getInt32(keyL1cacheEntries, 0);
    m_cacheTotalSize = config.getInt32(keyL1cacheTotalsize, 0);
    m_layerX = config.getInt32(keyLayerX, 0);
    m_layerY = config.getInt32(keyLayerY, 0);
    m_layerWidth = config.getInt32(keyLayerWidth, 800);
    m_layerHeight = config.getInt32(keyLayerHeight, 480);
    m_windowWidth = config.getInt32(keyWindowWidth, m_layerWidth);
    m_windowHeight = config.getInt32(keyWindowHeight, m_layerHeight);
    m_connectTimeout = config.getInt32(keyTimeoutConnect, 20000);
    m_requestTimeout = config.getInt32(keyTimeoutRequest, 20000);
    m_responseTimeout = config.getInt32(keyTimeoutResponse, 20000);
    m_dynamicMediaChange = config.getBool(keyDynamicMediaChange, 0);
    m_checkFiles = config.getBool(keySkipNonexistingFiles, 1);
    trace.info(msgCreatingFontMap);
    if (m_fontMap) {
        trace.info(msgFontMapDeleted);
        delete m_fontMap;
    }
    m_fontMap = new CHBBrowserMap;
    CHBString pathKey;
    CHBString familyKey;
    int i;
    for (i = 0; i < maxFonts; i++) {
        pathKey.format(keyFontPathN, i);
        familyKey.format(keyFontFamilyN, i);
        CHBString path = config.getString(pathKey.c_str(), emptyText);
        CHBString family = config.getString(familyKey.c_str(), emptyText);
        int incomplete = !((path == CHBString(emptyText) && family == CHBString(emptyText))
                           || (path != CHBString(emptyText) && family != CHBString(emptyText)));
        if (incomplete)
            assertFailed(1523, sourceFile);
        int last = path == CHBString(emptyText) || family == CHBString(emptyText);
        if (last)
            break;
        if (trace.isEnabled(64))
            trace.debug(msgFontAdded, i, family.c_str(), path.c_str());
        m_fontMap->set(family, path, 0);
    }
    if (i == 0) {
        CHBString family(defaultFontFamily);
        CHBString path(defaultFontPath);
        if (trace.isEnabled(64))
            trace.debug(msgDefaultFontAdded, family.c_str(), path.c_str());
        m_fontMap->set(family, path, 0);
    }
    CHBString instance(m_activation.name());
    if (instance != downloadInstance) {
        m_homeUrl = config.getString(keyHomeUrl, emptyText);
        if (trace.isEnabled(64))
            trace.debug(msgHomeUrlRead, m_homeUrl.c_str());
    } else {
        CBrowserMedium *medium = m_mediaMgr.currentMedium();
        if (medium->isValid()) {
            trace.info(msgMetafileValid);
            CHBString language = currentLanguage();
            if (medium->hasLanguage(language)) {
                if (trace.isEnabled(64))
                    trace.debug(msgLanguageAvailable, language.c_str());
                const SBrowserLanguage &entry = medium->language(language);
                m_homeUrl = entry.m_homeUrl;
                if (trace.isEnabled(64))
                    trace.debug(msgHomeUrl, m_homeUrl.c_str());
            } else {
                trace.info(msgMetafileInvalid);
                if (trace.isEnabled(64))
                    trace.debug(msgLanguageMissing, language.c_str());
                m_homeUrl = config.getString(keyHomeUrl, emptyText);
                if (trace.isEnabled(64))
                    trace.debug(msgHomeUrlFromConfig, m_homeUrl.c_str());
            }
        } else {
            m_homeUrl = config.getString(keyHomeUrl, emptyText);
            if (trace.isEnabled(64))
                trace.debug(msgHomeUrlRead, m_homeUrl.c_str());
        }
    }
    m_urlTemplate = config.getString(keyUrlTemplate, defaultUrlTemplate);
    m_fileNotFoundUrl = config.getString(keyFilenotfoundUrl, emptyText);
    CHBString style;
    style = config.getString(keyScrollbarStyle, defaultStyle);
    if (style == CHBString(styleProject)) {
        m_scrollbarStyle = 0;
    } else if (style == CHBString(styleNative)) {
        m_scrollbarStyle = 2;
        m_scrollbarSize = config.getInt32(keyScrollbarSize, 15);
    } else if (style == CHBString(styleImage)) {
        m_scrollbarStyle = 1;
        m_horColorFg = config.getInt32(keyScrollbarHorColorFg, 0xffffff);
        m_horColorBg = config.getInt32(keyScrollbarHorColorBg, 0x666666);
        m_verColorFg = config.getInt32(keyScrollbarVerColorFg, 0xffffff);
        m_verColorBg = config.getInt32(keyScrollbarVerColorBg, 0x666666);
        m_cornerColorBg = config.getInt32(keyScrollbarCornerColorBg, 0x666666);
        m_horImageHead = config.getString(keyScrollbarHorImgHead, emptyText);
        m_horImageBody = config.getString(keyScrollbarHorImgBody, emptyText);
        m_horImageTail = config.getString(keyScrollbarHorImgTail, emptyText);
        m_verImageHead = config.getString(keyScrollbarVerImgHead, emptyText);
        m_verImageBody = config.getString(keyScrollbarVerImgBody, emptyText);
        m_verImageTail = config.getString(keyScrollbarVerImgTail, emptyText);
        m_horMarginLeft = config.getInt32(keyScrollbarHorMarginLeft, 0);
        m_horMarginRight = config.getInt32(keyScrollbarHorMarginRight, 4);
        m_horMarginTop = config.getInt32(keyScrollbarHorMarginTop, 1);
        m_horMarginBottom = config.getInt32(keyScrollbarHorMarginBottom, 1);
        m_horHeadSize = config.getInt32(keyScrollbarHorHeadSize, 3);
        m_horBodyMinSize = config.getInt32(keyScrollbarHorBodyMinSize, 6);
        m_horTailSize = config.getInt32(keyScrollbarHorTailSize, 3);
        m_verMarginLeft = config.getInt32(keyScrollbarVerMarginLeft, 0);
        m_verMarginRight = config.getInt32(keyScrollbarVerMarginRight, 4);
        m_verMarginTop = config.getInt32(keyScrollbarVerMarginTop, 1);
        m_verMarginBottom = config.getInt32(keyScrollbarVerMarginBottom, 1);
        m_verHeadSize = config.getInt32(keyScrollbarVerHeadSize, 3);
        m_verBodyMinSize = config.getInt32(keyScrollbarVerBodyMinSize, 6);
        m_verTailSize = config.getInt32(keyScrollbarVerTailSize, 3);
        m_horSize = config.getInt32(keyScrollbarHorSize, 15);
        m_verSize = config.getInt32(keyScrollbarVerSize, 15);
    }
    trace.info(msgSettingParameters);
    m_windowLayout = config.getInt32(keyWindowLayout, 1);
    m_progressiveRendering = config.getBool(keyProgressiveRendering, 0);
    m_antiAlias = config.getBool(keyAntiAlias, 0);
    m_deleteImageContent = config.getBool(keyDeleteImageContent, 1);
    m_defaultInput = config.getString(keyDefaultInput, defaultInput);
    m_zoomInitial = config.getInt32(keyZoomInitial, 100);
    m_zoomMin = config.getInt32(keyZoomMin, 50);
    m_zoomMax = config.getInt32(keyZoomMax, 200);
    m_zoomFactor = config.getInt32(keyZoomFactor, 5);
    m_scrollDxFactor = config.getInt32(keyScrollDxFactor, 3);
    m_scrollDyFactor = config.getInt32(keyScrollDyFactor, 3);
    m_scrollDxMin = config.getInt32(keyScrollDxMin, 1);
    m_scrollDyMin = config.getInt32(keyScrollDyMin, 1);
    m_scrollDxMax = config.getInt32(keyScrollDxMax, 50);
    m_scrollDyMax = config.getInt32(keyScrollDyMax, 50);
    m_scrollSteps = config.getInt32(keyScrollSteps, 3);
    m_scrollInterval = config.getInt32(keyScrollTimerInterval, 100);
    m_focusReverse = config.getBool(keyFocusReverse, 0);
    m_defaultCss = config.getString(keyDefaultCss, emptyText);
    m_topLinkSelection = config.getBool(keyTopLinkSel, 0);
    m_topLinkDelay = config.getInt32(keyTopLinkSelDelay, 300);
}
