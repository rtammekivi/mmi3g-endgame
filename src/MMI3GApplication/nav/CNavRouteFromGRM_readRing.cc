/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN8CNavTextC1EPKcii=0x081b0848 _ZN8CNavTextD1Ev=0x081b086c _ZN13CNavTripOrderC1Ev=0x08e34890 _ZN13CNavTripOrderD1Ev=0x08e34830 */
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceRouteCalculate __asm__("d_09a767f4");
extern const CHBTraceInfo traceReorder __asm__("d_09a767e8");
extern const CHBTraceInfo traceImport __asm__("d_09a767dc");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a7680c");
extern const char textRouteCalculateError[] __asm__("s_09413b54");
extern const char textReorderNoError[] __asm__("s_09413b78");
extern const char textReorderError[] __asm__("s_09413be0");
extern const char textImportPath[] __asm__("s_09413c0c");
extern const char textImportError[] __asm__("s_09413c48");
extern const char textVectorError[] __asm__("s_09413c68");
extern const char textUnknown[] __asm__("s_09413e44");
extern const char textGetRouteSections[] __asm__("s_09413c90");
extern const char textNewSection[] __asm__("s_09413cb4");
extern const char textSectionChanged[] __asm__("s_09413ce0");
extern const char textDeviationSegments[] __asm__("s_09413d08");
extern const char textRouteCalculate[] __asm__("s_09413d3c");
extern const char textDeviationCalculate[] __asm__("s_09413d60");
extern const char textAvailableInfo[] __asm__("s_09413d84");
extern const char textInfoChanged[] __asm__("s_09413db8");
extern const char textDistanceTime[] __asm__("s_09413ddc");
extern const char textReorder[] __asm__("s_09413e00");
extern const char textImport[] __asm__("s_09413e28");

enum {
    ACR_RP_DEVIATIONCALCULATE_RESULT = 60,
    ACR_RI_GETAVAILABLEROUTEINFO_RESULT = 64,
    ACR_RI_ROUTEINFOCHANGED_RESULT = 67,
    ACR_RP_DEVIATIONSEGMENTSGET_RESULT = 97,
    ACR_RP_ROUTECALCULATE_RESULT = 99,
    ACR_RI_GETROUTESECTIONS_RESULT = 101,
    ACR_RI_NEWROUTESECTIONENTERED_RESULT = 103,
    ACR_RI_ROUTESECTIONCHANGED_RESULT = 105,
    ACR_RP_REORDERTRIPDEFINITION_RESULT = 107,
    ACR_RP_DISTANCETIMEINFO_RESULT = 109,
    ACR_GDT_IMPORT_RESULT = 3731
};

enum {
    REQUEST_RP_REORDERTRIPDEFINITION = 0x80000009,
    REQUEST_RP_ROUTECALCULATE = 0x8000000b
};

enum { ERROR_FROM_NAVCORE = 32 };

void CNavRouteFromGRM::readRP_RouteCalculate(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceRouteCalculate);
    const SRouteHandleResult *result = (const SRouteHandleResult *)message;
    CHBMessageAddress client;
    client.m_address = result->m_address;
    client.m_sequence = result->m_sequence;
    if (!result->m_error) {
        unsigned short handle = result->m_handle;
        m_impl->routeCalculateResult(client, handle);
    } else {
        const unsigned request = REQUEST_RP_ROUTECALCULATE;
        const int code = ERROR_FROM_NAVCORE;
        const int detail = (unsigned char)result->m_error;
        trace.info(textRouteCalculateError, result->m_error);
        m_impl->sendError(client, request, code, detail);
    }
}

void CNavRouteFromGRM::readRP_ReorderTripDefinition(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceReorder);
    const SRouteResult *result = (const SRouteResult *)message;
    CHBMessageAddress client;
    client.m_address = result->m_address;
    client.m_sequence = result->m_sequence;
    if (!result->m_error) {
        const int error = 0;
        CNavTripOrder order;
        trace.info(textReorderNoError);
        m_impl->reorderTripDefinitionResult(client, error, order);
    } else {
        const unsigned request = REQUEST_RP_REORDERTRIPDEFINITION;
        const int code = ERROR_FROM_NAVCORE;
        const int detail = (unsigned char)result->m_error;
        trace.info(textReorderError, result->m_error);
        m_impl->sendError(client, request, code, detail);
    }
}

void CNavRouteFromGRM::readGDT_Import(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceImport);
    const SRouteImportResult *result = (const SRouteImportResult *)message;
    if (!result->m_error) {
        int id = result->m_id;
        CNavText path(result->m_path, 1);
        trace.info(textImportPath, result->m_path);
        m_impl->importResult(client, id, path);
    } else {
        const unsigned request = REQUEST_RP_REORDERTRIPDEFINITION;
        const int code = ERROR_FROM_NAVCORE;
        const int detail = (unsigned char)result->m_error;
        trace.info(textImportError, result->m_error);
        m_impl->sendError(client, request, code, detail);
    }
}

void CNavRouteFromGRM::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = routeRingSpeicherSegments.peekData(&size, 0);
    if (routeRingSpeicherSegments.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer) {
            switch (auftragstyp) {
            case ACR_RP_DEVIATIONCALCULATE_RESULT:
            case ACR_GDT_IMPORT_RESULT:
                if (!m_impl->takeOrder(client, auftragsnummer))
                    trace.info(textVectorError, auftragsnummer);
                break;
            }
        }
        switch (auftragstyp) {
        case ACR_RI_GETROUTESECTIONS_RESULT:
            trace.info(textGetRouteSections);
            readRI_GetRouteSections(message);
            break;
        case ACR_RI_NEWROUTESECTIONENTERED_RESULT:
            trace.info(textNewSection);
            readRI_NewRouteSectionEntered(message);
            break;
        case ACR_RI_ROUTESECTIONCHANGED_RESULT:
            trace.info(textSectionChanged);
            readRI_RouteSectionChanged(message);
            break;
        case ACR_RP_DEVIATIONSEGMENTSGET_RESULT:
            trace.info(textDeviationSegments);
            break;
        case ACR_RP_ROUTECALCULATE_RESULT:
            trace.info(textRouteCalculate);
            readRP_RouteCalculate(message);
            break;
        case ACR_RP_DEVIATIONCALCULATE_RESULT:
            trace.info(textDeviationCalculate);
            readRP_DeviationCalculate(message, client);
            break;
        case ACR_RI_GETAVAILABLEROUTEINFO_RESULT:
            trace.info(textAvailableInfo);
            break;
        case ACR_RI_ROUTEINFOCHANGED_RESULT:
            trace.info(textInfoChanged);
            readRI_RouteInfoChanged(message);
            break;
        case ACR_RP_DISTANCETIMEINFO_RESULT:
            trace.info(textDistanceTime);
            readRP_DistanceTimeInfo(message);
            break;
        case ACR_RP_REORDERTRIPDEFINITION_RESULT:
            trace.info(textReorder);
            readRP_ReorderTripDefinition(message);
            break;
        case ACR_GDT_IMPORT_RESULT:
            trace.info(textImport);
            readGDT_Import(message, client);
            break;
        default:
            trace.info(textUnknown, auftragstyp);
            break;
        }
    }
}
