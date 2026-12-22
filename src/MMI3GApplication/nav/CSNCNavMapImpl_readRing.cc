/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 */
#include "CSNCNavMapImpl.h"

extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a764e8");
extern const CHBTraceInfo traceIntersectionZoom __asm__("d_09a764dc");
extern const char textFile[] __asm__("s_09410fac");
extern const char textVectorError[] __asm__("s_09410fc0");
extern const char textDistance[] __asm__("s_09410fe0");
extern const char textAnnouncements[] __asm__("s_09411010");
extern const char textPosition[] __asm__("s_09411044");
extern const char textUnknown[] __asm__("s_09411074");
extern const char textUnhandled[] __asm__("s_094110c0");
extern const char textOverflow[] __asm__("s_094110f4");

enum {
    ACR_IZ_DISTANCETOMANEUVERIDRESULT = 3607,
    ACR_ISIZ_MANEUVERANNOUNCEMENTSRESULT = 3700,
    ACR_ISIZ_POSITIONTOMANEUVERRESULT = 3701
};

enum {
    FUNC_INTERSECTION_ZOOM = 3620,
    FUNC_INTERSECTION_MAP = 3621
};

enum { MAX_MANEUVERS = 8 };

void CSNCNavMapImpl::readManeuverAnnouncements(const SNavCoreMessage *message)
{
    const SMapManeuverResult *result = (const SMapManeuverResult *)message;
    m_maneuverData.reset(0);
    int count = result->m_count;
    if ((unsigned)count > MAX_MANEUVERS)
        count = 0;
    m_maneuverData.writeCount(count);
    const SMapManeuver *maneuver = result->m_maneuvers;
    for (int i = 0; i < count; ++i, ++maneuver) {
        m_maneuverData.writeShort(maneuver->m_id);
        m_maneuverData.writeCount(maneuver->m_values[0]);
        m_maneuverData.writeCount(maneuver->m_values[1]);
        m_maneuverData.writeCount(maneuver->m_values[2]);
        m_maneuverData.writeCount(maneuver->m_values[3]);
        m_maneuverData.writeCount(maneuver->m_values[4]);
        m_maneuverData.writeCount(maneuver->m_values[5]);
        m_maneuverData.writeCount(maneuver->m_values[6]);
        m_maneuverData.writeCount(maneuver->m_values[7]);
        m_maneuverData.writeCount(maneuver->m_values[8]);
        m_maneuverData.writeCount(maneuver->m_values[9]);
        m_maneuverData.writeShort(maneuver->m_first);
        m_maneuverData.writeShort(maneuver->m_second);
        m_maneuverData.writeInt(maneuver->m_distance);
        m_maneuverData.writeInt(maneuver->m_time);
    }
    setManeuverAnnouncements(m_maneuverData);
}

void CSNCNavMapImpl::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = mapRingSpeicher.peekData(&size, 0);
    if (mapRingSpeicher.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer)) {
            trace.info(textVectorError, auftragsnummer);
            return;
        }
        switch (auftragstyp) {
        case ACR_IZ_DISTANCETOMANEUVERIDRESULT:
            trace.info(textDistance);
            readDistanceToManeuver(message, client);
            break;
        case ACR_ISIZ_MANEUVERANNOUNCEMENTSRESULT:
            trace.info(textAnnouncements);
            readManeuverAnnouncements(message);
            break;
        case ACR_ISIZ_POSITIONTOMANEUVERRESULT:
            trace.info(textPosition);
            readPositionToManeuver(message);
            break;
        default:
            trace.info(textUnknown, auftragstyp, message->m_auftragsnummer);
            break;
        }
        mapRingSpeicher.readDone();
    }
}

void CSNCNavMapImpl::readIntersectionZoomDescription(const CHBMessageAddress &client, const SMapIntersectionMessage &message)
{
    CHBTrace trace(&traceIntersectionZoom);
    unsigned short funcId = message.m_funcId;
    const unsigned short id = message.m_id;
    const CNavPayload &data = message.m_data;
    int size = data.size();
    if (size >= 0) {
        if (funcId == FUNC_INTERSECTION_ZOOM)
            intersectionZoomResult(client, id, data);
        else if (funcId == FUNC_INTERSECTION_MAP)
            intersectionResult(client, id, data);
        else
            trace.info(textUnhandled, funcId);
    } else {
        hbAssertFailed(449, textFile);
        trace.info(textOverflow, size);
    }
}

void CSNCNavMapImpl::processEvent(const CNavMapEvent &event)
{
    const SMapIntersectionMessage &message = event.m_message;
    CHBMessageAddress client;
    int auftragsnummer = message.m_auftragsnummer;
    if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer))
        return;
    switch (message.m_funcId) {
    case FUNC_INTERSECTION_ZOOM:
        readIntersectionZoomDescription(client, message);
        break;
    case FUNC_INTERSECTION_MAP:
        readIntersectionZoomDescription(client, message);
        break;
    }
}
