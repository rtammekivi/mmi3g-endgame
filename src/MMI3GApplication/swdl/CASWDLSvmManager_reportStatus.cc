/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CHBErrorDataC1Ei=0x08c7aa24 _ZN12CHBErrorDataC1Ev=0x08c7aa10 _ZN12CHBErrorDataD1Ev=0x08c7aa60 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 memcpy=0x08049910 */
#include "CASWDLSvmManager.h"
#include "CHBTrace.h"

class CHBErrorData {
public:
    CHBErrorData();
    CHBErrorData(int size);
    ~CHBErrorData();
    int write(const char *data, int size, int offset) __asm__("FUN_08c7ab14");

private:
    int m_0;
};

struct CSvmHeader {
    char m_code[2];
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo s_trace __asm__("d_09ce5228");
extern const CSvmHeader s_header __asm__("s_095c72fe");
extern const char s_blank[] __asm__("s_095c72fc");
extern const char s_file[] __asm__("s_095c72a8");
extern const char s_statusOk[] __asm__("s_095c7274");
extern const char s_statusNotOk[] __asm__("s_095c72c0");

void CASWDLSvmManager::reportStatus()
{
    CHBTrace trace(&s_trace);
    if (m_isOk == 1) {
        trace.info(s_statusOk);
        m_errorMemory->report(4, 0, CHBErrorData());
    } else {
        if (!m_dtcInfo->isValid())
            hbAssertFailed(486, s_file);
        CSWString text = m_dtcInfo->text();
        trace.info(s_statusNotOk, text.c_str());
        for (int i = text.length(); i < 40; ++i)
            text.append(CSWString(s_blank));
        if (text.length() != 40)
            hbAssertFailed(496, s_file);
        CHBErrorData data(42);
        CSvmHeader header = s_header;
        data.write(header.m_code, 2, 0);
        data.write(text.c_str(), text.length(), 2);
        m_errorMemory->report(4, 1, data);
    }
}
