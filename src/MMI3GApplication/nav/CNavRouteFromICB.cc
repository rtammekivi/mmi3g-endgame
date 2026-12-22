/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CNavOrderTypeListC1Ei=0x080728b0 _ZN17CNavOrderTypeListD1Ev=0x080728e0 */
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceRequestGuidanceMode __asm__("d_09a767d0");
extern const CHBTraceInfo traceReadGuidanceMode __asm__("d_09a767b8");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a767c4");
extern const char textStoreError[] __asm__("s_09413818");
extern const char textStored[] __asm__("s_09413840");
extern const char textMuteOn[] __asm__("s_09413878");
extern const char textMuteOff[] __asm__("s_094138b8");
extern const char textFile[] __asm__("s_09413800");
extern const char textErrNr[] __asm__("s_094138f8");
extern const char textRingMuteOn[] __asm__("s_09413930");
extern const char textRingMuteOff[] __asm__("s_09413960");
extern const char textUnknown[] __asm__("s_09413994");

enum {
    ACR_NAV_NONE = 200,
    ACR_RG_GUIDANCEMODE_MUTE_ON = 3005,
    ACR_RG_GUIDANCEMODE_MUTE_OFF = 3006,
    ACR_RG_GUIDANCEMODE_MUTE_ON_RESULT = 3007,
    ACR_RG_GUIDANCEMODE_MUTE_OFF_RESULT = 3008
};

enum { GUIDANCE_AUDIBLE = 128 };

void CNavRouteFromICB::requestRG_GuidanceMode(const unsigned char &mode)
{
    CHBTrace trace(&traceRequestGuidanceMode);
    SRouteGuidanceRequest message;
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = ACR_NAV_NONE;
    if (mode & GUIDANCE_AUDIBLE)
        message.m_auftragstyp = ACR_RG_GUIDANCEMODE_MUTE_OFF;
    else
        message.m_auftragstyp = ACR_RG_GUIDANCEMODE_MUTE_ON;
    if (routeRingSpeicherICB.storeData(&message, 12))
        trace.info(textStoreError);
    else
        trace.info(textStored, 0);
}

void CNavRouteFromICB::readRG_GuidanceMode(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceReadGuidanceMode);
    unsigned char status = m_impl->routeStatus();
    switch (message->m_auftragstyp) {
    case ACR_RG_GUIDANCEMODE_MUTE_ON_RESULT:
        trace.info(textMuteOn);
        status &= ~GUIDANCE_AUDIBLE;
        break;
    case ACR_RG_GUIDANCEMODE_MUTE_OFF_RESULT:
        trace.info(textMuteOff);
        status |= GUIDANCE_AUDIBLE;
        break;
    }
    m_impl->setRouteStatus(status);
}

void CNavRouteFromICB::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = routeRingSpeicherICB.peekData(&size, 0);
    if (routeRingSpeicherICB.isReadOk() && message) {
        int auftragstyp = message->m_auftragstyp;
        int error = ((const SRouteResult *)message)->m_error;
        if (error) {
            trace.info(textErrNr, error);
        } else {
            switch (auftragstyp) {
            case ACR_RG_GUIDANCEMODE_MUTE_ON_RESULT:
                trace.info(textRingMuteOn);
                readRG_GuidanceMode(message);
                break;
            case ACR_RG_GUIDANCEMODE_MUTE_OFF_RESULT:
                trace.info(textRingMuteOff);
                readRG_GuidanceMode(message);
                break;
            default:
                if (auftragstyp)
                    hbAssertFailed(140, textFile);
                trace.info(textUnknown, auftragstyp);
                break;
            }
        }
    }
}

void CNavRouteFromICB::setNotification(int isStopped)
{
    CNavOrderTypeList orders(2);
    const int muteOn = ACR_RG_GUIDANCEMODE_MUTE_ON_RESULT;
    const int muteOff = ACR_RG_GUIDANCEMODE_MUTE_OFF_RESULT;
    orders.append(muteOn);
    orders.append(muteOff);
    if (!isStopped)
        routeRingSpeicherICB.setNotificationOn(orders, this);
    else
        routeRingSpeicherICB.setNotificationOff(orders, this);
}
