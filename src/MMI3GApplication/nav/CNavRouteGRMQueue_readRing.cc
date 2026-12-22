/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 */
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceGetRouteInfo __asm__("d_09a7677c");
extern const CHBTraceInfo traceDelete __asm__("d_09a76758");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76788");
extern const char textFile[] __asm__("s_09413390");
extern const char textRouteInfoError[] __asm__("s_09413404");
extern const char textAddress[] __asm__("s_09413428");
extern const char textDeleteError[] __asm__("s_09413460");
extern const char textVectorError[] __asm__("s_09413480");
extern const char textRouteInfo[] __asm__("s_094134ac");
extern const char textVisibility[] __asm__("s_094134d4");
extern const char textDelete[] __asm__("s_094134f8");
extern const char textError[] __asm__("s_09413518");

enum {
    ACR_ERROR = -1,
    ACR_RI_GETROUTEINFO_RESULT2 = 71,
    ACR_GDT_DELETE_RESULT = 3733,
    ACR_GDT_VISIBILITY_RESULT = 3735
};

enum {
    REQUEST_RI_GETROUTEINFO = 0x8000000d,
    REQUEST_GDT_DELETE = 0x80000010
};

enum { ERROR_FROM_NAVCORE = 32 };

void CNavRouteGRMQueue::readRI_GetRouteInfo(const SNavCoreMessage *message, const CHBMessageAddress &order)
{
    CHBTrace trace(&traceGetRouteInfo);
    const SRouteInfoResult *result = (const SRouteInfoResult *)message;
    CHBMessageAddress client;
    client.m_address = result->m_address;
    client.m_sequence = result->m_sequence;
    if (client.m_address != order.m_address)
        hbAssertFailed(259, textFile);
    int isFailed = 1;
    if (!result->m_error) {
        int size = (unsigned short)result->m_size;
        if (size > 0) {
            unsigned short handle = result->m_handle;
            CNavDataBuffer data(size);
            if (data.store(result->m_data, size)) {
                m_impl->getRouteInfoResult(client, handle, data);
                isFailed = 0;
            }
        }
    }
    if (isFailed) {
        const unsigned request = REQUEST_RI_GETROUTEINFO;
        const int code = ERROR_FROM_NAVCORE;
        const int detail = (unsigned char)result->m_error;
        trace.info(textRouteInfoError, result->m_error);
        m_impl->sendError(client, request, code, detail);
    }
}

void CNavRouteGRMQueue::readGDT_Delete(const SNavCoreMessage *message, const CHBMessageAddress &order)
{
    CHBTrace trace(&traceDelete);
    const SRouteDeleteResult *result = (const SRouteDeleteResult *)message;
    CHBMessageAddress client;
    client.m_address = result->m_address;
    client.m_sequence = result->m_sequence;
    if (client.m_address != order.m_address)
        trace.error(textAddress);
    int isFailed = 1;
    if (!result->m_error) {
        int size = (unsigned short)result->m_size;
        if (size > 0) {
            CNavDataBuffer data(size);
            if (data.store(result->m_data, size)) {
                m_impl->deleteResult(order, data);
                isFailed = 0;
            }
        }
    }
    if (isFailed) {
        const unsigned request = REQUEST_GDT_DELETE;
        const int code = ERROR_FROM_NAVCORE;
        const int detail = (unsigned char)result->m_error;
        trace.info(textDeleteError, result->m_error);
        m_impl->sendError(order, request, code, detail);
    }
}

void CNavRouteGRMQueue::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = routeRingSpeicherTrip.peekData(&size, 0);
    if (routeRingSpeicherTrip.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer) {
            if (!m_impl->takeOrder(client, auftragsnummer)) {
                trace.info(textVectorError, auftragsnummer);
                return;
            }
            switch (auftragstyp) {
            case ACR_RI_GETROUTEINFO_RESULT2:
                trace.info(textRouteInfo);
                readRI_GetRouteInfo(message, client);
                break;
            case ACR_GDT_VISIBILITY_RESULT:
                trace.info(textVisibility);
                readGDT_Visibility(message, client);
                break;
            case ACR_GDT_DELETE_RESULT:
                trace.info(textDelete);
                readGDT_Delete(message, client);
                break;
            case ACR_ERROR:
                trace.info(textError);
                readError(message, client);
                break;
            }
        }
    }
}
