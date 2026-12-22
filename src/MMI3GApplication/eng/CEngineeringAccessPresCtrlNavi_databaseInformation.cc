/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 __movstrSI12_i4=0x0804d180 _ZN7CHBListIaEC1ERKS0_=0x08085a24 _ZN7CHBListIaED1Ev=0x0808588c */
#include "CEngineeringAccessPresCtrlNavi.h"

extern const CHBTraceInfo traceProcessResponse __asm__("d_09d04b94");
extern const char sTheDbInfoSize[] __asm__("s_096e1e80");
extern const char sN[] __asm__("s_096e1e98");
extern const char sI[] __asm__("s_096e1ea4");
extern const char sUpdIdResponseDatabaseInformationI[] __asm__("s_096e1eb0");
extern const char sUpdIdResponseDatabaseInformation[] __asm__("s_096e1ee0");
extern const char sProcessResponseToCSPHNavDiagInfoShouldNotHappenMediaSlotKey[] __asm__("s_096e1f10");
extern const char sNotAvailable[] __asm__("s_096e1f88");
extern const char sProcessResponseToCSPHNavDiagInfo0xEventIsNotAllowed[] __asm__("s_096e1f98");

class CSPHNavDiagInfoNotificationEvent : public CEngineeringNotificationEvent {
};

extern const char noInformation[] __asm__("d_096e1f0c");

static inline int isAvailabilityKey(const EngKey &key)
{
    return key == 0x3004b || key == 0x3004d || key == 0x3004f || key == 0x3006b;
}

static inline int isVersionKey(const EngKey &key)
{
    return key == 0x3004c || key == 0x3004e || key == 0x30050 || key == 0x3006c;
}

void CEngineeringAccessPresCtrlNavi::processResponseToCSPHNavDiagInfo(const CSPHNavDiagInfoNotificationEvent &event)
{
    CHBTrace trace(&traceProcessResponse);
    signed char index;
    const EngKey eventKey = ((EngKey)event.m_proxy << 32) + event.m_id;
    switch (event.m_id) {
    case 0x80000001:
        for (;;) {
            index = m_pending.find(eventKey);
            if (index == -1)
                break;
            m_request = m_pending.at(index);
            m_pending.remove(index);
            m_int = mSPHNavDiagInfoProxyPtr->getResult();
            m_status = ENG_OK;
            sendInt(m_request.key);
        }
        break;
    case 0x80000000: {
        const CDatabaseInfo &database = mSPHNavDiagInfoProxyPtr->getDatabaseInfo();
        int mediaSlot = database.m_mediaSlot;
        CHBList<signed char> information = database.m_information;
        for (;;) {
            index = m_pending.find(eventKey);
            if (index == -1)
                break;
            m_request = m_pending.at(index);
            if ((mediaSlot == 2 && m_request.key == 0x3004b) || (mediaSlot == 1 && m_request.key == 0x3004d) || (mediaSlot == 3 && m_request.key == 0x3004f) || (mediaSlot == 4 && m_request.key == 0x3006b)) {
                if (information.count() == 30)
                    m_int = 1;
                else
                    m_int = 0;
                sendInt(m_request.key);
            } else if ((mediaSlot == 2 && m_request.key == 0x3004c) || (mediaSlot == 1 && m_request.key == 0x3004e) || (mediaSlot == 3 && m_request.key == 0x30050) || (mediaSlot == 4 && m_request.key == 0x3006c)) {
                trace.info(sTheDbInfoSize, information.count() > 0);
                if (information.count() > 0) {
                    unsigned char count = information.count();
                    trace.info(sN, count);
                    char text[41];
                    unsigned char i;
                    for (i = 0; (i < count) & (i <= 38); ++i) {
                        text[i] = information[i];
                        trace.info(sI, i);
                    }
                    trace.info(sUpdIdResponseDatabaseInformationI, i);
                    text[i] = 0;
                    trace.info(sUpdIdResponseDatabaseInformation, text);
                    m_string = text;
                    trace.info(sUpdIdResponseDatabaseInformation, m_string.c_str());
                } else {
                    m_string = noInformation;
                }
                sendString(m_request.key);
            } else {
                trace.warning(sProcessResponseToCSPHNavDiagInfoShouldNotHappenMediaSlotKey, mediaSlot, m_request.key);
                if (isAvailabilityKey(m_request.key)) {
                    int value = 0;
                    sendInt(m_request.key, value, 0);
                } else if (isVersionKey(m_request.key)) {
                    CHBString text(sNotAvailable);
                    sendString(m_request.key, text, 0);
                }
            }
            m_pending.remove(index);
        }
        break;
    }
    default:
        trace.error(sProcessResponseToCSPHNavDiagInfo0xEventIsNotAllowed, event.m_id);
        break;
    }
}
