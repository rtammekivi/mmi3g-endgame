/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CNavOrderTypeListC1Ei=0x080728b0 _ZN17CNavOrderTypeListD1Ev=0x080728e0 */
#include "CSNCNavStatusControlImpl.h"

extern const CHBTraceInfo traceDateTime __asm__("d_09a76a60");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76a54");
extern const char textDateTimeError[] __asm__("s_09416370");
extern const char textDateTimeStored[] __asm__("s_09416394");
extern const char textNotInit[] __asm__("s_094163c4");
extern const char textResultError[] __asm__("s_094163f8");
extern const char textDateTimeResult[] __asm__("s_09416438");
extern const char textUnknown[] __asm__("s_0941645c");

enum {
    ACR_NAV_DATETIME = 3033,
    ACR_NAV_DATETIME_RESULT = 3034
};

enum { FIRST_YEAR = 1980 };

void CNavStatusControlFromICB::requestDateTime(const CNavDateTime &dateTime)
{
    CHBTrace trace(&traceDateTime);
    SDateTimeRequest message;
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = ACR_NAV_DATETIME;
    message.m_dateTime.m_validParam = dateTime.m_validParam;
    message.m_dateTime.m_year = dateTime.m_year - FIRST_YEAR;
    message.m_dateTime.m_8 = dateTime.m_8;
    message.m_dateTime.m_9 = dateTime.m_9;
    message.m_dateTime.m_10 = dateTime.m_10;
    message.m_dateTime.m_11 = dateTime.m_11;
    message.m_dateTime.m_12 = dateTime.m_12;
    message.m_dateTime.m_13 = dateTime.m_13;
    message.m_dateTime.m_14 = dateTime.m_14;
    message.m_dateTime.m_15 = dateTime.m_15;
    message.m_dateTime.m_16 = dateTime.m_16;
    message.m_dateTime.m_17 = dateTime.m_17;
    message.m_dateTime.m_18 = dateTime.m_18;
    message.m_dateTime.m_19 = dateTime.m_19;
    unsigned size = messageSize(&message, message.m_dateTime);
    if (statusRingSpeicherICB.isInitAndStoreIsOk(0)) {
        if (statusRingSpeicherICB.storeData(&message, size))
            trace.info(textDateTimeError);
        else
            trace.info(textDateTimeStored, message.m_dateTime.m_validParam);
    } else {
        int isInit;
        if (statusRingSpeicherICB.isInit())
            isInit = 1;
        else
            isInit = 0;
        trace.info(textNotInit, isInit);
    }
}

void CNavStatusControlFromICB::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SDateTimeResult *message = (const SDateTimeResult *)statusRingSpeicherICB.peekData(&size, 0);
    if (statusRingSpeicherICB.isReadOk() && message) {
        int auftragstyp = message->m_auftragstyp;
        int error = message->m_error;
        if (error) {
            trace.info(textResultError, error);
        } else {
            switch (auftragstyp) {
            case ACR_NAV_DATETIME_RESULT:
                trace.info(textDateTimeResult);
                readDateTime(message);
                break;
            default:
                trace.info(textUnknown, auftragstyp);
                break;
            }
        }
    }
}

void CNavStatusControlFromICB::setNotification(int isStopped)
{
    CNavOrderTypeList orders(1);
    orders.append(ACR_NAV_DATETIME_RESULT);
    if (!isStopped)
        statusRingSpeicherICB.setNotificationOn(orders, this);
    else
        statusRingSpeicherICB.setNotificationOff(orders, this);
}
