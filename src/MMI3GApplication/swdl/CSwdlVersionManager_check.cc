/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo s_checkTrace __asm__("d_09ce5704");
extern const char s_backslash[] __asm__("d_095cc05c");
extern const char s_application[] __asm__("d_095cc060");
extern const char s_succeeded[] __asm__("s_095cc294");
extern const char s_textStart[] __asm__("d_095cc2c4");
extern const char s_textSeparator[] __asm__("d_095cc2c8");
extern const char s_app[] __asm__("s_095cc2cc");
extern const char s_differs[] __asm__("s_095cc2d4");
extern const char s_appFailed[] __asm__("s_095cc2dc");
extern const char s_number[] __asm__("s_095cc308");
extern const char s_bolo[] __asm__("s_095cc30c");
extern const char s_boloFailed[] __asm__("s_095cc314");
extern const char s_notInTable[] __asm__("s_095cc340");
extern const char s_textEnd[] __asm__("d_095cc36c");
extern const char s_notFound[] __asm__("s_095cc370");

int sscanf(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
void appendNumber(CASWDLString &text, unsigned number) __asm__("FUN_086e3a00");
int isEqual(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609cf4");
int findText(const CASWDLString &text, const CASWDLString &part, int from) __asm__("FUN_086e37c4");
int compare(const CASWDLString &text, const CASWDLString &pattern, int isExact) __asm__("FUN_086e36d8");
CASWDLString part(const CASWDLString &text, int from, int to) __asm__("FUN_08609bb0");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
CASWDLString &appendText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609df0");

struct CSwdlDeviceInfo {
    CASWDLString name() const __asm__("FUN_08609e88");
    int m_0[5];
    unsigned m_bolo;
    unsigned m_app;
    unsigned app() const { return m_app; }
    unsigned bolo() const { return m_bolo; }
};

struct CSwdlVersionReport {
    void add(const CASWDLString &device, const CASWDLString &name, int isApp, unsigned found, unsigned expected, int isRead,
        int isRetried, int isMissing) __asm__("FUN_086c7350");
};

struct CASWDLStringList {
    int count() __asm__("FUN_0860cfc8");
    CASWDLString &operator[](int index) __asm__("FUN_0860f880");
    int m_0[4];
};

struct CSwdlVersionManager {
    int check(const CASWDLString &device, const CASWDLString &module, const CSwdlDeviceInfo *part, CSwdlVersionReport &report,
        CASWDLString *text) __asm__("FUN_086d94e4");
    int isIgnored(const CASWDLString &device, const CASWDLString &name) __asm__("FUN_086d901c");
    CASWDLString m_name;
    int m_c[6];
    CASWDLStringList m_lines;
    int m_34[9];
    int m_isRead;
    int m_isOpened;
    int m_isRetried;
};

int CSwdlVersionManager::check(const CASWDLString &device, const CASWDLString &module, const CSwdlDeviceInfo *part,
    CSwdlVersionReport &report, CASWDLString *text)
{
    CHBTrace trace(&s_checkTrace);
    if (isIgnored(device, part->name()))
        return 1;
    int isAppKnown = 0;
    CASWDLString appVersion;
    int isBoloKnown = 0;
    CASWDLString boloVersion;
    CASWDLString key;
    appendText(appendText(appendText(key, module), CASWDLString(s_backslash)), part->name());
    for (short i = 0; i < m_lines.count(); i++) {
        const CASWDLString &line = m_lines[i];
        int first = findText(line, CASWDLString(s_backslash), 0);
        int second = findText(line, CASWDLString(s_backslash), first + 1);
        if (!compare(key, ::part(line, 0, second), 1)) {
            int third = findText(line, CASWDLString(s_backslash), second + 1);
            CASWDLString version = line.mid(third + 1);
            CASWDLString number;
            CASWDLString kind = ::part(line, second + 1, second + 2);
            if (!compare(kind, CASWDLString(s_application), 1)) {
                appendNumber(number, part->m_app);
                int isAppEqual = isEqual(number, version);
                if (isAppEqual) {
                    isAppKnown = 1;
                    assignText(appVersion, version);
                    if (isBoloKnown) {
                        trace.info(s_succeeded, device.c_str(), module.c_str(), part->name().c_str(), boloVersion.c_str(), appVersion.c_str());
                        return 1;
                    }
                } else {
                    if (text) {
                        assignText(*text, CASWDLString(s_textStart));
                        appendText(appendText(appendText(appendText(appendText(appendText(appendText(*text, device), CASWDLString(s_textSeparator)), part->name()), CASWDLString(s_app)), version), CASWDLString(s_differs)), number);
                    }
                    trace.error(s_appFailed, device.c_str(), module.c_str(), part->name().c_str(), version.c_str(), number.c_str());
                    unsigned expected = 0;
                    sscanf(version.c_str(), s_number, &expected);
                    report.add(device, part->name(), 1, part->app(), expected, m_isRead, m_isRetried, isAppEqual);
                    return 0;
                }
            } else {
                isBoloKnown = 1;
                appendNumber(number, part->m_bolo);
                int isBoloEqual = isEqual(number, version);
                if (isBoloEqual) {
                    assignText(boloVersion, version);
                    if (isAppKnown) {
                        trace.info(s_succeeded, device.c_str(), module.c_str(), part->name().c_str(), boloVersion.c_str(), appVersion.c_str());
                        return 1;
                    }
                } else {
                    if (text) {
                        assignText(*text, CASWDLString(s_textStart));
                        appendText(appendText(appendText(appendText(appendText(appendText(appendText(*text, device), CASWDLString(s_textSeparator)), part->name()), CASWDLString(s_bolo)), version), CASWDLString(s_differs)), number);
                    }
                    trace.error(s_boloFailed, device.c_str(), module.c_str(), part->name().c_str(), version.c_str(), number.c_str());
                    unsigned expected = 0;
                    sscanf(version.c_str(), s_number, &expected);
                    report.add(device, part->name(), 0, part->bolo(), expected, m_isRead, m_isRetried, isBoloEqual);
                    return 0;
                }
            }
        }
    }
    if (text) {
        assignText(*text, CASWDLString(s_textStart));
        appendText(appendText(appendText(*text, CASWDLString(s_notInTable)), key), CASWDLString(s_textEnd));
    }
    trace.error(s_notFound, device.c_str(), module.c_str(), part->name().c_str());
    report.add(device, part->name(), 1, 0, 0, m_isRead, m_isRetried, 1);
    return 0;
}
