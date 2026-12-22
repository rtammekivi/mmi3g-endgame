/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CNavRouteFromGRMC1EP16CSNCNavRouteImpl=0x081ece34 _ZN13SRouteMessageC1ERKS_=0x081ed2c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN13CNavTripOrderC1Ei=0x08e34860 _ZN13CNavTripOrderD1Ev=0x08e34830 _ZN16CRouteRingReaderC2Ev=0x08e45ecc _ZN19CRouteEventReceiverC2Ev=0x081ecc7c _ZTV16CNavRouteFromGRM=0x09413a90 _ZN13SRouteMessageC1Ev=0x081ed7c0 _ZN13SRouteMessageD1Ev=0x081ed7f0 _ZN14CNavDataBufferC1ERKS_=0x081e65e8 __movstrSI12_i4=0x0804d180 */
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceReorder __asm__("d_09a76818");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09a76824");
extern const char textFile[] __asm__("s_09413b08");
extern const char textListSize[] __asm__("s_09413e7c");
extern const char textGetRouteSections[] __asm__("s_09413ec8");
extern const char textReorderTripDefinition[] __asm__("s_09413ef4");
extern const char textUnexpected[] __asm__("s_09413f24");

void sendRouteMessage(const SRouteMessage &message, unsigned short threadId) __asm__("FUN_081ed388");
int storeRouteMessage(const SRouteClient *client, int auftragstyp, const void *data, int size) __asm__("FUN_081ed3c8");

enum {
    ACR_RI_GETROUTESECTIONS_RESULT = 101,
    ACR_RP_REORDERTRIPDEFINITION = 106,
    ACR_RP_REORDERTRIPDEFINITION_RESULT = 107
};

enum {
    FUNC_REORDER_TRIP_DEFINITION = 3429,
    FUNC_GET_ROUTE_SECTIONS = 3952,
    MAX_MESSAGE_SIZE = 4024,
    SECTIONS_HEADER_SIZE = 3,
    REORDER_HEADER_SIZE = 8,
    MAX_TRIP_STATIONS = 64
};

CNavRouteFromGRM::CNavRouteFromGRM(CSNCNavRouteImpl *impl) : m_impl(impl)
{
    setNotification(0);
    traceStart();
    routeThreadId = hbThreadId();
}

void CNavRouteFromGRM::handleRouteSections(SRouteEvent *event)
{
    CNavDataBuffer &data = event->m_message.m_data;
    const CHBMessageAddress &client = event->m_message.m_client;
    unsigned short handle = 0;
    unsigned char isLast = 0;
    int size = data.size() - SECTIONS_HEADER_SIZE;
    if (size < 0) {
        size = 0;
    } else {
        data.rewind();
        data.readShort(&handle);
        data.readByte(&isLast);
    }
    const char *raw = data.data();
    if (size <= 0)
        hbAssertFailed(310, textFile);
    CNavDataBuffer sections(size);
    int isValid = size > 0 && raw;
    if (isValid)
        sections.store(raw + SECTIONS_HEADER_SIZE, size);
    m_impl->getRouteSectionsResult(client, handle, isLast, sections);
}

void CNavRouteFromGRM::handleReorderTripDefinition(SRouteEvent *event)
{
    CHBTrace trace(&traceReorder);
    const CHBMessageAddress &client = event->m_message.m_client;
    CNavDataBuffer &data = event->m_message.m_data;
    CNavTripOrder order(MAX_TRIP_STATIONS);
    int error = 0;
    int size = data.size();
    if (size >= REORDER_HEADER_SIZE) {
        data.rewind();
        data.readInt(&error);
        int count = 0;
        data.readCount(&count);
        if (count != (size - REORDER_HEADER_SIZE) / 2)
            trace.info(textListSize);
        for (int i = 0; i < count; ++i) {
            unsigned short id;
            data.readShort(&id);
            order.m_ids.append(id);
        }
    }
    m_impl->reorderTripDefinitionResult(client, error, order);
}

void CNavRouteFromGRM::processEvent(SRouteEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    int funcId = event->m_message.m_funcId;
    switch (funcId) {
    case FUNC_GET_ROUTE_SECTIONS:
        trace.info(textGetRouteSections);
        handleRouteSections(event);
        break;
    case FUNC_REORDER_TRIP_DEFINITION:
        trace.info(textReorderTripDefinition);
        handleReorderTripDefinition(event);
        break;
    default:
        trace.info(textUnexpected, funcId);
        break;
    }
}

SRouteMessage::SRouteMessage(const SRouteMessage &other)
    : m_funcId(other.m_funcId), m_client(other.m_client), m_data(other.m_data)
{
}

int storeRouteMessage(const SRouteClient *client, int auftragstyp, const void *data, int size)
{
    int isStored = 0;
    bool isInvalid = !client || !data;
    if (!isInvalid) {
        int length = size + 2;
        bool isTooLong = length > MAX_MESSAGE_SIZE || size < 0;
        if (!isTooLong) {
            int funcId;
            isStored = 1;
            funcId = FUNC_GET_ROUTE_SECTIONS;
            if (auftragstyp == ACR_RP_REORDERTRIPDEFINITION || auftragstyp == ACR_RP_REORDERTRIPDEFINITION_RESULT)
                funcId = FUNC_REORDER_TRIP_DEFINITION;
            else if (auftragstyp != ACR_RI_GETROUTESECTIONS_RESULT)
                isStored = 0;
            if ((unsigned)size > 0xffff)
                size = 0;
            if (isStored) {
                SRouteMessage message;
                message.m_funcId = funcId;
                message.m_client.m_address = client->m_address;
                message.m_client.m_sequence = client->m_sequence;
                message.m_data.assign(data, size);
                sendRouteMessage(message, routeThreadId);
            }
        }
    }
    return isStored;
}
