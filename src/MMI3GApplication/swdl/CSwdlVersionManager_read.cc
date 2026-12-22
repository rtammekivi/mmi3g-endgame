/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZN15CSwdlFileOutZipD1Ev=0x086e6554 _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c */
#define CASWDLSTRING_FROM_TEXT
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_readTrace __asm__("d_09ce5704");
extern const char s_openFailed[] __asm__("s_095cc3cc");
extern const char s_afterRetry[] __asm__("s_095cc3e8");
extern const char s_openFailedTwice[] __asm__("s_095cc3f8");
extern const char s_longRetry[] __asm__("s_095cc418");
extern const char s_reading[] __asm__("s_095cc42c");
extern const char s_ignored[] __asm__("s_095cc448");
extern const char s_infoFailed[] __asm__("s_095cc464");
extern const char s_deviceInfoFile[] __asm__("s_095cc090");

void sleepMilliseconds(int time) __asm__("FUN_08080784");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
CASWDLString &appendText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609df0");
CHBString ignoredModulesFile() __asm__("FUN_086d27a4");

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
    ~CSwdlFileOutZip();
    int open(const CASWDLString &name, int mode, int isBinary) __asm__("FUN_086e6970");
    int exists(const CASWDLString &name, int mode) __asm__("FUN_086e732c");
    int isComplete() __asm__("FUN_086e6e38");
    int readText(CASWDLString &text) __asm__("FUN_086e79b0");
    int close() __asm__("FUN_086e63c4");
    int m_0[50];
};

struct CASWDLStringList {
    void clear() __asm__("FUN_08622adc");
    void add(const CASWDLString &text) __asm__("FUN_08616010");
    int m_0[4];
};

struct CStringList {
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    int count() const { return m_count; }
    int m_count;
    int m_4[3];
};

struct CSwdlVersionManager {
    void read(CASWDLStringList &messages) __asm__("FUN_086da630");
    int checkAccessVersionFile() __asm__("FUN_086d906c");
    int readLines(const CASWDLString &name, CStringList &lines) __asm__("FUN_086d9fb8");
    CASWDLString m_name;
    int m_c[6];
    CASWDLStringList m_lines;
    int m_34[3];
    CStringList m_ignored;
    int m_50;
    int m_isLongRetryNeeded;
    int m_isRead;
    int m_isOpened;
    int m_isRetried;
};

void CSwdlVersionManager::read(CASWDLStringList &messages)
{
    CHBTrace trace(&s_readTrace);
    m_lines.clear();
    CSwdlFileOutZip file;
    int isOpen = 0;
    if (file.open(m_name, 0, 1)) {
        isOpen = 1;
    } else {
        CASWDLString text;
        sleepMilliseconds(1500);
        if (checkAccessVersionFile()) {
            if (file.open(m_name, 0, 1)) {
                isOpen = 1;
            } else if (checkAccessVersionFile()) {
                m_isRetried = 1;
                assignText(text, CASWDLString(s_openFailed));
                appendText(appendText(text, m_name), CASWDLString(s_afterRetry));
                messages.add(text);
                trace.error(text.c_str());
            } else {
                assignText(text, CASWDLString(s_openFailedTwice));
                appendText(appendText(text, m_name), CASWDLString(s_longRetry));
                messages.add(text);
                trace.error(text.c_str());
                m_isLongRetryNeeded = 1;
            }
        } else {
            assignText(text, CASWDLString(s_openFailed));
            appendText(appendText(text, m_name), CASWDLString(s_longRetry));
            messages.add(text);
            trace.error(text.c_str());
            m_isLongRetryNeeded = 1;
        }
    }
    m_isOpened = 1;
    if (isOpen) {
        trace.info(s_reading, m_name.c_str());
        CASWDLString line;
        while (!file.isComplete()) {
            if (!file.readText(line)) {
                hbAssertFailed(131, s_deviceInfoFile);
                break;
            }
            m_lines.add(line);
        }
        file.close();
        m_isRead = 1;
        if (file.exists(CASWDLString(ignoredModulesFile()), 0)) {
            readLines(CASWDLString(ignoredModulesFile()), m_ignored);
            for (int i = 0; i < m_ignored.count(); i++)
                trace.info(s_ignored, m_ignored[i].c_str());
        }
    } else {
        trace.error(s_infoFailed, m_name.c_str());
    }
}
