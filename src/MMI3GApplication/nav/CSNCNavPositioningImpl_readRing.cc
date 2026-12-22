/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN23CNavPositionDescriptionC1Ev=0x08e3a9fc _ZN23CNavPositionDescriptionD1Ev=0x08e3aab0 */
#include "CSNCNavPositioningImpl.h"

extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a765c0");
extern const CHBTraceInfo traceCheckRingSpeicher __asm__("d_09a765cc");
extern const CHBTraceInfo traceReadMMIRingSpeicher __asm__("d_09a76590");
extern const char textGpsRawdata[] __asm__("s_09411b54");
extern const char textSensorStatus[] __asm__("s_09411b74");
extern const char textLocRawdata[] __asm__("s_09411b98");
extern const char textPosition[] __asm__("s_09411bb8");
extern const char textLogmeter[] __asm__("s_09411bd8");
extern const char textAttributes[] __asm__("s_09411bf8");
extern const char textDisplay[] __asm__("s_09411c24");
extern const char textFrequency[] __asm__("s_09411c48");
extern const char textUnknown[] __asm__("s_09411c78");
extern const char textPeekError[] __asm__("s_09411ccc");
extern const char textFound[] __asm__("s_09411d00");
extern const char textNothing[] __asm__("s_09411d50");
extern const char textVectorError[] __asm__("s_09411d84");
extern const char textDescription[] __asm__("s_09411db8");
extern const char textError[] __asm__("s_09411de4");
extern const char textUnknownMMI[] __asm__("s_09411e00");
extern const char textProgrammingError[] __asm__("s_09411e54");

enum {
    ACR_ERROR = -1,
    ACR_GPS_RAWDATARESULT = 701,
    ACR_POS_SENSORSTATUSRESULT = 801,
    ACR_POS_POSITIONRESULT = 803,
    ACR_POS_POSITIONDESCRIPTIONRESULT = 805,
    ACR_LOC_RAWDATARESULT = 808,
    ACR_POS_LOGMETERRESULT = 809,
    ACR_POS_POSITIONATTRIBUTESRESULT = 810,
    ACR_POS_CARPOSDISPLAYRESULT = 812,
    ACR_POS_CARPOSDISPLAYFREQUENCYRESULT = 814
};

enum { MAX_MESSAGES = 8 };

void CSNCNavPositioningImpl::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = posRingSpeicher.peekData(&size, 0);
    if (posRingSpeicher.isReadOk() && message) {
        int auftragstyp = message->m_auftragstyp;
        switch (auftragstyp) {
        case ACR_GPS_RAWDATARESULT:
            trace.info(textGpsRawdata);
            readGpsRawdata(message);
            break;
        case ACR_POS_SENSORSTATUSRESULT:
            trace.info(textSensorStatus);
            readSensorStatus(message);
            break;
        case ACR_LOC_RAWDATARESULT:
            trace.info(textLocRawdata);
            readLocRawdata(message);
            break;
        case ACR_POS_POSITIONRESULT:
            trace.info(textPosition);
            readPosition(message);
            break;
        case ACR_POS_LOGMETERRESULT:
            trace.info(textLogmeter);
            readLogmeter(message);
            break;
        case ACR_POS_POSITIONATTRIBUTESRESULT:
            trace.info(textAttributes);
            readPositionAttributes(message);
            break;
        case ACR_POS_CARPOSDISPLAYRESULT:
            trace.info(textDisplay);
            readCarPosDisplay(message);
            break;
        case ACR_POS_CARPOSDISPLAYFREQUENCYRESULT:
            trace.info(textFrequency);
            readCarPosDisplayFrequency(message);
            break;
        default:
            trace.info(textUnknown, auftragstyp, message->m_auftragsnummer);
            break;
        }
        posRingSpeicher.readDone();
    }
}

void CSNCNavPositioningImpl::checkRingSpeicher()
{
    CHBTrace trace(&traceCheckRingSpeicher);
    int count = 0;
    bool isOk = true;
    while (posRingSpeicher.isReadOk() && isOk && count < MAX_MESSAGES) {
        SNavCoreMessage message;
        int length = 0;
        if (posRingSpeicher.peek(&message, sizeof(message), &length)) {
            trace.info(textPeekError);
            isOk = false;
        } else {
            int auftragstyp = message.m_auftragstyp;
            trace.info(textFound, auftragstyp, message.m_auftragsnummer);
            switch (auftragstyp) {
            case ACR_GPS_RAWDATARESULT:
            case ACR_POS_SENSORSTATUSRESULT:
            case ACR_LOC_RAWDATARESULT:
            case ACR_POS_POSITIONRESULT:
            case ACR_POS_LOGMETERRESULT:
            case ACR_POS_POSITIONATTRIBUTESRESULT:
            case ACR_POS_CARPOSDISPLAYRESULT:
            case ACR_POS_CARPOSDISPLAYFREQUENCYRESULT:
                readRing();
                break;
            default:
                trace.info(textNothing);
                isOk = false;
                posRingSpeicher.readDone();
                break;
            }
        }
        ++count;
    }
}

void CSNCNavPositioningImpl::readMMIRingSpeicher()
{
    CHBTrace trace(&traceReadMMIRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = posRingSpeicherMMI.peekData(&size, 0);
    if (posRingSpeicherMMI.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer)) {
            if (auftragstyp != ACR_ERROR)
                trace.info(textVectorError, auftragsnummer, auftragstyp);
            return;
        }
        switch (auftragstyp) {
        case ACR_POS_POSITIONDESCRIPTIONRESULT:
            trace.info(textDescription);
            readPositionDescription(message, client);
            break;
        case ACR_ERROR: {
            const SPosErrorResult *result = (const SPosErrorResult *)message;
            trace.info(textError, result->m_text, auftragsnummer, result->m_error);
            CNavPositionDescription description;
            positionDescriptionResult(client, description);
            break;
        }
        default:
            trace.info(textUnknownMMI, auftragstyp, auftragsnummer);
            break;
        }
    } else {
        trace.info(textProgrammingError, message);
    }
}
