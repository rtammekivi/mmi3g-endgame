/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 printf=0x08048fc4 */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tiTrace __asm__("d_09cd8b20");
extern const char traceFormat[] __asm__("s_09487018");
extern const char unknownSetting[] __asm__("s_09487020");

extern "C" int printf(const char *format, ...);
void hbSyslog(int facility, int level, const char *text, ...) __asm__("FUN_08082e60");

enum ETraceOutput {
    TRACE_OUTPUT_CONSOLE,
    TRACE_OUTPUT_TRACE,
    TRACE_OUTPUT_SYSLOG
};

void CHBDmsTraceOutput::trace(const char *query)
{
    CHBTrace trace(&tiTrace);
    if (!query)
        return;
    if (m_setting == TRACE_OUTPUT_CONSOLE) {
        printf(traceFormat, m_name.c_str(), query);
    } else if (m_setting == TRACE_OUTPUT_TRACE) {
        trace.info(traceFormat, m_name.c_str(), query);
    } else if (m_setting == TRACE_OUTPUT_SYSLOG) {
        CHBString text;
        text.format(traceFormat, m_name.c_str(), query);
        hbSyslog(0, 5, text.c_str());
    } else {
        trace.error(unknownSetting);
    }
}
