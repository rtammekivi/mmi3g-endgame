/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN20CSNCNavRoute_NewTripC1EP16CSNCNavRouteImpl=0x081ea908 _ZTV20CSNCNavRoute_NewTrip=0x09412eec _ZN16CRouteRingReaderC2Ev=0x08e45ecc _ZN16CNavTripStationsC1Ei=0x08e31f4c _ZN19CNavTripDescriptionC1Ev=0x08e3a9fc _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN14CNavDataBufferC1Ei=0x08defe44 */
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceReadError __asm__("d_09a76710");
extern const CHBTraceInfo traceReadNewTrip __asm__("d_09a7671c");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76728");
extern const CHBTraceInfo traceRequestNewTrip __asm__("d_09a76740");
extern const char textErrorAddress[] __asm__("s_09412f1c");
extern const char textErrorResponse[] __asm__("s_09412f54");
extern const char textRead[] __asm__("s_09413084");
extern const char textReadAddress[] __asm__("s_094130b8");
extern const char textReadResponse[] __asm__("s_094130e8");
extern const char textVectorError[] __asm__("s_09413130");
extern const char textResult[] __asm__("s_0941315c");
extern const char textError[] __asm__("s_09413198");
extern const char textUnknown[] __asm__("s_094131b0");
extern const char textRequest[] __asm__("s_094131e8");

enum {
    ACR_ERROR = -1,
    ACR_ROUTE_NEWTRIP = 128,
    ACR_ROUTE_NEWTRIP_STATION = 129,
    ACR_ROUTE_NEWTRIPRESULT = 130
};

enum {
    MAX_ORDERS = 4,
    MAX_STATIONS = 8,
    TRIP_DATA_SIZE = 1024
};

enum { REQUEST_TRIP_INFO = 0x80000004 };

enum {
    ERROR_FROM_NAVCORE = 32,
    DETAIL_UNKNOWN_HANDLE = 64
};

CSNCNavRoute_NewTrip::CSNCNavRoute_NewTrip(CSNCNavRouteImpl *impl)
    : m_impl(impl), m_statFlag(-1), m_handle(0), m_stations(MAX_STATIONS), m_flags(1), m_auftragsnummer(-1),
      m_auftragVector(MAX_ORDERS), m_channel(routeRingSpeicherNewTrip.openNewTripChannel()), m_data(TRIP_DATA_SIZE)
{
    setNotification(0);
    m_data.setEncoding(currentNavTextEncoding());
}

void CSNCNavRoute_NewTrip::readErrorRoute_NewTrip(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceReadError);
    const SRouteErrorResult *result = (const SRouteErrorResult *)message;
    switch (result->m_failedTyp) {
    case ACR_ROUTE_NEWTRIP:
    case ACR_ROUTE_NEWTRIP_STATION:
    case ACR_ROUTE_NEWTRIPRESULT: {
        CHBMessageAddress address = client;
        if (!address.m_address) {
            trace.error(textErrorAddress, m_client.m_address);
            address = m_client;
        }
        const unsigned short handle = 0;
        trace.info(textErrorResponse, address.m_address, handle);
        m_impl->newTripResult(m_client, handle);
        break;
    }
    }
}

void CSNCNavRoute_NewTrip::requestRoute_TripInfo(const CHBMessageAddress &client, const unsigned short &handle)
{
    if (handle && m_handle == handle)
        m_impl->tripInfoResult(client, m_handle, m_stations, m_flags, m_description);
    else {
        const unsigned request = REQUEST_TRIP_INFO;
        const int code = ERROR_FROM_NAVCORE;
        const int detail = DETAIL_UNKNOWN_HANDLE;
        m_impl->sendError(client, request, code, detail);
    }
}

void CSNCNavRoute_NewTrip::readRoute_NewTrip(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceReadNewTrip);
    const SRouteNewTripResult *result = (const SRouteNewTripResult *)message;
    trace.info(textRead, m_auftragsnummer, m_statFlag, m_stations.count(), result->m_handle);
    if (m_statFlag < m_stations.count() && result->m_handle) {
        ++m_statFlag;
        writeRoute_NewTrip();
    } else {
        m_statFlag = -1;
        m_auftragsnummer = -1;
        m_handle = result->m_handle;
        CHBMessageAddress address = client;
        if (!address.m_address) {
            trace.error(textReadAddress, m_client.m_address);
            address = m_client;
        }
        trace.info(textReadResponse, address.m_address, m_handle);
        m_impl->newTripResult(address, m_handle);
    }
}

void CSNCNavRoute_NewTrip::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = routeRingSpeicherNewTrip.peekData(&size, 0);
    if (routeRingSpeicherNewTrip.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer))
            trace.info(textVectorError, auftragsnummer);
        switch (auftragstyp) {
        case ACR_ROUTE_NEWTRIPRESULT:
            trace.info(textResult, m_client.m_address);
            readRoute_NewTrip(message, client);
            break;
        case ACR_ERROR:
            trace.info(textError);
            readErrorRoute_NewTrip(message, client);
            break;
        default:
            trace.info(textUnknown, auftragstyp);
            break;
        }
    }
}

void CSNCNavRoute_NewTrip::requestRoute_NewTrip(const CHBMessageAddress &client, const CNavTripStations &stations, const int &flags,
                                                const CNavTripDescription &description)
{
    CHBTrace trace(&traceRequestNewTrip);
    m_handle = 0;
    m_client = client;
    m_stations = stations;
    m_flags = flags;
    m_description = description;
    if (m_description.length() > 0)
        m_statFlag = 0;
    else
        m_statFlag = 1;
    m_auftragsnummer = CSNCNavRouteImpl::nextAuftragsnummer();
    trace.info(textRequest, m_auftragsnummer, m_statFlag, m_stations.count());
    writeRoute_NewTrip();
}
