/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListC1Ev=0x080642b0 _ZN15CSwdlStringListD1Ev=0x0804d4b0 */
#include "CHBTrace.h"
#include "CSWDLDevCtrlSelection.h"

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");
extern const char sReportReadingMetainfoError[] __asm__("s_095a6758");
extern const char sText0[] __asm__("s_095a5a54");

static inline bool isPhase(unsigned char phase, int wanted)
{
    if (phase == wanted)
        return true;
    return false;
}

void CSWDLDevCtrlSelection::onMetaInfo(int failed)
{
    CHBTrace trace(&tiSelection);
    trace.info(sReportReadingMetainfoError, failed, m_isNewDsi, m_744, m_retries, m_phase, m_624);
    if (!m_isNewDsi)
        return;
    if (m_744) {
        reportWrongMedium();
        m_744 = 0;
        return;
    }
    if (failed && m_retries <= 14 && m_phase > 1) {
        m_retries++;
        m_popupTimer.start(1000, 1);
    } else {
        m_retries = 0;
        if (m_624) {
            CSwdlStringList files;
            CHBString name;
            int count = 0;
            count = findMedium(name);
            if (isPhase(m_phase, 1))
                CSPHSwdlSelectionStub::reportMedium(count, name, files);
            else {
                showPopup(10, 0, sText0);
                char reserved[8];
            }
        } else {
            if (m_phase == 1)
                CSPHSwdlSelectionStub::responseStartDownload(2, sText0);
            else
                showPopup(10, 0, sText0);
        }
    }
}
