/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiSerialProcessEvent __asm__("d_09d04300");
extern const char sGotStatistics[] __asm__("s_096d0694");
extern const char sFromEtc[] __asm__("s_096d06f8");
extern const char sStatisticsRead[] __asm__("s_096d0758");
extern const char sStatisticsFailed[] __asm__("s_096d07b4");
extern const char sFromVics[] __asm__("s_096d0818");
extern const char sFromIpod[] __asm__("s_096d0878");
extern const char sFromUnknown[] __asm__("s_096d08d8");
extern const char sUnexpectedEvent[] __asm__("s_096d0930");

void CEngineeringAccessSerialIfTest::processStatistics(const SEngineeringEvent &event)
{
    CHBTrace trace(&tiSerialProcessEvent);
    CPersistenceData data;
    switch (event.m_code) {
    case 0x80000000:
        trace.info(sGotStatistics);
        if (event.m_proxy == (int)m_etc) {
            trace.info(sFromEtc);
            CSerialTest *test = m_etc;
            m_value = test->m_sentStatus;
            int sent = test->sent();
            if (m_value == 2) {
                data.appendInteger(sent);
                CSerialTest *receiver = m_etc;
                m_value = receiver->m_receivedStatus;
                data.appendInteger(receiver->received());
            }
            if (m_value == 2) {
                trace.info(sStatisticsRead);
                m_stub->responseReadBuffer(1, 0x1a0002, data, 0);
            } else {
                trace.info(sStatisticsFailed);
                data.resize(0, 0);
                m_stub->responseReadBuffer(1, 0x1a0002, data, 4);
            }
        } else if (event.m_proxy == (int)m_vics) {
            trace.info(sFromVics);
            CSerialTest *test = m_vics;
            m_value = test->m_sentStatus;
            int sent = test->sent();
            if (m_value == 2) {
                data.appendInteger(sent);
                CSerialTest *receiver = m_vics;
                m_value = receiver->m_receivedStatus;
                data.appendInteger(receiver->received());
            }
            if (m_value == 2) {
                trace.info(sStatisticsRead);
                m_stub->responseReadBuffer(1, 0x1a0007, data, 0);
            } else {
                trace.info(sStatisticsFailed);
                data.resize(0, 0);
                m_stub->responseReadBuffer(1, 0x1a0007, data, 4);
            }
        } else if (event.m_proxy == (int)m_ipod) {
            trace.info(sFromIpod);
            CSerialTest *test = m_ipod;
            m_value = test->m_sentStatus;
            int sent = test->sent();
            if (m_value == 2) {
                data.appendInteger(sent);
                CSerialTest *receiver = m_ipod;
                m_value = receiver->m_receivedStatus;
                data.appendInteger(receiver->received());
            }
            if (m_value == 2) {
                trace.info(sStatisticsRead);
                m_stub->responseReadBuffer(1, 0x1a000b, data, 0);
            } else {
                trace.info(sStatisticsFailed);
                data.resize(0, 0);
                m_stub->responseReadBuffer(1, 0x1a000b, data, 4);
            }
        } else {
            trace.info(sFromUnknown);
        }
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sUnexpectedEvent, event.m_code);
        break;
    }
}
