/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c */
#include "CSNCNavRouteGuidanceImpl.h"

extern const CHBTraceInfo traceDistanceTime __asm__("d_09a76880");
extern const char textStoreError[] __asm__("s_094147b0");
extern const char textStored[] __asm__("s_094147e8");

enum { ACR_DTI_DISTANCETIMETODESTINATION = 224 };

enum {
    REQUEST_NEXT_DESTINATION = 0x80000000,
    REQUEST_FINAL_DESTINATION = 0x80000001,
    REQUEST_DESTINATION = 0x80000002,
    REQUEST_NEXT_DESTINATION_EX = 0x80000004
};

enum {
    ERROR_NOT_STORED = 64,
    ERROR_UNKNOWN_HANDLE = 65
};

void CSNCNavRouteGuidanceImpl::requestDTI_DistanceTimeToNextDestinationEx(const CHBMessageAddress &client,
                                                                          const unsigned short &handle)
{
    if (m_dti.m_nextHandle == handle)
        distanceTimeToNextDestinationExResult(client, handle, m_dti.m_nextEx);
    else
        reportError(client, REQUEST_NEXT_DESTINATION_EX, ERROR_UNKNOWN_HANDLE, 0);
}

void CSNCNavRouteGuidanceImpl::requestDTI_DistanceTimeToNextDestination(const CHBMessageAddress &client,
                                                                        const unsigned short &handle)
{
    if (m_dti.m_nextHandle == handle)
        distanceTimeToNextDestinationResult(client, handle, m_dti.m_next);
    else
        reportError(client, REQUEST_NEXT_DESTINATION, ERROR_UNKNOWN_HANDLE, 0);
}

void CSNCNavRouteGuidanceImpl::requestDTI_DistanceTimeToFinalDestination(const CHBMessageAddress &client,
                                                                         const unsigned short &handle)
{
    if (m_dti.m_finalHandle == handle)
        distanceTimeToFinalDestinationResult(client, handle, m_dti.m_final);
    else
        reportError(client, REQUEST_FINAL_DESTINATION, ERROR_UNKNOWN_HANDLE, 0);
}

void CSNCNavRouteGuidanceImpl::requestDTI_DistanceTimeToDestination(const CHBMessageAddress &client, const unsigned short &handle,
                                                                    const unsigned char &kind)
{
    CHBTrace trace(&traceDistanceTime);
    SDistanceTimeRequest message;
    int auftragsnummer = guidanceDTIRingSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_DTI_DISTANCETIMETODESTINATION;
    message.m_request.m_address = client.m_address;
    message.m_request.m_handle = handle;
    message.m_request.m_kind = kind;
    if (guidanceDTIRingSpeicher.storeData(&message, messageSize(&message, message.m_request))) {
        trace.info(textStoreError);
        const unsigned request = REQUEST_DESTINATION;
        const int code = ERROR_NOT_STORED;
        const int detail = 0;
        sendError(client, request, code, detail);
    } else {
        trace.info(textStored, auftragsnummer);
        SNavOrder order(auftragsnummer, client);
        m_auftragVector.append(order);
    }
}
