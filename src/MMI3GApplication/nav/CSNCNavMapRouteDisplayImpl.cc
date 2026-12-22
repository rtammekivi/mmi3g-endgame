/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN26CSNCNavMapRouteDisplayImplC1Ev=0x081e634c _ZTV26CSNCNavMapRouteDisplayImpl=0x094114b4 _ZN10CMrdObjectC2Ev=0x08075388 _ZN26CSNCNavMapRouteDisplayStubC2Ev=0x08e56088 _ZN14CMrdRingReaderC2Ev=0x08e45ecc _ZN17CMrdEventReceiverC2Ev=0x081e60f4 _ZN21CNavPositionConverterC1ERK11CNavMapArea=0x08e59574 _ZN21CNavPositionConverterD1Ev=0x08e59598 */
#include "CSNCNavMapRouteDisplayImpl.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09a76540");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76534");
extern const char textEventGetSegments[] __asm__("s_094115dc");
extern const char textEventSegmentChanged[] __asm__("s_09411604");
extern const char textEventUnexpected[] __asm__("s_0941162c");
extern const char textGetSegments[] __asm__("s_09411680");
extern const char textSegmentChanged[] __asm__("s_094116a4");
extern const char textUnknown[] __asm__("s_094116cc");

enum {
    ACR_MRD_GETSEGMENTS = 110,
    ACR_MRD_GETSEGMENTS_RESULT = 111,
    ACR_MRD_SEGMENTCHANGED_RESULT = 113
};

enum {
    FUNC_GET_SEGMENTS = 3962,
    FUNC_SEGMENT_CHANGED = 3964
};

enum { REQUEST_GET_SEGMENTS = 0x80000000 };

enum {
    ERROR_NOT_AVAILABLE = 64,
    MAX_SEGMENT_DATA = 0xffff
};

int storeSegments(const SMrdClient *client, const void *data, int size) __asm__("FUN_081e67c0");

CSNCNavMapRouteDisplayImpl::CSNCNavMapRouteDisplayImpl() : m_channel(mrdRingSpeicher.openRouteDisplayChannel())
{
    setNotification(0);
    registerMrdReceiver(this);
    mrdThreadId = hbThreadId();
    CNavDataBuffer data(4);
    data.writeCount(0);
    segmentChanged(data);
}

void CSNCNavMapRouteDisplayImpl::processEvent(const CMrdEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    unsigned short funcId = event.m_message.m_funcId;
    switch (funcId) {
    case FUNC_GET_SEGMENTS:
        trace.info(textEventGetSegments);
        processGetSegments(event);
        break;
    case FUNC_SEGMENT_CHANGED:
        trace.info(textEventSegmentChanged);
        processSegmentChanged(event);
        break;
    default:
        trace.info(textEventUnexpected, funcId);
        break;
    }
}

void CSNCNavMapRouteDisplayImpl::readSegmentChanged(const SNavCoreMessage *message)
{
    const SMrdSegmentChangedResult *result = (const SMrdSegmentChangedResult *)message;
    int size = result->m_size;
    if (size < 0)
        size = 0;
    else if (size > MAX_SEGMENT_DATA)
        size = MAX_SEGMENT_DATA;
    const char *segments = result->m_data;
    CNavDataBuffer data(size);
    if (data.assign(segments, size))
        segmentChanged(data);
}

void CSNCNavMapRouteDisplayImpl::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = mrdRingSpeicher.peekData(&size, 0);
    if (mrdRingSpeicher.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        switch (auftragstyp) {
        case ACR_MRD_GETSEGMENTS_RESULT:
            trace.info(textGetSegments);
            readGetSegments(message);
            break;
        case ACR_MRD_SEGMENTCHANGED_RESULT:
            trace.info(textSegmentChanged);
            readSegmentChanged(message);
            break;
        default:
            if (auftragsnummer)
                trace.info(textUnknown, auftragstyp, auftragsnummer);
            break;
        }
    }
}

void CSNCNavMapRouteDisplayImpl::requestGetSegments(const CHBMessageAddress &client, const CNavMapArea &first, const int &scale,
                                                    const int &level, const unsigned char &mode, const CNavSegmentTypeList &types,
                                                    const unsigned char &isDetailed, const CNavMapArea &second)
{
    int isStored = 0;
    SMrdRequest message;
    message.m_auftragsnummer = mrdRingSpeicher.nextAuftragsnummer();
    message.m_auftragstyp = ACR_MRD_GETSEGMENTS;
    SMrdSegmentsPayload &payload = message.m_segments;
    payload.m_callback = storeSegments;
    payload.m_client.m_address = client.m_address;
    payload.m_client.m_sequence = client.m_sequence;
    {
        CNavPositionConverter converter(first);
        converter.write(&payload.m_first);
    }
    payload.m_scale = scale;
    payload.m_level = level;
    payload.m_mode = mode;
    payload.m_isDetailed = isDetailed;
    int count = types.count();
    if (count > MAX_SEGMENT_TYPES)
        count = MAX_SEGMENT_TYPES;
    int i;
    for (i = 0; i < count; ++i)
        payload.m_types[i] = types[i];
    payload.m_typeCount = count;
    for (i = count; i < MAX_SEGMENT_TYPES; ++i)
        payload.m_types[i] = 0;
    {
        CNavPositionConverter converter(second);
        converter.write(&payload.m_second);
    }
    isStored = storeDataInRingspeicher(&message, messageSize(&message, payload));
    if (!isStored)
        reportError(client, REQUEST_GET_SEGMENTS, ERROR_NOT_AVAILABLE, 0);
}
