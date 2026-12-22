/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c */
#include "CSNCNavPositioningImpl.h"

extern const CHBTraceInfo traceFrequency __asm__("d_09a765d8");
extern const CHBTraceInfo traceVicinity __asm__("d_09a765e4");
extern const CHBTraceInfo traceDescription __asm__("d_09a765f0");
extern const char textFrequencyStored[] __asm__("s_09411a60");
extern const char textFrequencyError[] __asm__("s_09411aa4");
extern const char textVicinityError[] __asm__("s_09411e98");
extern const char textVicinityStored[] __asm__("s_09411ec8");
extern const char textDescriptionError[] __asm__("s_09411f08");
extern const char textDescriptionStored[] __asm__("s_09411f38");

enum {
    ACR_POS_POSITIONDESCRIPTION = 804,
    ACR_POS_VICINITYDESCRIPTION = 806,
    ACR_POS_CARPOSDISPLAYFREQUENCY = 813
};

enum { ERROR_NOT_AVAILABLE = 64 };

enum {
    REQUEST_POSITION_DESCRIPTION = 0x80000001,
    REQUEST_VICINITY_DESCRIPTION = 0x80000003,
    REQUEST_DISPLAY_FREQUENCY = 0xc0000007
};

void CSNCNavPositioningImpl::requestCarPosDisplayFrequency(const CHBMessageAddress &client, const int &frequency)
{
    CHBTrace trace(&traceFrequency);
    SPosFrequencyRequest message;
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = ACR_POS_CARPOSDISPLAYFREQUENCY;
    message.m_payload.m_address = 0;
    message.m_payload.m_sequence = 0;
    message.m_payload.m_frequency = frequency;
    bool isFailed = true;
    if (posRingSpeicher.storeData(&message, messageSize(&message, message.m_payload))) {
        trace.info(textFrequencyError);
    } else {
        trace.info(textFrequencyStored, 0);
        isFailed = false;
    }
    if (isFailed) {
        const int code = ERROR_NOT_AVAILABLE;
        const int detail = 0;
        const unsigned request = REQUEST_DISPLAY_FREQUENCY;
        sendError(client, request, code, detail);
    }
}

void CSNCNavPositioningImpl::requestVicinityDescription(const CHBMessageAddress &client, const CNavDataBuffer &data)
{
    CHBTrace trace(&traceVicinity);
    SPosVicinityRequest buffer;
    SPosVicinityRequest &message = buffer;
    int auftragsnummer = posRingSpeicherGRM.nextAuftragsnummer();
    int dataSize = (unsigned short)data.size();
    unsigned size = dataOffset(&message, message.m_data) + dataSize;
    bool isStored = false;
    if (size <= MAX_VICINITY_MESSAGE) {
        message.m_auftragsnummer = auftragsnummer;
        message.m_auftragstyp = ACR_POS_VICINITYDESCRIPTION;
        message.m_address = client.m_address;
        message.m_sequence = client.m_sequence;
        message.m_size = dataSize;
        copyNavData(message.m_data, data.data(), dataSize);
        if (posRingSpeicherGRM.storeData(&message, size)) {
            trace.info(textVicinityError);
        } else {
            trace.info(textVicinityStored, auftragsnummer);
            SNavOrder order(auftragsnummer, client);
            m_auftragVector.append(order);
            isStored = true;
        }
    }
    if (!isStored)
        {
        const int code = ERROR_NOT_AVAILABLE;
        const int detail = 0;
        const unsigned request = REQUEST_VICINITY_DESCRIPTION;
        sendError(client, request, code, detail);
        }
}

void CSNCNavPositioningImpl::requestPositionDescription(const CHBMessageAddress &client)
{
    CHBTrace trace(&traceDescription);
    SPosDescriptionRequest message;
    int auftragsnummer = posRingSpeicherMMI.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_POS_POSITIONDESCRIPTION;
    if (posRingSpeicherMMI.storeData(&message, 8)) {
        trace.info(textDescriptionError);
        {
        const int code = ERROR_NOT_AVAILABLE;
        const int detail = 0;
        const unsigned request = REQUEST_POSITION_DESCRIPTION;
        sendError(client, request, code, detail);
        }
    } else {
        trace.info(textDescriptionStored, auftragsnummer);
        SNavOrder order(auftragsnummer, client);
        m_auftragVector.append(order);
    }
}
