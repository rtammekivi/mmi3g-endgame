/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094f0940");
extern const char s_netscape[] __asm__("s_094f1284");
extern const char s_mozilla[] __asm__("s_094f1290");
extern const char s_version[] __asm__("s_094f1298");
extern const char s_focusWidth[] __asm__("s_094f12ac");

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

void *createText(const char *text) __asm__("FUN_08b8f6ec");
void readPreferences(CBrowserFront *front, BrowserPreferences *preferences, int panel) __asm__("FUN_083ac1d4");
void readStyle(CBrowserFront *front, BrowserWindowStyle *style, int panel) __asm__("FUN_083ac204");
void writePreferences(CBrowserFront *front, BrowserPreferences *preferences, BrowserWindowStyle *style)
    __asm__("FUN_083ac234");
void releasePreferences(CBrowserFront *front, BrowserPreferences *preferences) __asm__("FUN_083ac1ec");
void releaseStyle(CBrowserFront *front, BrowserWindowStyle *style) __asm__("FUN_083ac21c");

void CHBEZWorkerThread::setDefaultPreferences()
{
    CHBTrace trace(&tracePreferences);
    if (!m_front) {
        hbAssertFailed(794, s_file);
        return;
    }
    BrowserPreferences preferences;
    BrowserWindowStyle style;
    clearMemory(&preferences, 0, sizeof(preferences));
    clearMemory(&style, 0, sizeof(style));
    readPreferences(m_front, &preferences, 0);
    int value = 0;
    readStyle(m_front, &style, 0);
    style.m_8 = value;
    style.m_20 = value;
    style.m_40 = value;
    style.m_44 = 3;
    style.m_184 = 1;
    style.m_148 = 1;
    style.m_160 = 1;
    style.m_180 = 1;
    style.m_68 = 1;
    style.m_208 = 1;
    preferences.m_applicationName = createText(s_netscape);
    preferences.m_hasApplicationName = 1;
    preferences.m_applicationCodeName = createText(s_mozilla);
    preferences.m_hasApplicationCodeName = 1;
    preferences.m_applicationVersion = createText(s_version);
    preferences.m_hasApplicationVersion = 1;
    value = 1;
    preferences.m_88 = value;
    preferences.m_788 = value;
    value = 0;
    trace.info(s_focusWidth);
    preferences.m_focusOutlineWidth = value;
    value = 1;
    preferences.m_912 = value;
    preferences.m_568 = 24;
    preferences.m_1268 = value;
    writePreferences(m_front, &preferences, &style);
    releasePreferences(m_front, &preferences);
    releaseStyle(m_front, &style);
}
