/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 */
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceReadError __asm__("d_09a766ac");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a766b8");
extern const char textErrorStart[] __asm__("s_09412948");
extern const char textErrorStop[] __asm__("s_09412978");
extern const char textErrorOptions[] __asm__("s_094129a8");
extern const char textErrorUnknown[] __asm__("s_094129e0");
extern const char textErrorText[] __asm__("s_09412a14");
extern const char textVectorError[] __asm__("s_09412a4c");
extern const char textStart[] __asm__("s_09412a74");
extern const char textStop[] __asm__("s_09412a9c");
extern const char textDestination[] __asm__("s_09412ac0");
extern const char textOptions[] __asm__("s_09412aec");
extern const char textError[] __asm__("s_09412b1c");
extern const char textUnknown[] __asm__("s_09412b30");
extern const char textLitLimVectorError[] __asm__("s_09412b7c");
extern const char textLitLimError[] __asm__("s_09412bb0");

enum {
    ACR_ERROR = -1,
    ACR_RI_TRIPDESTINATIONINFO_RESULT = 68,
    ACR_ROUTE_CHANGEROUTEOPTIONS = 135,
    ACR_ROUTE_CHANGEROUTEOPTIONS_RESULT = 136,
    ACR_RG_STARTGUIDANCE = 200,
    ACR_RG_STARTGUIDANCERESULT = 201,
    ACR_RG_STOPGUIDANCE = 202,
    ACR_RG_STOPGUIDANCERESULT = 203
};

enum { REQUEST_CHANGE_ROUTE_OPTIONS = 0x8000000e };

enum { ERROR_FROM_NAVCORE = 32 };

void CSNCNavRouteImpl::readError(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceReadError);
    const SRouteErrorResult *result = (const SRouteErrorResult *)message;
    const unsigned short handle = 0;
    switch (result->m_failedTyp) {
    case ACR_RG_STARTGUIDANCE:
    case ACR_RG_STARTGUIDANCERESULT:
        trace.info(textErrorStart);
        startGuidanceResult(client, handle);
        break;
    case ACR_RG_STOPGUIDANCE:
    case ACR_RG_STOPGUIDANCERESULT:
        trace.info(textErrorStop);
        stopGuidanceResult(client);
        break;
    case ACR_ROUTE_CHANGEROUTEOPTIONS:
    case ACR_ROUTE_CHANGEROUTEOPTIONS_RESULT:
        trace.info(textErrorOptions);
        reportError(client, REQUEST_CHANGE_ROUTE_OPTIONS, ERROR_FROM_NAVCORE, result->m_error);
        break;
    default:
        trace.info(textErrorUnknown, result->m_failedTyp, result->m_auftragsnummer);
        break;
    }
    trace.info(textErrorText, result->m_error, result->m_text);
}

void CSNCNavRouteImpl::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = routeRingSpeicher.peekData(&size, 0);
    if (routeRingSpeicher.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer))
            trace.error(textVectorError, auftragsnummer);
        switch (auftragstyp) {
        case ACR_RG_STARTGUIDANCERESULT:
            trace.info(textStart);
            readStartGuidance(message, client);
            break;
        case ACR_RG_STOPGUIDANCERESULT:
            trace.info(textStop);
            readStopGuidance(client);
            break;
        case ACR_RI_TRIPDESTINATIONINFO_RESULT:
            trace.info(textDestination);
            readTripDestinationInfo(message);
            break;
        case ACR_ROUTE_CHANGEROUTEOPTIONS_RESULT:
            trace.info(textOptions);
            readChangeRouteOptions(message, client);
            break;
        case ACR_ERROR:
            trace.info(textError);
            readError(message, client);
            break;
        default:
            trace.info(textUnknown, auftragstyp, auftragsnummer);
            break;
        }
    }
    const SNavCoreMessage *litLimMessage = routeRingSpeicherLitLim.peekData(&size, 0);
    if (routeRingSpeicherLitLim.isReadOk() && litLimMessage) {
        int auftragsnummer = litLimMessage->m_auftragsnummer;
        int auftragstyp = litLimMessage->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer))
            trace.error(textLitLimVectorError, auftragsnummer);
        switch (auftragstyp) {
        case ACR_ROUTE_CHANGEROUTEOPTIONS_RESULT:
            trace.info(textOptions);
            readChangeRouteOptions(litLimMessage, client);
            break;
        case ACR_ERROR:
            trace.info(textLitLimError);
            readError(litLimMessage, client);
            break;
        default:
            trace.info(textUnknown, auftragstyp, auftragsnummer);
            break;
        }
    }
}
