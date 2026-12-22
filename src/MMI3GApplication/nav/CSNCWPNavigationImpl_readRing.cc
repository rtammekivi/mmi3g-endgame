/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 */
#include "CSNCWPNavigationImpl.h"

extern const CHBTraceInfo traceReadWPError __asm__("d_09a76b88");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76c18");
extern const char textError[] __asm__("s_094172f8");
extern const char textUnexpectedError[] __asm__("s_094174a8");
extern const char textVectorError[] __asm__("s_094174d4");
extern const char textUnknown[] __asm__("s_094176f0");
extern const char textErrorTrackpointdataget[] __asm__("s_09417334");
extern const char textErrorTrackpointnavigationdataget[] __asm__("s_09417364");
extern const char textErrorWaypointcreate[] __asm__("s_094173a0");
extern const char textErrorTrackpointdataclean[] __asm__("s_094173cc");
extern const char textErrorTrackpointsetoperatingmode[] __asm__("s_09417400");
extern const char textErrorTrackpointmemoryutilization[] __asm__("s_09417438");
extern const char textErrorWaypointcleanattribute[] __asm__("s_09417474");
extern const char textTrackpointDataGet[] __asm__("s_09417510");
extern const char textTrackpointNavigationDataGet[] __asm__("s_09417538");
extern const char textWayPointCreate[] __asm__("s_0941756c");
extern const char textTrackpointDataClean[] __asm__("s_09417594");
extern const char textTrackpointSetOperatingMode[] __asm__("s_094175c0");
extern const char textTrackpointMemoryUtilization[] __asm__("s_094175f4");
extern const char textWayPointCleanAttribute[] __asm__("s_09417628");
extern const char textTrackpointUpdate[] __asm__("s_09417658");
extern const char textTrackInfo[] __asm__("s_09417680");
extern const char textTrackpointLatest[] __asm__("s_094176a0");
extern const char textTrackpointMode[] __asm__("s_094176c8");

enum {
    ACR_ERROR = -1,
    ACR_WP_TRACKPOINTDATAGET = 4000,
    ACR_WP_TRACKPOINTDATAGET_RESULT = 4001,
    ACR_WP_WAYPOINTCREATE = 4002,
    ACR_WP_WAYPOINTCREATE_RESULT = 4003,
    ACR_WP_TRACKPOINTDATACLEAN = 4004,
    ACR_WP_TRACKPOINTDATACLEAN_RESULT = 4005,
    ACR_WP_TRACKPOINTNAVIGATIONDATAGET = 4006,
    ACR_WP_TRACKPOINTNAVIGATIONDATAGET_RESULT = 4007,
    ACR_WP_TRACKPOINTUPDATE_RESULT = 4008,
    ACR_WP_TRACKINFO_RESULT = 4010,
    ACR_WP_TRACKPOINTLATEST_RESULT = 4011,
    ACR_WP_TRACKPOINTSETOPERATINGMODE = 4034,
    ACR_WP_TRACKPOINTSETOPERATINGMODE_RESULT = 4035,
    ACR_WP_TRACKPOINTMEMORYUTILIZATION = 4036,
    ACR_WP_TRACKPOINTMEMORYUTILIZATION_RESULT = 4037,
    ACR_WP_TRACKPOINTMODE_RESULT = 4041,
    ACR_WP_WAYPOINTCLEANATTRIBUTE = 4042,
    ACR_WP_WAYPOINTCLEANATTRIBUTE_RESULT = 4043
};

enum { ERROR_NAVCORE = 32 };

enum {
    REQUEST_TRACKPOINTDATAGET = 0x80000000,
    REQUEST_TRACKPOINTNAVIGATIONDATAGET = 0x80000006,
    REQUEST_WAYPOINTCREATE = 0x80000001,
    REQUEST_TRACKPOINTDATACLEAN = 0x80000002,
    REQUEST_TRACKPOINTSETOPERATINGMODE = 0x80000003,
    REQUEST_TRACKPOINTMEMORYUTILIZATION = 0x80000004,
    REQUEST_WAYPOINTCLEANATTRIBUTE = 0x80000005
};

void CSNCWPNavigationImpl::readWPError(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceReadWPError);
    const SNavCoreError *error = (const SNavCoreError *)message;
    trace.info(textError, error->m_failedTyp, error->m_auftragsnummer, error->m_text);
    int code = ERROR_NAVCORE;
    int detail = error->m_error;
    int request;
    int isKnown = 1;
    switch (error->m_failedTyp) {
    case ACR_WP_TRACKPOINTDATAGET:
    case ACR_WP_TRACKPOINTDATAGET_RESULT:
        trace.info(textErrorTrackpointdataget);
        request = REQUEST_TRACKPOINTDATAGET;
        break;
    case ACR_WP_TRACKPOINTNAVIGATIONDATAGET:
    case ACR_WP_TRACKPOINTNAVIGATIONDATAGET_RESULT:
        trace.info(textErrorTrackpointnavigationdataget);
        request = REQUEST_TRACKPOINTNAVIGATIONDATAGET;
        break;
    case ACR_WP_WAYPOINTCREATE:
    case ACR_WP_WAYPOINTCREATE_RESULT:
        trace.info(textErrorWaypointcreate);
        request = REQUEST_WAYPOINTCREATE;
        break;
    case ACR_WP_TRACKPOINTDATACLEAN:
    case ACR_WP_TRACKPOINTDATACLEAN_RESULT:
        trace.info(textErrorTrackpointdataclean);
        request = REQUEST_TRACKPOINTDATACLEAN;
        break;
    case ACR_WP_TRACKPOINTSETOPERATINGMODE:
    case ACR_WP_TRACKPOINTSETOPERATINGMODE_RESULT:
        trace.info(textErrorTrackpointsetoperatingmode);
        request = REQUEST_TRACKPOINTSETOPERATINGMODE;
        break;
    case ACR_WP_TRACKPOINTMEMORYUTILIZATION:
    case ACR_WP_TRACKPOINTMEMORYUTILIZATION_RESULT:
        trace.info(textErrorTrackpointmemoryutilization);
        request = REQUEST_TRACKPOINTMEMORYUTILIZATION;
        break;
    case ACR_WP_WAYPOINTCLEANATTRIBUTE:
    case ACR_WP_WAYPOINTCLEANATTRIBUTE_RESULT:
        trace.info(textErrorWaypointcleanattribute);
        request = REQUEST_WAYPOINTCLEANATTRIBUTE;
        break;
    default:
        trace.info(textUnexpectedError, error->m_auftragstyp);
        isKnown = 0;
        break;
    }
    if (isKnown) {
        unsigned failedRequest = request;
        sendError(client, failedRequest, code, detail);
    }
}

void CSNCWPNavigationImpl::readRing()
{
    int size = 0;
    const SNavCoreMessage *message = ringSpeicher.peekData(&size, 0);
    if (ringSpeicher.isReadOk() && message) {
        CHBTrace trace(&traceReadRingSpeicher);
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer)) {
            trace.info(textVectorError, auftragsnummer, auftragstyp);
            return;
        }
        switch (auftragstyp) {
        case ACR_WP_TRACKPOINTDATAGET_RESULT:
            trace.info(textTrackpointDataGet);
            readWPTrackpointDataGet(message, client);
            break;
        case ACR_WP_TRACKPOINTNAVIGATIONDATAGET_RESULT:
            trace.info(textTrackpointNavigationDataGet);
            readWPTrackpointNavigationDataGet(message, client);
            break;
        case ACR_WP_WAYPOINTCREATE_RESULT:
            trace.info(textWayPointCreate);
            readWPWayPointCreate(message, client);
            break;
        case ACR_WP_TRACKPOINTDATACLEAN_RESULT:
            trace.info(textTrackpointDataClean);
            readWPTrackpointDataClean(message, client);
            break;
        case ACR_WP_TRACKPOINTSETOPERATINGMODE_RESULT:
            trace.info(textTrackpointSetOperatingMode);
            readWPTrackpointSetOperatingMode(message, client);
            break;
        case ACR_WP_TRACKPOINTMEMORYUTILIZATION_RESULT:
            trace.info(textTrackpointMemoryUtilization);
            readWPTrackpointMemoryUtilization(message, client);
            break;
        case ACR_WP_WAYPOINTCLEANATTRIBUTE_RESULT:
            trace.info(textWayPointCleanAttribute);
            readWPWayPointCleanAttribute(message, client);
            break;
        case ACR_WP_TRACKPOINTUPDATE_RESULT:
            trace.info(textTrackpointUpdate);
            readWPTrackpointUpdate(message);
            break;
        case ACR_WP_TRACKINFO_RESULT:
            trace.info(textTrackInfo);
            readWPTrackInfo(message);
            break;
        case ACR_WP_TRACKPOINTLATEST_RESULT:
            trace.info(textTrackpointLatest);
            readWPTrackpointLatest(message);
            break;
        case ACR_WP_TRACKPOINTMODE_RESULT:
            trace.info(textTrackpointMode);
            readWPTrackpointMode(message);
            break;
        case ACR_ERROR:
            readWPError(message, client);
            break;
        default:
            trace.info(textUnknown, auftragstyp, auftragsnummer);
            break;
        }
    }
}
