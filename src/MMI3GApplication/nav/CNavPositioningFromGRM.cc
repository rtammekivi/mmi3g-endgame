/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 */
#include "CSNCNavPositioningImpl.h"

extern const CHBTraceInfo traceVicinityDescription __asm__("d_09a76608");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76614");
extern const char textFile[] __asm__("s_09412240");
extern const char textVicinityError[] __asm__("s_0941227c");
extern const char textVectorError[] __asm__("s_094122a0");
extern const char textVicinity[] __asm__("s_094122d0");
extern const char textError[] __asm__("s_094122f8");

enum {
    ACR_ERROR = -1,
    ACR_POS_VICINITYDESCRIPTIONRESULT = 807
};

enum { REQUEST_VICINITY_DESCRIPTION = 0x80000003 };

enum { ERROR_FROM_NAVCORE = 32 };

void CNavPositioningFromGRM::readVicinityDescription(const SNavCoreMessage *message, const CHBMessageAddress &order)
{
    CHBTrace trace(&traceVicinityDescription);
    const SPosVicinityResult *result = (const SPosVicinityResult *)message;
    CHBMessageAddress client;
    client.m_address = result->m_address;
    client.m_sequence = result->m_sequence;
    if (client.m_address != order.m_address)
        hbAssertFailed(121, textFile);
    int isFailed = 1;
    if (!result->m_error) {
        int size = (unsigned short)result->m_size;
        if (size > 0) {
            CNavDataBuffer data(size);
            if (data.store(result->m_data, size)) {
                m_impl->vicinityDescriptionResult(client, data);
                isFailed = 0;
            }
        }
    }
    if (isFailed) {
        const unsigned request = REQUEST_VICINITY_DESCRIPTION;
        const int code = ERROR_FROM_NAVCORE;
        const int detail = (unsigned char)result->m_error;
        trace.info(textVicinityError, result->m_error);
        m_impl->sendError(client, request, code, detail);
    }
}

void CNavPositioningFromGRM::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = posRingSpeicherGRM.peekData(&size, 0);
    if (posRingSpeicherGRM.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer) {
            if (!m_impl->takeOrder(client, auftragsnummer)) {
                trace.info(textVectorError, auftragsnummer);
                return;
            }
            switch (auftragstyp) {
            case ACR_POS_VICINITYDESCRIPTIONRESULT:
                trace.info(textVicinity);
                readVicinityDescription(message, client);
                break;
            case ACR_ERROR:
                trace.info(textError);
                readError(message, client);
                break;
            }
        }
    }
}
