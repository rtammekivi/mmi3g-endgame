/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CSPHNavSisCtrl.h"

extern const CHBTraceInfo traceSisCtrl __asm__("d_09ce1384");
extern const char s_requestStatus[] __asm__("s_09574c2c");
extern const char s_valid[] __asm__("s_09574c4c");
extern const char s_invalid[] __asm__("s_09574c54");
extern const char s_value[] __asm__("s_09574c5c");
extern const char s_used[] __asm__("s_09574c70");
extern const char s_usedDelayed[] __asm__("s_09574ca0");
extern const char s_visible[] __asm__("s_09574cdc");
extern const char s_visibleDelayed[] __asm__("s_09574d10");
extern const char s_height[] __asm__("s_09574d4c");
extern const char s_heightDelayed[] __asm__("s_09574d78");

void CSPHNavSisCtrl::onTimer(CHBTimerEvent *event)
{
    if (*event->m_timer == m_timer) {
        int sent = 0;
        if (m_satellitesPending) {
            m_ctrl->updateGpsSatellites(m_visible, m_used);
            m_satellitesPending = 0;
            sent = 1;
        }
        if (m_56) {
            m_ctrl->updateGpsSatellites(m_visible, m_used);
            sent = 1;
            m_56 = 0;
        }
        if (m_heightPending) {
            m_ctrl->updateGpsHeight(m_height / 10);
            m_heightPending = 0;
            sent = 1;
        }
        if (sent)
            m_timer.start(8000, 1);
    }
}

void CSPHNavSisCtrl::requestStatus(CSisStatus *status)
{
    CHBTrace trace(&traceSisCtrl);
    if (trace.isEnabled(64))
        trace.debug(s_requestStatus);
    if (!status->hasError()) {
        int id = status->id();
        if (trace.isEnabled(64))
            trace.debug(s_value, id, status->isValid() ? s_valid : s_invalid);
        if (status->isValid()) {
            switch (id) {
            case 0x200bb: {
                if (trace.isEnabled(64))
                    trace.debug(s_used, status->byteValue());
                int previous = m_used;
                m_used = status->byteValue();
                m_ctrl->updateUsedSatellites(m_used, previous);
                if (m_timer.isRunning()) {
                    if (trace.isEnabled(64))
                        trace.debug(s_usedDelayed, status->byteValue());
                    m_satellitesPending = 1;
                    return;
                }
                m_ctrl->updateGpsSatellites(m_visible, m_used);
                break;
            }
            case 0x200bc:
                if (trace.isEnabled(64))
                    trace.debug(s_visible, status->byteValue());
                m_visible = status->byteValue();
                if (m_timer.isRunning()) {
                    if (trace.isEnabled(64))
                        trace.debug(s_visibleDelayed, status->byteValue());
                    m_satellitesPending = 1;
                    return;
                }
                m_ctrl->updateGpsSatellites(m_visible, m_used);
                break;
            case 0x200bf:
                if (trace.isEnabled(64))
                    trace.debug(s_height, status->intValue());
                m_height = status->intValue();
                if (m_timer.isRunning()) {
                    if (trace.isEnabled(64))
                        trace.debug(s_heightDelayed, status->intValue());
                    m_heightPending = 1;
                    return;
                }
                m_ctrl->updateGpsHeight(m_height / 10);
                break;
            }
            m_timer.start(8000, 1);
        }
    }
}
