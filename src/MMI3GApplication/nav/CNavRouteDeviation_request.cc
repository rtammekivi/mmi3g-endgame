/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c _ZN18CNavDeviationPlaceC1Ev=0x08e3dbc4 _ZN18CNavDeviationPlaceD1Ev=0x08e3dbfc _ZN11CNavTrailIdC1Ev=0x081b030c _ZN11CNavTrailIdD1Ev=0x081b0388 _ZN22CNavDeviationParameterC1ERK11CNavPayload=0x08e3e49c _ZN22CNavDeviationParameterD1Ev=0x08e3e4c0 */
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceRequestDeviation __asm__("d_09a7684c");
extern const char textDecodingFailed[] __asm__("s_09414230");
extern const char textStored[] __asm__("s_09414270");

enum { ACR_RP_DEVIATION_CALCULATE = 59 };

enum { REQUEST_RP_DEVIATIONCALCULATE = 0x80000005 };

enum { MAX_NAME_SIZE = 128 };

enum {
    DEVIATION_NONE,
    DEVIATION_DISTANCE,
    DEVIATION_PLACE,
    DEVIATION_SEGMENT,
    DEVIATION_SECTION,
    DEVIATION_TRAIL
};

enum {
    ERROR_FROM_NAVCORE = 32,
    ERROR_NOT_STORED = 64
};

enum {
    DETAIL_NO_HANDLE = 6,
    DETAIL_BAD_PARAMETER = 69
};

struct SDeviationPlace {
    int m_kind;
    int m_type;
    int m_longitude;
    int m_latitude;
    char m_name[MAX_NAME_SIZE];
};

struct SDeviationSection {
    int m_isForward;
    int m_length;
    SNavCoreTrailId m_first;
    SNavCoreTrailId m_last;
};

struct SDeviationTrail {
    int m_length;
    SNavCoreTrailId m_trail;
    int m_first;
    int m_last;
};

struct SDeviationPayload {
    SRouteClient m_client;
    int m_handle;
    int m_kind;
    union {
        int m_distance;
        SDeviationPlace m_place;
        SDeviationSection m_section;
        SDeviationTrail m_trail;
    };
};

struct SDeviationRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    union {
        SDeviationPayload m_deviation;
        int m_raw[278];
    };
};

void CNavRouteDeviation::requestRP_DeviationCalculate(const CHBMessageAddress &client, const unsigned short &handle,
                                                      const CNavDeviationList &parameters)
{
    CHBTrace trace(&traceRequestDeviation);
    const unsigned request = REQUEST_RP_DEVIATIONCALCULATE;
    int count = parameters.count();
    int distance = 0;
    CNavDeviationPlace place;
    int isForward = 0;
    int length = 0;
    CNavTrailId first;
    CNavTrailId last;
    int kind = DEVIATION_NONE;
    int trailFirst = 0;
    int trailLast = 0;
    if (count > 0) {
        CNavDeviationParameter parameter(parameters.at(0));
        int isDecoded = 0;
        if (parameter.readKind(&kind)) {
            switch (kind) {
            case DEVIATION_NONE:
                isDecoded = 1;
                break;
            case DEVIATION_DISTANCE:
                isDecoded = parameter.readDistance(&distance);
                break;
            case DEVIATION_PLACE:
                isDecoded = parameter.readPlace(&place);
                break;
            case DEVIATION_SEGMENT:
                isDecoded = parameter.readSegment(&isForward, &length, &first);
                break;
            case DEVIATION_SECTION:
                isDecoded = parameter.readSection(&isForward, &length, &first, &last);
                break;
            case DEVIATION_TRAIL:
                isDecoded = parameter.readTrail(&length, &first, trailFirst, trailLast);
                break;
            }
        } else {
            trace.info(textDecodingFailed);
        }
        if (!isDecoded) {
            const int code = ERROR_FROM_NAVCORE;
            const int detail = DETAIL_BAD_PARAMETER;
            m_impl->sendError(client, request, code, detail);
        }
    }
    if (handle) {
        SDeviationRequest message;
        int auftragsnummer = CSNCNavRouteImpl::nextAuftragsnummer();
        message.m_auftragsnummer = auftragsnummer;
        message.m_auftragstyp = ACR_RP_DEVIATION_CALCULATE;
        SDeviationPayload &payload = message.m_deviation;
        payload.m_client.m_address = 0;
        payload.m_client.m_sequence = 0;
        payload.m_handle = handle;
        payload.m_kind = kind;
        switch (kind) {
        case DEVIATION_DISTANCE:
            payload.m_distance = distance;
            break;
        case DEVIATION_NONE:
            payload.m_kind = 0;
            payload.m_distance = 0;
            break;
        case DEVIATION_PLACE:
            payload.m_place.m_kind = place.m_kind;
            payload.m_place.m_type = place.m_type;
            payload.m_place.m_longitude = place.m_longitude;
            payload.m_place.m_latitude = place.m_latitude;
            copyNavText(payload.m_place.m_name, place.m_name, MAX_NAME_SIZE);
            break;
        case DEVIATION_SEGMENT:
        case DEVIATION_SECTION:
            payload.m_section.m_isForward = isForward;
            payload.m_section.m_length = length;
            m_impl->convertId(&payload.m_section.m_first, first);
            m_impl->convertId(&payload.m_section.m_last, last);
            break;
        case DEVIATION_TRAIL:
            payload.m_trail.m_length = place.m_latitude;
            m_impl->convertId(&payload.m_trail.m_trail, first);
            payload.m_trail.m_first = trailFirst;
            payload.m_trail.m_last = trailLast;
            break;
        default:
            payload.m_kind = DEVIATION_DISTANCE;
            payload.m_distance = distance;
            break;
        }
        if (!m_impl->storeData(&message, messageSize(&message, payload))) {
            const int code = ERROR_NOT_STORED;
            const int detail = 0;
            m_impl->sendError(client, request, code, detail);
        } else {
            trace.info(textStored, auftragsnummer);
            SNavOrder order(auftragsnummer, client);
            m_impl->appendOrder(order);
        }
    } else {
        const int code = ERROR_FROM_NAVCORE;
        const int detail = DETAIL_NO_HANDLE;
        m_impl->sendError(client, request, code, detail);
    }
}
