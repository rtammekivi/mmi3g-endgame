/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CSwdlFileOutC1Ev=0x086e4808 _ZN12CSwdlFileOutD1Ev=0x086e5bfc */
#include "CASWDLString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_writeTrace __asm__("d_09ce5704");
extern const char s_writeStart[] __asm__("s_095cc214");
extern const char s_writeLine[] __asm__("s_095cc230");
extern const char s_writeEnd[] __asm__("s_095cc240");
extern const char s_closeFailed[] __asm__("s_095cc254");
extern const char s_openFailed[] __asm__("s_095cc274");
extern const char s_wildcard[] __asm__("d_095cc05c");
extern const char s_noText[] __asm__("d_095cc2c4");

class CSwdlFileOut {
public:
    CSwdlFileOut();
    ~CSwdlFileOut();
    int open(const CASWDLString &name, int isNew) __asm__("FUN_086e5588");
    int writeText(const CASWDLString &text) __asm__("FUN_086e53a4");
    int close() __asm__("FUN_086e5ac0");
    int m_0[40];
};

struct CASWDLStringList {
    CASWDLString &operator[](int index) __asm__("FUN_0860f880");
    int count() __asm__("FUN_0860cfc8");
    int m_0[4];
};

struct CSwdlDirectory {
    void create() __asm__("FUN_08687b50");
};

struct CSwdlDevice {
    CASWDLString name() const __asm__("FUN_08609eac");
};

struct CSwdlHistory {
    void add(const CASWDLString &name, const CASWDLString &text, int, int, int, int start, int end, int isDone)
        __asm__("FUN_086c7350");
};

int findText(const CASWDLString &text, const CASWDLString &part, int from) __asm__("FUN_086e37c4");
CASWDLString part(const CASWDLString &text, int from, int size) __asm__("FUN_08609bb0");
CASWDLString deviceName(const CSwdlDevice *device) __asm__("FUN_08659c30");
int compare(const CASWDLString &text, const CASWDLString &pattern, int isExact) __asm__("FUN_086e36d8");

struct CSwdlVersionManager {
    void write() __asm__("FUN_086d93ac");
    int isListed(const CSwdlDevice *device, CSwdlHistory *history) __asm__("FUN_086d9da0");
    CASWDLString m_name;
    int m_c[6];
    CASWDLStringList m_lines;
    int m_34[7];
    CSwdlDirectory *m_directory;
    int m_54;
    int m_start;
    int m_5c;
    int m_end;
};

void CSwdlVersionManager::write()
{
    CHBTrace trace(&s_writeTrace);
    m_directory->create();
    CSwdlFileOut file;
    if (file.open(m_name, 0)) {
        trace.info(s_writeStart, m_name.c_str());
        for (short i = 0; i < m_lines.count(); i++) {
            trace.info(s_writeLine, m_lines[i].c_str());
            file.writeText(m_lines[i]);
        }
        trace.info(s_writeEnd);
        if (!file.close())
            trace.error(s_closeFailed, m_name.c_str());
    } else {
        trace.error(s_openFailed, m_name.c_str());
    }
}

int CSwdlVersionManager::isListed(const CSwdlDevice *device, CSwdlHistory *history)
{
    CASWDLString name = deviceName(device);
    for (short i = 0; i < m_lines.count(); i++) {
        CASWDLString &line = m_lines[i];
        int size = findText(line, CASWDLString(s_wildcard), 0);
        if (!compare(name, part(line, 0, size), 1))
            return 1;
    }
    if (history) {
        do {
            history->add(device->name(), CASWDLString(s_noText), 0, 0, 0, m_start, m_end, 1);
        } while (0);
    }
    return 0;
}
