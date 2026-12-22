/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c */
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceDeleteTrip __asm__("d_09a766f4");
extern const CHBTraceInfo traceStartGuidance __asm__("d_09a766e8");
extern const CHBTraceInfo traceStopGuidance __asm__("d_09a766dc");
extern const CHBTraceInfo traceChangeRouteOptions __asm__("d_09a766d0");
extern const char textOptionsStored[] __asm__("s_09412bd0");
extern const char textStopError[] __asm__("s_09412c10");
extern const char textStopStored[] __asm__("s_09412c38");
extern const char textStartError[] __asm__("s_09412c70");
extern const char textStartStored[] __asm__("s_09412c98");

enum {
    ACR_ROUTE_GETSEGMENTS = 70,
    ACR_ROUTE_CHANGEROUTEOPTIONS = 135,
    ACR_RG_STARTGUIDANCE = 200,
    ACR_RG_STOPGUIDANCE = 202
};

enum {
    REQUEST_DELETE_TRIP = 0x80000001,
    REQUEST_START_GUIDANCE = 0x80000002,
    REQUEST_STOP_GUIDANCE = 0x80000003,
    REQUEST_GET_SEGMENTS = 0x8000000d,
    REQUEST_CHANGE_ROUTE_OPTIONS = 0x8000000e
};

enum {
    ERROR_FROM_NAVCORE = 32,
    ERROR_NOT_AVAILABLE = 64,
    ERROR_NOT_STORED = 65,
    DETAIL_DELETE_TRIP = 89
};

void CSNCNavRouteImpl::requestRoute_DeleteTrip(const CHBMessageAddress &client, const unsigned short &handle)
{
    CHBTrace trace(&traceDeleteTrip);
    const unsigned request = REQUEST_DELETE_TRIP;
    if (sendDeleteTrip(handle)) {
        deleteTripResult(client, handle);
    } else {
        const int code = ERROR_FROM_NAVCORE;
        const int detail = DETAIL_DELETE_TRIP;
        sendError(client, request, code, detail);
    }
}

void CSNCNavRouteImpl::requestRoute_GetSegments(const CHBMessageAddress &client, const unsigned short &handle,
                                                const CNavRouteTypeList &types)
{
    SRouteSegmentsRequest message;
    message.m_auftragsnummer = nextAuftragsnummer();
    message.m_auftragstyp = ACR_ROUTE_GETSEGMENTS;
    message.m_address = client.m_address;
    message.m_sequence = client.m_sequence;
    SRouteSegmentsPayload &segments = message.m_segments;
    segments.m_handle = handle;
    int count = types.count();
    if (count > MAX_SEGMENT_TYPES)
        count = MAX_SEGMENT_TYPES;
    int i;
    for (i = 0; i < count; ++i)
        segments.m_types[i] = types[i];
    segments.m_typeCount = count;
    for (i = count; i < MAX_SEGMENT_TYPES; ++i)
        segments.m_types[i] = 0;
    if (routeRingSpeicherSegments.storeData(&message, messageSize(&message, segments)))
    {
        const unsigned request = REQUEST_GET_SEGMENTS;
        const int code = ERROR_NOT_AVAILABLE;
        const int detail = 0;
        sendError(client, request, code, detail);
    }
}

void CSNCNavRouteImpl::requestRoute_ChangeRouteOptions(const CHBMessageAddress &client, const unsigned short &handle,
                                                       const unsigned char &mode, const CHBString &text,
                                                       const CNavRouteTypeList &types, const CNavRouteAreaList &areas)
{
    CHBTrace trace(&traceChangeRouteOptions);
    const unsigned request = REQUEST_CHANGE_ROUTE_OPTIONS;
    SRouteOptionsRequest message;
    int auftragsnummer = nextAuftragsnummer();
    SRouteOptionsPayload &options = message.m_options;
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_ROUTE_CHANGEROUTEOPTIONS;
    options.m_address = client.m_address;
    options.m_sequence = client.m_sequence;
    options.m_handle = handle;
    options.m_mode = mode;
    copyNavText(options.m_text, text, MAX_OPTION_TEXT);
    int i;
    int count = types.count();
    if ((unsigned)count > MAX_OPTION_TYPES)
        count = MAX_OPTION_TYPES;
    options.m_typeCount = count;
    for (i = 0; i < count; ++i)
        options.m_types[i] = types[i];
    count = areas.count();
    if ((unsigned)count > MAX_OPTION_AREAS)
        count = MAX_OPTION_AREAS;
    options.m_areaCount = count;
    for (i = 0; i < count; ++i) {
        options.m_areas[i].m_first = areas.at(i).m_first;
        options.m_areas[i].m_second = areas.at(i).m_second;
    }
    if (routeRingSpeicherLitLim.storeData(&message, messageSize(&message, options))) {
        const int code = ERROR_NOT_STORED;
        const int detail = 0;
        sendError(client, request, code, detail);
    } else {
        trace.info(textOptionsStored, auftragsnummer);
        SNavOrder order(auftragsnummer, client);
        m_auftragVector.append(order);
    }
}

void CSNCNavRouteImpl::requestRG_StopGuidance(const CHBMessageAddress &client)
{
    CHBTrace trace(&traceStopGuidance);
    SRouteGuidanceRequest message;
    int auftragsnummer = nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_RG_STOPGUIDANCE;
    if (routeRingSpeicher.storeData(&message, 12)) {
        trace.info(textStopError);
        reportError(client, REQUEST_STOP_GUIDANCE, ERROR_NOT_AVAILABLE, 0);
    } else {
        trace.info(textStopStored, auftragsnummer);
        SNavOrder order(auftragsnummer, client);
        m_auftragVector.append(order);
    }
}

void CSNCNavRouteImpl::requestRG_StartGuidance(const CHBMessageAddress &client, const unsigned short &handle)
{
    CHBTrace trace(&traceStartGuidance);
    SRouteGuidanceRequest message;
    int auftragsnummer = nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_RG_STARTGUIDANCE;
    message.m_handle = handle;
    if (routeRingSpeicher.storeData(&message, 12)) {
        trace.info(textStartError);
        reportError(client, REQUEST_START_GUIDANCE, ERROR_NOT_AVAILABLE, 0);
    } else {
        trace.info(textStartStored, auftragsnummer);
        SNavOrder order(auftragsnummer, client);
        m_auftragVector.append(order);
    }
}
