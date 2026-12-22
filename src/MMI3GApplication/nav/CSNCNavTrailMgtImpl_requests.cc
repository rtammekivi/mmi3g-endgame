/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c */
#include "CSNCNavTrailMgtImpl.h"

extern const CHBTraceInfo traceForwardRequest __asm__("d_09a76ac8");
extern const CHBTraceInfo traceStoreDataInRingspeicher __asm__("d_09a76ad4");
extern const CHBTraceInfo traceRequestWPRecording __asm__("d_09a76aec");
extern const char textProgrammingError[] __asm__("s_09416848");
extern const char textFile[] __asm__("s_09416830");
extern const char textFull[] __asm__("s_094169e4");
extern const char textRecording[] __asm__("s_09416a10");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum {
    ACR_WP_RECORDING = 4100
};

enum {
    REQUEST_RECORDING = 0x80000000
};

enum { ERROR_BUSY = 6 };

int CSNCNavTrailMgtImpl::storeDataInRingspeicher(const void *data, unsigned size)
{
    int isStored = 0;
    if (trailRingSpeicher.isInitAndStoreIsOk(0)) {
        CHBTrace trace(&traceStoreDataInRingspeicher);
        if (trailRingSpeicher.storeData(data, size)) {
            trace.info(textProgrammingError);
            hbAssertFailed(222, textFile);
        } else {
            isStored = 1;
        }
    }
    return isStored;
}

void CSNCNavTrailMgtImpl::forwardRequest(const CHBMessageAddress &client, int auftragsnummer, const void *message, unsigned size,
                                         unsigned request, const CHBString &name)
{
    CHBTrace trace(&traceForwardRequest);
    if (name.size() != -1) {
        if (storeDataInRingspeicher(message, size)) {
            SNavOrder order(auftragsnummer, client);
            m_auftragVector.append(order);
        } else {
            trace.info(textFull, name.c_str());
            reportError(client, request, ERROR_BUSY, 1);
        }
    }
}

void CSNCNavTrailMgtImpl::requestRecording(const CHBMessageAddress &client, const int &state)
{
    CHBTrace trace(&traceRequestWPRecording);
    STrailRequest message;
    int auftragsnummer = trailRingSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_WP_RECORDING;
    message.m_client = client.m_address;
    message.m_recording.m_state = state;
    unsigned size = messageSize(&message, message.m_recording);
    CHBString name(textRecording);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_RECORDING, name);
}
