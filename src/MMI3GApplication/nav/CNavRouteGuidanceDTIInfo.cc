/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN19CGuidanceRingReaderC2Ev=0x08e45ecc _ZN24CNavRouteGuidanceDTIInfoC1EP24CSNCNavRouteGuidanceImpl=0x081f0438 _ZTV24CNavRouteGuidanceDTIInfo=0x09414e10 _ZN13SDistanceTimeC1Ev=0x081cfc56 _ZN13SDistanceTimeD1Ev=0x081cfcac _ZN15SDistanceTimeExC1Ev=0x081cfcf4 */
#include "CSNCNavRouteGuidanceImpl.h"

extern const CHBTraceInfo traceBlinkCount __asm__("d_09a76900");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a7690c");
extern const char textBlinkCount[] __asm__("s_09414e44");
extern const char textNextEx[] __asm__("s_09414e80");
extern const char textNext[] __asm__("s_09414eb4");
extern const char textFinal[] __asm__("s_09414ee4");
extern const char textDestination[] __asm__("s_09414f18");
extern const char textVectorError[] __asm__("s_09414f44");
extern const char textUnknown[] __asm__("s_09414f74");

extern int blinkCount __asm__("d_09a32990");
extern int lastDistance __asm__("d_09a32994");
extern int isExtendedReceived __asm__("d_09a32998");

enum {
    ACR_DTI_DISTANCETIMETONEXTDESTINATIONRESULT = 222,
    ACR_DTI_DISTANCETIMETOFINALDESTINATIONRESULT = 223,
    ACR_DTI_DISTANCETIMETODESTINATIONRESULT = 225,
    ACR_DTI_DISTANCETIMETONEXTDESTINATIONEXRESULT = 268
};

enum {
    BLINK_PERIOD = 12,
    MAX_DISTANCE = 32767
};

CNavRouteGuidanceDTIInfo::CNavRouteGuidanceDTIInfo(CSNCNavRouteGuidanceImpl *impl)
    : m_impl(impl), m_channel(guidanceDTIRingSpeicher.openDistanceTimeChannel()), m_nextHandle(0), m_finalHandle(0), m_handle(0)
{
    setNotification(0);
}

void CNavRouteGuidanceDTIInfo::readDTI_DistanceTimeToNextDestinationEx(const SNavCoreMessage *message)
{
    const SDistanceTimeResult *result = (const SDistanceTimeResult *)message;
    unsigned short &handle = m_nextHandle;
    SDistanceTimeEx &time = m_nextEx;
    handle = result->m_handle;
    time.m_distance = result->m_distance;
    time.m_delay = result->m_delay;
    time.m_time = result->m_time;
    time.m_unit = result->m_unit;
    CHBMessageAddress client;
    if (lastDistance > 0 && m_nextEx.m_distance <= 0)
        ++blinkCount;
    if (blinkCount % BLINK_PERIOD == 0) {
        CHBTrace trace(&traceBlinkCount);
        trace.info(textBlinkCount, blinkCount);
    }
    lastDistance = time.m_distance;
    m_impl->distanceTimeToNextDestinationExResult(client, handle, time);
}

int CNavRouteGuidanceDTIInfo::encodeDistance(int value)
{
    int distance = value;
    if (value < -1) {
        distance = -1;
    } else if (value > MAX_DISTANCE) {
        distance = (value + 5) / 10;
        if (distance > MAX_DISTANCE)
            distance = MAX_DISTANCE;
        distance = -distance;
    }
    return distance;
}

void CNavRouteGuidanceDTIInfo::readDTI_DistanceTimeToDestination(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    const SDistanceTimeToDestinationResult *result = (const SDistanceTimeToDestinationResult *)message;
    const SDistanceTimeData &data = result->m_data;
    unsigned char kind = result->m_kind;
    unsigned short handle = result->m_handle;
    SDistanceTime time;
    time.m_distance = encodeDistance(data.m_distance);
    time.m_delay = encodeDistance(data.m_delay);
    time.m_time = data.m_time;
    time.m_unit = data.m_unit;
    m_impl->distanceTimeToDestinationResult(client, handle, kind, time);
}

void CNavRouteGuidanceDTIInfo::readDTI_DistanceTimeToFinalDestination(const SNavCoreMessage *message)
{
    const SDistanceTimeResult *result = (const SDistanceTimeResult *)message;
    m_finalHandle = result->m_handle;
    m_final.m_distance = encodeDistance(result->m_distance);
    m_final.m_delay = encodeDistance(result->m_delay);
    m_final.m_time = result->m_time;
    m_final.m_unit = result->m_unit;
    CHBMessageAddress client;
    m_impl->distanceTimeToFinalDestinationResult(client, m_finalHandle, m_final);
}

void CNavRouteGuidanceDTIInfo::readDTI_DistanceTimeToNextDestination(const SNavCoreMessage *message)
{
    const SDistanceTimeResult *result = (const SDistanceTimeResult *)message;
    m_nextHandle = result->m_handle;
    m_next.m_distance = encodeDistance(result->m_distance);
    m_next.m_delay = encodeDistance(result->m_delay);
    m_next.m_time = result->m_time;
    m_next.m_unit = result->m_unit;
    CHBMessageAddress client;
    m_impl->distanceTimeToNextDestinationResult(client, m_nextHandle, m_next);
}

void CNavRouteGuidanceDTIInfo::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = guidanceDTIRingSpeicher.peekData(&size, 0);
    if (guidanceDTIRingSpeicher.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        switch (message->m_auftragstyp) {
        case ACR_DTI_DISTANCETIMETONEXTDESTINATIONEXRESULT:
            trace.info(textNextEx);
            isExtendedReceived = 1;
            readDTI_DistanceTimeToNextDestinationEx(message);
            break;
        case ACR_DTI_DISTANCETIMETONEXTDESTINATIONRESULT:
            trace.info(textNext);
            if (!isExtendedReceived)
                readDTI_DistanceTimeToNextDestination(message);
            break;
        case ACR_DTI_DISTANCETIMETOFINALDESTINATIONRESULT:
            trace.info(textFinal);
            readDTI_DistanceTimeToFinalDestination(message);
            break;
        case ACR_DTI_DISTANCETIMETODESTINATIONRESULT: {
            trace.info(textDestination);
            CHBMessageAddress client;
            if (auftragsnummer) {
                if (!m_impl->takeOrder(client, auftragsnummer))
                    trace.info(textVectorError, auftragsnummer);
            }
            readDTI_DistanceTimeToDestination(message, client);
            break;
        }
        default:
            trace.info(textUnknown, message->m_auftragstyp);
            break;
        }
    }
}
