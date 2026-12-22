/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 */
#include "CSNCNavMapImpl.h"

extern const CHBTraceInfo traceIntersectionDescription __asm__("d_09a764f4");
extern const CHBTraceInfo traceDistanceToManeuver __asm__("d_09a76500");
extern const char textFile[] __asm__("s_09410fac");
extern const char textIntersectionError[] __asm__("s_09411128");
extern const char textIntersectionStored[] __asm__("s_09411154");
extern const char textIntersectionDummy[] __asm__("s_09411194");
extern const char textDistanceError[] __asm__("s_094111d0");
extern const char textDistanceStored[] __asm__("s_094111fc");
extern const char textDistanceDummy[] __asm__("s_0941123c");

enum {
    ACR_IZ_DISTANCETOMANEUVERID = 3606,
    ACR_ISIZ_INTERSECTIONMAP = 3702,
    ACR_ISIZ_INTERSECTIONZOOM = 3704
};

enum { DUMMY_DATA_SIZE = 256 };

void CSNCNavMapImpl::requestIntersectionDescription(const CHBMessageAddress &client, const unsigned short &id, const unsigned char &width,
                                                    const unsigned char &height, const int &scale, const SNavMapCorners &corners,
                                                    int isZoom)
{
    CHBTrace trace(&traceIntersectionDescription);
    if (!m_isRegistered)
        sendIsMapCallBackFunctions();
    SMapRequest message;
    if (isZoom)
        message.m_auftragstyp = ACR_ISIZ_INTERSECTIONZOOM;
    else
        message.m_auftragstyp = ACR_ISIZ_INTERSECTIONMAP;
    int isStored = 0;
    if (mapRingSpeicher.isInitAndStoreIsOk(0)) {
        int auftragsnummer = mapRingSpeicher.nextAuftragsnummer();
        message.m_auftragsnummer = auftragsnummer;
        message.m_intersection.m_auftragsnummer = (unsigned short)auftragsnummer;
        message.m_intersection.m_id = id;
        message.m_intersection.m_width = width;
        message.m_intersection.m_height = height;
        message.m_intersection.m_scale = scale;
        message.m_intersection.m_corners[0] = corners.m_points[0].m_longitude;
        message.m_intersection.m_corners[1] = corners.m_points[0].m_latitude;
        message.m_intersection.m_corners[2] = corners.m_points[1].m_longitude;
        message.m_intersection.m_corners[3] = corners.m_points[1].m_latitude;
        message.m_intersection.m_corners[4] = corners.m_points[2].m_longitude;
        message.m_intersection.m_corners[5] = corners.m_points[2].m_latitude;
        message.m_intersection.m_corners[6] = corners.m_points[3].m_longitude;
        message.m_intersection.m_corners[7] = corners.m_points[3].m_latitude;
        if (mapRingSpeicher.storeData(&message, 60)) {
            trace.info(textIntersectionError);
            hbAssertFailed(207, textFile);
        } else {
            trace.info(textIntersectionStored, auftragsnummer);
            SNavOrder order(auftragsnummer, client);
            m_auftragVector.append(order);
            isStored = 1;
        }
    }
    if (!isStored) {
        trace.info(textIntersectionDummy);
        CNavDataBuffer data(DUMMY_DATA_SIZE);
        data.writeCount(0);
        if (message.m_auftragstyp == ACR_ISIZ_INTERSECTIONZOOM)
            intersectionZoomResult(client, id, data);
        else
            intersectionResult(client, id, data);
    }
}

void CSNCNavMapImpl::requestIZDistanceToManeuverId(const CHBMessageAddress &client, const unsigned short &id)
{
    CHBTrace trace(&traceDistanceToManeuver);
    if (!m_isRegistered)
        sendIsMapCallBackFunctions();
    int isStored = 0;
    if (mapRingSpeicher.isInitAndStoreIsOk(0)) {
        SMapRequest message;
        int auftragsnummer = mapRingSpeicher.nextAuftragsnummer();
        message.m_auftragsnummer = auftragsnummer;
        message.m_auftragstyp = ACR_IZ_DISTANCETOMANEUVERID;
        message.m_distance.m_id = id;
        if (mapRingSpeicher.storeData(&message, messageSize(&message, message.m_distance))) {
            trace.info(textDistanceError);
            hbAssertFailed(127, textFile);
        } else {
            trace.info(textDistanceStored, auftragsnummer);
            SNavOrder order(auftragsnummer, client);
            m_auftragVector.append(order);
            isStored = 1;
        }
    }
    if (!isStored) {
        trace.info(textDistanceDummy);
        const int first = 0;
        const int second = 0;
        const int third = 0;
        distanceToManeuverResult(client, id, first, second, third);
    }
}
