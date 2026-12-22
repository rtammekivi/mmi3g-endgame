/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 atexit=0x0804bfac __tcf_0=0x08323f44 _ZGVZN13CHBSqlProfile7profileEPKcyE6format=0x09cd8c10 _ZZN13CHBSqlProfile7profileEPKcyE6format=0x09cd8c18 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo __asm__("d_09cd8c04");
extern const char durationFormat[] __asm__("s_09488bb4");
extern const char unknownSetting[] __asm__("s_09488bd0");

int hbPrintf(const char *format, ...) __asm__("FUN_08048fc4");
void hbSyslog(int facility, int level, const char *text, ...) __asm__("FUN_08082e60");

enum EProfileOutput {
    PROFILE_OUTPUT_CONSOLE,
    PROFILE_OUTPUT_TRACE,
    PROFILE_OUTPUT_SYSLOG
};

class CHBSqlProfile {
public:
    void profile(const char *query, unsigned long long nanoseconds) __asm__("FUN_08323f60");

private:
    int m_0;
    int m_outputSetting;
    CHBString m_name;
    unsigned m_threshold;
};

void CHBSqlProfile::profile(const char *query, unsigned long long nanoseconds)
{
    CHBTrace trace(&traceInfo);
    static CHBString format(durationFormat);
    if (!query)
        return;
    unsigned duration = nanoseconds / 1000000;
    if (m_threshold <= duration) {
        switch (m_outputSetting) {
        case PROFILE_OUTPUT_CONSOLE:
            hbPrintf(format.c_str(), m_name.c_str(), query, duration);
            break;
        case PROFILE_OUTPUT_TRACE:
            trace.info(format.c_str(), m_name.c_str(), query, duration);
            break;
        case PROFILE_OUTPUT_SYSLOG: {
            CHBString text;
            text.format(format.c_str(), m_name.c_str(), query, duration);
            hbSyslog(0, 5, text.c_str());
            break;
        }
        default:
            trace.error(unknownSetting);
            break;
        }
    }
}
