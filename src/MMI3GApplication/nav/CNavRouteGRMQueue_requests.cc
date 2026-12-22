/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c _ZN11CNavTrailIdC1ERKS_=0x08e59574 _ZN11CNavTrailIdD1Ev=0x08e59598 */
#include "CNavDataQueue.h"
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceStoreDataInRingspeicher __asm__("d_09a767a0");
extern const CHBTraceInfo traceForwardRequest __asm__("d_09a76794");
extern const CHBTraceInfo traceVisibility __asm__("d_09a767ac");
extern const CHBTraceInfo traceDelete __asm__("d_09a76770");
extern const char textProgrammingError[] __asm__("s_094133a8");
extern const char textFile[] __asm__("s_09413390");
extern const char textFull[] __asm__("s_0941352c");
extern const char textVisibility[] __asm__("s_09413548");
extern const char textStored[] __asm__("s_09413558");

void *copyNavData(void *target, const void *source, int size) __asm__("FUN_08defb3c");

enum {
    ACR_GDT_DELETE = 3732,
    ACR_GDT_VISIBILITY = 3734
};

enum {
    REQUEST_GDT_DELETE = 0x8000000d,
    REQUEST_GDT_VISIBILITY = 0x80000011
};

enum {
    ERROR_BUSY = 6,
    ERROR_NOT_STORED = 64
};

int CNavRouteGRMQueue::storeDataInRingspeicher(const void *data, unsigned size)
{
    int isStored = 0;
    if (routeRingSpeicherTrip.isInitAndStoreIsOk(0)) {
        if (routeRingSpeicherTrip.storeData(data, size)) {
            CHBTrace trace(&traceStoreDataInRingspeicher);
            trace.info(textProgrammingError);
            hbAssertFailed(162, textFile);
        } else {
            isStored = 1;
        }
    }
    return isStored;
}

void CNavRouteGRMQueue::forwardRequest(const CHBMessageAddress &client, int auftragsnummer, const void *message, unsigned size,
                                       unsigned request, const CHBString &name)
{
    if (name.size() != -1) {
        if (storeDataInRingspeicher(message, size)) {
            SNavOrder order(auftragsnummer, client);
            m_impl->appendOrder(order);
        } else {
            CHBTrace trace(&traceForwardRequest);
            trace.info(textFull, name.c_str());
            m_impl->reportError(client, request, ERROR_BUSY, 1);
        }
    }
}

void CNavRouteGRMQueue::requestGDT_Visibility(const CHBMessageAddress &client, const CNavTrailId &id, const int &isVisible)
{
    CHBTrace trace(&traceVisibility);
    SRouteQueueRequest message;
    int auftragsnummer = CSNCNavRouteImpl::nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_GDT_VISIBILITY;
    message.m_address = client.m_address;
    message.m_sequence = client.m_sequence;
    CNavTrailId trailId(id);
    trailId.convert(&message.m_visibility.m_id);
    message.m_visibility.m_isVisible = isVisible;
    unsigned size = messageSize(&message, message.m_visibility);
    CHBString name(textVisibility);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_GDT_VISIBILITY, name);
}

void CNavRouteGRMQueue::requestGDT_Delete(const CHBMessageAddress &client, const CNavDataBuffer &data)
{
    CHBTrace trace(&traceDelete);
    SRouteQueueRequest unused;
    int auftragsnummer = CSNCNavRouteImpl::nextAuftragsnummer();
    unsigned length = data.remaining();
    unsigned size = length + 20;
    SRouteDataRequest *message = (SRouteDataRequest *)toGRMQueue()->reserve(size);
    int isReserved = 0;
    if (message) {
        message->m_auftragsnummer = auftragsnummer;
        message->m_auftragstyp = ACR_GDT_DELETE;
        message->m_address = client.m_address;
        message->m_sequence = client.m_sequence;
        message->m_size = length;
        if (length)
            copyNavData(message->m_data, data.data(), length);
        isReserved = 1;
    } else {
        const unsigned request = REQUEST_GDT_DELETE;
        const int code = ERROR_NOT_STORED;
        const int detail = 0;
        m_impl->sendError(client, request, code, detail);
    }
    if (isReserved) {
        toGRMQueue()->commit(size);
        trace.info(textStored, auftragsnummer);
        SNavOrder order(auftragsnummer, client);
        m_impl->appendOrder(order);
    }
}
