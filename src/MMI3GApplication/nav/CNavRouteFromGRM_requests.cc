/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c */
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceRequestImport __asm__("d_09a76830");
extern const char textStored[] __asm__("s_09413f50");

int storeReorderedTrip(const SRouteClient *client, const void *data, int size) __asm__("FUN_081ed494");
int storeRouteSections(const SRouteClient *client, const void *data, int size) __asm__("FUN_081ed4c4");

enum {
    ACR_RP_ROUTECALCULATE = 98,
    ACR_RI_GETROUTESECTIONS = 100,
    ACR_RI_NEXTROUTESECTIONS = 102,
    ACR_RI_NEWROUTESECTIONENTERED = 104,
    ACR_RP_REORDERTRIPDEFINITION = 106,
    ACR_GDT_IMPORT = 3730
};

enum {
    REQUEST_RI_GETROUTESECTIONS = 0x80000006,
    REQUEST_RI_NEWROUTESECTIONENTERED = 0x80000007,
    REQUEST_RI_NEXTROUTESECTIONS = 0x80000008,
    REQUEST_RP_REORDERTRIPDEFINITION = 0x80000009,
    REQUEST_RP_ROUTECALCULATE = 0x8000000b,
    REQUEST_GDT_IMPORT = 0x8000000f
};

enum {
    ERROR_BUSY = 64,
    ERROR_NOT_STORED = 65
};

void CNavRouteFromGRM::requestRI_NewRouteSectionEntered(const CHBMessageAddress &client, const unsigned short &handle)
{
    SRouteGRMRequest message;
    message.m_auftragsnummer = CSNCNavRouteImpl::nextAuftragsnummer();
    message.m_auftragstyp = ACR_RI_NEWROUTESECTIONENTERED;
    message.m_handle.m_client.m_address = client.m_address;
    message.m_handle.m_client.m_sequence = 0;
    message.m_handle.m_handle = handle;
    if (!m_impl->storeData(&message, MESSAGE_HEADER_SIZE + sizeof(message.m_handle))) {
        const unsigned request = REQUEST_RI_NEWROUTESECTIONENTERED;
        const int code = ERROR_NOT_STORED;
        const int detail = 0;
        m_impl->sendError(client, request, code, detail);
    }
}

void CNavRouteFromGRM::requestRI_NextRouteSections(const CHBMessageAddress &client, const unsigned short &handle)
{
    SRouteGRMRequest message;
    message.m_auftragsnummer = CSNCNavRouteImpl::nextAuftragsnummer();
    message.m_auftragstyp = ACR_RI_NEXTROUTESECTIONS;
    message.m_nextSections.m_client.m_address = client.m_address;
    message.m_nextSections.m_client.m_sequence = 0;
    message.m_nextSections.m_handle = handle;
    if (!m_impl->storeData(&message, MESSAGE_HEADER_SIZE + sizeof(message.m_nextSections))) {
        const unsigned request = REQUEST_RI_NEXTROUTESECTIONS;
        const int code = ERROR_NOT_STORED;
        const int detail = 0;
        m_impl->sendError(client, request, code, detail);
    }
}

void CNavRouteFromGRM::requestRP_ReorderTripDefinition(const CHBMessageAddress &client, const unsigned short &handle, const int &mode,
                                                       const unsigned char &useTraffic, const unsigned char &useTolls,
                                                       const unsigned char &useFerries, const unsigned char &isRoundTrip,
                                                       const int &count)
{
    SRouteGRMRequest message;
    message.m_auftragsnummer = CSNCNavRouteImpl::nextAuftragsnummer();
    message.m_auftragstyp = ACR_RP_REORDERTRIPDEFINITION;
    SRouteReorderPayload &payload = message.m_reorder;
    payload.m_callback = storeReorderedTrip;
    payload.m_client.m_address = client.m_address;
    payload.m_client.m_sequence = client.m_sequence;
    payload.m_handle = handle;
    payload.m_mode = mode;
    payload.m_useTraffic = useTraffic;
    payload.m_useTolls = useTolls;
    payload.m_useFerries = useFerries;
    payload.m_isRoundTrip = isRoundTrip;
    payload.m_count = count;
    if (!m_impl->storeData(&message, messageSize(&message, payload))) {
        const unsigned request = REQUEST_RP_REORDERTRIPDEFINITION;
        const int code = ERROR_NOT_STORED;
        const int detail = 0;
        m_impl->sendError(client, request, code, detail);
    }
}

void CNavRouteFromGRM::requestRP_RouteCalculate(const CHBMessageAddress &client, const unsigned short &handle,
                                                const unsigned short &target)
{
    SRouteGRMRequest message;
    message.m_auftragsnummer = CSNCNavRouteImpl::nextAuftragsnummer();
    message.m_auftragstyp = ACR_RP_ROUTECALCULATE;
    message.m_calculate.m_client.m_address = client.m_address;
    message.m_calculate.m_client.m_sequence = client.m_sequence;
    message.m_calculate.m_handle = handle;
    message.m_calculate.m_target = target;
    if (!m_impl->storeData(&message, MESSAGE_HEADER_SIZE + sizeof(message.m_calculate))) {
        const unsigned request = REQUEST_RP_ROUTECALCULATE;
        const int code = ERROR_NOT_STORED;
        const int detail = 0;
        m_impl->sendError(client, request, code, detail);
    }
}

void CNavRouteFromGRM::requestRI_GetRouteSections(const CHBMessageAddress &client, const unsigned short &handle,
                                                  const unsigned short &section, const unsigned char &direction,
                                                  const CNavRouteTypeList &types, const CNavTrailId &first,
                                                  const unsigned char &mode, const CNavTrailId &last)
{
    SRouteGRMRequest message;
    message.m_auftragsnummer = CSNCNavRouteImpl::nextAuftragsnummer();
    message.m_auftragstyp = ACR_RI_GETROUTESECTIONS;
    SRouteSectionsPayload &payload = message.m_sections;
    payload.m_callback = storeRouteSections;
    payload.m_client.m_address = client.m_address;
    payload.m_client.m_sequence = client.m_sequence;
    payload.m_handle = handle;
    payload.m_section = section;
    payload.m_direction = direction;
    payload.m_mode = mode;
    m_impl->convertId(&payload.m_first, first);
    int count = types.count();
    if (count > MAX_SEGMENT_TYPES)
        count = MAX_SEGMENT_TYPES;
    int i;
    for (i = 0; i < count; ++i)
        payload.m_types[i] = types[i];
    payload.m_typeCount = count;
    for (i = count; i < MAX_SEGMENT_TYPES; ++i)
        payload.m_types[i] = 0;
    m_impl->convertId(&payload.m_last, last);
    if (!m_impl->storeData(&message, messageSize(&message, payload))) {
        const unsigned request = REQUEST_RI_GETROUTESECTIONS;
        const int code = ERROR_BUSY;
        const int detail = 0;
        m_impl->sendError(client, request, code, detail);
    }
}

void CNavRouteFromGRM::requestGDT_Import(const CHBMessageAddress &client)
{
    CHBTrace trace(&traceRequestImport);
    SRouteGRMRequest message;
    int auftragsnummer = CSNCNavRouteImpl::nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_GDT_IMPORT;
    message.m_import.m_mode = 0;
    if (!m_impl->storeData(&message, messageSize(&message, message.m_import))) {
        const unsigned request = REQUEST_GDT_IMPORT;
        const int code = ERROR_NOT_STORED;
        const int detail = 0;
        m_impl->sendError(client, request, code, detail);
    } else {
        trace.info(textStored, auftragsnummer);
        SNavOrder order(auftragsnummer, client);
        m_impl->appendOrder(order);
    }
}
