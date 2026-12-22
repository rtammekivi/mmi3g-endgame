/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/lmgr */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringaSERKS_=0x080641d0 _ZN10CTVEpgListC1Ev=0x089b3e0c _ZN10CTVEpgListD1Ev=0x089b4368 _ZN11CTVEpgEntryC1Ev=0x0907cfc0 _ZN11CTVEpgEntryD1Ev=0x0907d050 _ZN10CTVProgramC1Ev=0x0907ce6c _ZN10CTVProgramD1Ev=0x0907cee8 _ZN14CTVServiceListC1Ev=0x089af1fc _ZN14CTVServiceListD1Ev=0x089afcd8 */
#include "CTVTunerPresCtrl.h"

extern const CHBTraceInfo traceSendEpgData __asm__("d_09d08610");
extern const char s_validData[] __asm__("s_09716c4c");
extern const char s_servicePid[] __asm__("s_09716c74");
extern const char s_listData[] __asm__("s_09716c88");
extern const char s_now[] __asm__("s_09716cbc");
extern const char s_next[] __asm__("s_09716ce8");
extern const char s_discard[] __asm__("s_09716d18");

void CTVTunerPresCtrl::sendEpgData()
{
    CHBTrace trace(&traceSendEpgData);
    if (m_epgState == 2) {
        trace.info(s_validData);
        CTVEpgList list;
        CTVEpgEntry entry;
        CTVProgram now;
        CTVProgram next;
        int count = m_epgData.count();
        CTVServiceList services;
        services = m_services;
        for (int i = 0; i < count; i++) {
            if (trace.isEnabled(64))
                trace.debug(s_servicePid, m_epgData.at(i).m_pid);
            int type = convertType(m_epgData.at(i).m_type);
            now.setInfo(m_epgData.at(i).m_nowInfo);
            now.setStart(convertTime(m_epgData.at(i).m_nowStart));
            now.setStop(convertTime(m_epgData.at(i).m_nowStop));
            next.setInfo(m_epgData.at(i).m_nextInfo);
            next.setStart(convertTime(m_epgData.at(i).m_nextStart));
            next.setStop(convertTime(m_epgData.at(i).m_nextStop));
            entry.set(m_epgData.at(i).m_pid, type, m_epgData.at(i).m_station, now, next);
            if (trace.isEnabled(64))
                trace.debug(s_listData, i, m_epgData.at(i).m_pid, type, m_epgData.at(i).m_station.c_str());
            if (trace.isEnabled(64))
                trace.debug(s_now, now.m_info.c_str(), now.m_start.hour(), now.m_start.minute(), now.m_stop.hour(), now.m_stop.minute());
            if (trace.isEnabled(64))
                trace.debug(s_next, next.m_info.c_str(), next.m_start.hour(), next.m_start.minute(), next.m_stop.hour(), next.m_stop.minute());
            if (findService(entry, services))
                list.add(entry);
            else
                trace.info(s_discard);
        }
        sendEpgList(list);
    }
}
