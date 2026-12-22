/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094f0940");
extern const char s_noWidth[] __asm__("s_094f0fb8");
extern const char s_noHeight[] __asm__("s_094f0fe4");
extern const char s_fitDeprecated[] __asm__("s_094f1010");
extern const char s_on[] __asm__("s_094f0958");
extern const char s_off[] __asm__("s_094f095c");
extern const char s_fitNoEffect[] __asm__("s_094f105c");
extern const char s_tableDeprecated[] __asm__("s_094f1080");
extern const char s_tableLayout[] __asm__("s_094f10cc");
extern const char s_wrapAsIs[] __asm__("s_094f10e0");
extern const char s_justFit[] __asm__("s_094f10ec");
extern const char s_smartFit[] __asm__("s_094f10f8");
extern const char s_tableDefault[] __asm__("s_094f1104");
extern const char s_windowLayout[] __asm__("s_094f112c");
extern const char s_windowDefault[] __asm__("s_094f1144");
extern const char s_noWrapMode[] __asm__("s_094f1170");
extern const char s_mediaType[] __asm__("s_094f11a0");
extern const char s_defaultScreen[] __asm__("s_094f11fc");
extern const char s_background[] __asm__("s_094f1210");
extern const char s_true[] __asm__("s_094f09fc");
extern const char s_false[] __asm__("s_094f0a04");
extern const char s_imageDelete[] __asm__("s_094f1250");
extern const char s_aural[] __asm__("s_094f1198");
extern const char s_braille[] __asm__("s_094f11b8");
extern const char s_embossed[] __asm__("s_094f11c0");
extern const char s_handheld[] __asm__("s_094f11cc");
extern const char s_print[] __asm__("s_094f11d8");
extern const char s_projection[] __asm__("s_094f11e0");
extern const char s_screen[] __asm__("s_094f11ec");
extern const char s_tty[] __asm__("s_094f11f4");
extern const char s_tv[] __asm__("s_094f11f8");

extern const CHBTraceInfo tracePreferences __asm__("d_09cd9a20");


struct BrowserPreferences {
    int m_0[22];
    int m_88;
    int m_92[30];
    int m_focusOutlineWidth;
    int m_216[57];
    void *m_applicationCodeName;
    int m_448;
    void *m_applicationName;
    void *m_applicationVersion;
    int m_460[27];
    int m_568;
    int m_572[54];
    int m_788;
    int m_792[30];
    int m_912;
    int m_916[57];
    int m_hasApplicationCodeName;
    int m_1148;
    int m_hasApplicationName;
    int m_hasApplicationVersion;
    int m_1160[27];
    int m_1268;
    int m_1272[32];
};

struct BrowserWindowStyle {
    int m_0[2];
    int m_8;
    int m_12[2];
    int m_20;
    int m_24[4];
    int m_40;
    int m_44;
    int m_48[5];
    int m_68;
    int m_72[19];
    int m_148;
    int m_152[2];
    int m_160;
    int m_164[4];
    int m_180;
    int m_184;
    int m_188[5];
    int m_208;
    int m_212[17];
};

struct CPagePane {
    int m_0[3];
    int m_disabledImages;
};

void readPreferences(CBrowserFront *front, BrowserPreferences *preferences, int panel) __asm__("FUN_083ac1d4");
void readStyle(CBrowserFront *front, BrowserWindowStyle *style, int panel) __asm__("FUN_083ac204");
void writePreferences(CBrowserFront *front, BrowserPreferences *preferences, BrowserWindowStyle *style)
    __asm__("FUN_083ac234");
void releasePreferences(CBrowserFront *front, BrowserPreferences *preferences) __asm__("FUN_083ac1ec");
void releaseStyle(CBrowserFront *front, BrowserWindowStyle *style) __asm__("FUN_083ac21c");
void setMediaTypes(void *browser, void *pane, int types) __asm__("FUN_08a45284");
void setDisabledImages(void *browser, void *pane, int disabled) __asm__("FUN_08a451f0");
void redrawPane(void *browser, void *pane, int a, int b) __asm__("FUN_08a44fbc");
int deletesImageContent(void *browser) __asm__("FUN_08a0e034");
void enableImageDelete(void *browser) __asm__("FUN_08a0dfe4");
void disableImageDelete(void *browser) __asm__("FUN_08a0e00c");

void CHBEZWorkerThread::applySettings(const CBrowserWindowSettings &settings)
{
    CHBTrace trace(&tracePreferences);
    if ((!m_front && (hbAssertFailed(596, s_file), 1)) || (!m_observer && (hbAssertFailed(596, s_file), 1)))
        return;
    CPagePane *pane = (CPagePane *)m_front->pane(m_front->m_panel);
    void *browser = m_front->browser();
    BrowserPreferences preferences;
    BrowserWindowStyle style;
    readPreferences(m_front, &preferences, 0);
    readStyle(m_front, &style, 0);
    if (settings.m_hasWidth)
        trace.warning(s_noWidth);
    if (settings.m_hasHeight)
        trace.warning(s_noHeight);
    if (settings.m_hasFitIntoPane) {
        trace.warning(s_fitDeprecated);
        trace.warning(s_fitNoEffect, settings.m_fitIntoPane ? s_on : s_off);
    }
    if (settings.m_hasTableLayout) {
        trace.warning(s_tableDeprecated);
        int layout = 0;
        switch (settings.m_tableLayout) {
        case 0:
            trace.info(s_tableLayout, s_wrapAsIs);
            layout = 0;
            break;
        case 1:
            trace.info(s_tableLayout, s_justFit);
            layout = 1;
            break;
        case 2:
            trace.info(s_tableLayout, s_smartFit);
            layout = 2;
            break;
        default:
            trace.info(s_tableDefault);
            goto windowLayout;
        }
        m_front->setLayout(layout);
    }
windowLayout:
    if (settings.m_hasWindowLayout) {
        int layout = 0;
        switch (settings.m_windowLayout) {
        case 0:
            trace.info(s_windowLayout, s_wrapAsIs);
            layout = 0;
            break;
        case 1:
            trace.info(s_windowLayout, s_justFit);
            layout = 1;
            break;
        case 2:
            trace.info(s_windowLayout, s_smartFit);
            layout = 2;
            break;
        default:
            trace.info(s_windowDefault);
            goto wrapMode;
        }
        m_front->setLayout(layout);
    }
wrapMode:
    if (settings.m_hasWrapMode)
        trace.warning(s_noWrapMode);
    if (settings.m_hasMediaType) {
        int types;
        switch (settings.m_mediaType) {
        case 0:
            trace.info(s_mediaType, s_aural);
            types = 2;
            break;
        case 1:
            trace.info(s_mediaType, s_braille);
            types = 4;
            break;
        case 2:
            trace.info(s_mediaType, s_embossed);
            types = 8;
            break;
        case 3:
            trace.info(s_mediaType, s_handheld);
            types = 16;
            break;
        case 4:
            trace.info(s_mediaType, s_print);
            types = 32;
            break;
        case 5:
            trace.info(s_mediaType, s_projection);
            types = 64;
            break;
        case 6:
            trace.info(s_mediaType, s_screen);
            types = 128;
            break;
        case 7:
            trace.info(s_mediaType, s_tty);
            types = 256;
            break;
        case 8:
            trace.info(s_mediaType, s_tv);
            types = 512;
            break;
        default:
            trace.info(s_mediaType, s_defaultScreen);
            types = 128;
            break;
        }
        setMediaTypes(browser, pane, types);
        redrawPane(browser, pane, 1, 0);
    }
    if (settings.m_hasBackground) {
        int disabled = pane->m_disabledImages & 7;
        trace.info(s_background, settings.m_background ? s_on : s_off, disabled);
        if (settings.m_background)
            disabled &= ~2;
        else
            disabled |= 2;
        setDisabledImages(browser, pane, disabled);
        redrawPane(browser, pane, 1, 0);
    }
    if (settings.m_hasImageDelete) {
        trace.info(s_imageDelete, deletesImageContent(m_front->browser()) ? s_true : s_false,
                   settings.m_imageDelete ? s_true : s_false);
        if (settings.m_imageDelete)
            enableImageDelete(m_front->browser());
        else
            disableImageDelete(m_front->browser());
    }
    writePreferences(m_front, &preferences, &style);
    releasePreferences(m_front, &preferences);
    releaseStyle(m_front, &style);
}
