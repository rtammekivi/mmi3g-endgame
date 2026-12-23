/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZN16CGMapTrafficAreaC1Ev=0x08d65b54 _ZN16CGMapTrafficAreaD1Ev=0x0811175c _ZN16CGMapTrafficAreaC1Ei12CTmcPositioni=0x08d65bc8 _ZN12CTmcPositionC1ERKiS1_=0x080c0750 _ZN16CGMapTrafficAreaC1Ei12CTmcPositionS0_i=0x08d65c14 _ZN12CTmcPositionC1Ev=0x08340410 _ZN12CTmcPositionC1ERKS_=0x08340424 _ZN12CTmcPositionD1Ev=0x0834043a _ZN20CTmcMessageStateListC1ERKS_=0x0810d884 _ZN20CTmcMessageStateListC1Ev=0x080d5024 _ZN20CTmcMessageStateListD1Ev=0x080d509c _ZN11CTmcMessageC1Ev=0x080f6bd0 _ZN11CTmcMessageD1Ev=0x080d538c _ZN15CTmcMessageListC1Ev=0x080d5a44 _ZN15CTmcMessageListD1Ev=0x080d53f4 _ZN19CTmcCoordinatesListC1Ev=0x080d47d4 _ZN19CTmcCoordinatesListD1Ev=0x080d5254 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGTmcDCHelper.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f934");
extern const char messageFormat[] __asm__("s_0984d8e4");

void CGTmcDCHelper::selectMessage(const int &id)
{
    m_selectedArea = CGMapTrafficArea();
    for (unsigned short i = 0; i < m_areas.count(); i++) {
        if (id == m_areas[i].m_id) {
            m_selectedArea = m_areas[i];
            break;
        }
    }
    m_notifier.notify(0);
}

void CGTmcDCHelper::requestChangedMessages()
{
    CTmcMessageStateList states(m_devCtrl->m_states);
    CTmcMessageStateList changed;
    int i = m_areas.count();
    int j;
    while (i != 0) {
        i--;
        int id = m_areas[i].m_id;
        for (j = 0; j < states.count(); j++) {
            if (states[j].m_id == id)
                break;
        }
        if (j == states.count())
            m_areas.remove(i, i);
    }
    for (i = 0; i < states.count(); i++) {
        CTmcMessageState state = states[i];
        for (j = 0; j < m_areas.count(); j++) {
            if (m_areas[j].m_id == state.m_id) {
                if (m_areas[j].m_version != state.m_version) {
                    m_areas.remove(j, j);
                    changed.append(state);
                }
                break;
            }
        }
        if (j == m_areas.count())
            changed.append(state);
    }
    m_devCtrl->requestMessages(&m_responseListener, changed);
}

void CGTmcDCHelper::responseGetMessages()
{
    CHBTrace trace(&traceInfo);
    CTmcMessage message;
    CTmcMessageList messages;
    CGMapTrafficArea area;
    int status = m_devCtrl->m_responseStatus;
    messages = m_devCtrl->m_messages;
    if (status == 2) {
        CTmcPosition first;
        CTmcPosition second;
        CTmcCoordinatesList positions;
        for (int i = 0; i < messages.count(); i++) {
            message = messages[i];
            positions = message.positions();
            if (positions.count() > 0) {
                int minLongitude = positions[0].m_longitude;
                int maxLongitude = minLongitude;
                int minLatitude = positions[0].m_latitude;
                int maxLatitude = minLatitude;
                for (int j = 0; j < positions.count(); j++) {
                    if (maxLongitude < positions[j].m_longitude)
                        maxLongitude = positions[j].m_longitude;
                    if (minLongitude > positions[j].m_longitude)
                        minLongitude = positions[j].m_longitude;
                    if (maxLatitude < positions[j].m_latitude)
                        maxLatitude = positions[j].m_latitude;
                    if (minLatitude > positions[j].m_latitude)
                        minLatitude = positions[j].m_latitude;
                }
                first = CTmcPosition(minLongitude, minLatitude);
                second = CTmcPosition(maxLongitude, maxLatitude);
                if (trace.isEnabled(64)) {
                    int count = positions.count();
                    trace.debug(messageFormat, message.id(), count, minLongitude, minLatitude, maxLongitude, maxLatitude);
                }
                if (first == second)
                    area = CGMapTrafficArea(message.id(), first, message.version());
                else
                    area = CGMapTrafficArea(message.id(), first, second, message.version());
                m_areas.append(area);
            }
        }
    }
}
