/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 */
#include "CSNCNavTrailMgtImpl.h"

extern const CHBTraceInfo traceReadWPError __asm__("d_09a76a98");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76abc");
extern const char textError[] __asm__("s_09416888");
extern const char textErrorRecording[] __asm__("s_094168c4");
extern const char textErrorTrailstore[] __asm__("s_094168ec");
extern const char textVectorError[] __asm__("s_09416914");
extern const char textRecordingResult[] __asm__("s_09416950");
extern const char textTrailstoreResult[] __asm__("s_09416970");
extern const char textUnknown[] __asm__("s_09416994");

enum {
    ACR_ERROR = -1,
    ACR_WP_RECORDING = 4100,
    ACR_WP_RECORDING_RESULT = 4101,
    ACR_WP_TRAILSTORE = 4102,
    ACR_WP_TRAILSTORE_RESULT = 4103
};

enum {
    REQUEST_RECORDING = 0x80000000,
    REQUEST_TRAILSTORE = 0x80000001
};

enum { ERROR_NAVCORE = 32 };

void CSNCNavTrailMgtImpl::readWPError(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceReadWPError);
    const SNavCoreError *error = (const SNavCoreError *)message;
    trace.info(textError, error->m_failedTyp, error->m_auftragsnummer, error->m_text);
    int code = ERROR_NAVCORE;
    int detail = error->m_error;
    int request;
    int isKnown = 1;
    switch (error->m_failedTyp) {
    case ACR_WP_RECORDING:
    case ACR_WP_RECORDING_RESULT:
        trace.info(textErrorRecording);
        request = REQUEST_RECORDING;
        break;
    case ACR_WP_TRAILSTORE:
    case ACR_WP_TRAILSTORE_RESULT:
        trace.info(textErrorTrailstore);
        request = REQUEST_TRAILSTORE;
        break;
    default:
        isKnown = 0;
        break;
    }
    if (isKnown) {
        unsigned failedRequest = request;
        sendError(client, failedRequest, code, detail);
    }
}

void CSNCNavTrailMgtImpl::readRing()
{
    int size = 0;
    const SNavCoreMessage *message = trailRingSpeicher.peekData(&size, 0);
    if (trailRingSpeicher.isReadOk() && message) {
        CHBTrace trace(&traceReadRingSpeicher);
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer)) {
            trace.info(textVectorError, auftragsnummer, auftragstyp);
            return;
        }
        switch (auftragstyp) {
        case ACR_WP_RECORDING_RESULT:
            trace.info(textRecordingResult);
            readWPRecording(message, client);
            break;
        case ACR_WP_TRAILSTORE_RESULT:
            trace.info(textTrailstoreResult);
            readWPTrailStore(message, client);
            break;
        case ACR_ERROR:
            readWPError(message, client);
            break;
        default:
            trace.info(textUnknown, auftragstyp, auftragsnummer);
            break;
        }
    }
}
