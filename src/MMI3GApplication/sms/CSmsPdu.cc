/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN11CSmsAddressC1Ev=0x08f7cf3c _ZN14CSmsDeliverPduC1EP7CSmsPdu=0x08f7a2e4 _ZN13CSmsSubmitPduC1EP7CSmsPdu=0x08f79c48 _ZN19CSmsStatusReportPduC1EP7CSmsPdu=0x08f79558 _ZN7CSmsPduC1EP15CSmsPduSettings=0x08f77a7c _ZTV11CSmsAddress=0x09935580 _ZTV7CSmsPdu=0x09934d54 memcpy=0x08049910 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#define CHBSTRING_UNSIGNED_AT
#include "CSmsPdu.h"

static inline bool isEqual(const unsigned &a, const unsigned &b)
{
    return a == b;
}

void *smsFill(void *target, int value, unsigned size) __asm__("FUN_0804b7cc");

CSmsPdu::CSmsPdu(CSmsPduSettings *settings)
    : m_settings(settings), m_deliver(self()), m_submit(self()), m_statusReport(self()), m_message(&m_submit),
      m_storage(2), m_status(0), m_serviceCentre(settings->serviceCentre()), m_hasHeader(0),
      m_protocolId(settings->protocolId()), m_headerLength(0)
{
    smsFill(m_header, 0, sizeof m_header);
    m_state = 0;
}

int CSmsPdu::reset(int type)
{
    int result;
    m_status = 0;
    m_serviceCentre = m_settings->serviceCentre();
    m_hasHeader = 0;
    m_protocolId = m_settings->protocolId();
    m_headerLength = 0;
    switch (type) {
    case Deliver:
        m_message = &m_deliver;
        m_storage = 0;
        result = m_message->reset();
        break;
    case Submit:
        m_message = &m_submit;
        m_storage = 2;
        result = m_message->reset();
        break;
    default:
        result = SmsUnsupported;
        break;
    }
    return result;
}

int CSmsPdu::setType(unsigned storage, CSmsMessageType type)
{
    int result = SmsMalformed;
    switch (type) {
    case Deliver:
        if (storage <= 1) {
            m_message = &m_deliver;
            result = m_message->setStorage(storage);
        }
        break;
    case DeliverReport:
        result = SmsUnsupported;
        break;
    case StatusReport:
        if (storage <= 1) {
            m_message = &m_statusReport;
            result = m_message->setStorage(storage);
        }
        break;
    case Command:
        result = SmsUnsupported;
        break;
    case Submit:
        if (storage >= 2 && storage <= 3) {
            m_message = &m_submit;
            result = m_message->setStorage(storage);
        }
        break;
    case SubmitReport:
        result = SmsUnsupported;
        break;
    }
    return result;
}

int CSmsPdu::setServiceCentre(const CSmsAddress &address)
{
    m_serviceCentre = address;
    return SmsOk;
}

int CSmsPdu::serviceCentre(CSmsAddress &address)
{
    address = m_serviceCentre;
    return SmsOk;
}

int CSmsPdu::encodeHeader(CHBString &hex)
{
    int result = SmsNotPresent;
    CHBString piece;
    hex.truncate(0);
    if (m_hasHeader) {
        smsOctetsToHex(1, &m_headerLength, piece);
        hex.append(piece);
        smsOctetsToHex(m_headerLength, m_header, piece);
        hex.append(piece);
        result = SmsOk;
    }
    return result;
}

unsigned char *CSmsPdu::addElement(unsigned char id, unsigned length)
{
    unsigned char *element = 0;
    m_hasHeader = 1;
    unsigned needed = length + 2;
    if (needed + m_headerLength <= sizeof m_header) {
        element = &m_header[m_headerLength];
        element[1] = length;
        element[0] = id;
        m_headerLength += length + 2;
    }
    return element;
}

int CSmsPdu::setConcatHeader(const CSmsConcatHeader8 &header)
{
    int result = SmsNoSpace;
    unsigned char *element = findElement(0, 1);
    if (!element)
        element = addElement(0, 3);
    if (element) {
        element += 2;
        *element++ = header.m_reference;
        *element++ = header.m_partCount;
        *element = header.m_part;
        result = SmsOk;
    }
    return result;
}

int CSmsPdu::concatHeader(CSmsConcatHeader8 &header)
{
    int result = SmsNotPresent;
    const unsigned char *element = findElement(0, 1);
    if (element) {
        element += 2;
        header.m_reference = *element++;
        header.m_partCount = *element++;
        header.m_part = *element;
        result = SmsOk;
    }
    return result;
}

int CSmsPdu::setConcatHeader(const CSmsConcatHeader16 &header)
{
    int result = SmsNoSpace;
    unsigned char *element = findElement(8, 1);
    if (!element)
        element = addElement(8, 4);
    if (element) {
        element += 2;
        *element++ = header.m_reference >> 8;
        *element++ = header.m_reference;
        *element++ = header.m_partCount;
        *element = header.m_part;
        result = SmsOk;
    }
    return result;
}

int CSmsPdu::concatHeader(CSmsConcatHeader16 &header)
{
    int result = SmsNotPresent;
    const unsigned char *element = findElement(8, 1);
    if (element) {
        element += 2;
        unsigned char low = *++element;
        unsigned char high = *--element;
        header.m_reference = (high << 8) | low;
        element += 2;
        header.m_partCount = *element++;
        header.m_part = *element;
        result = SmsOk;
    }
    return result;
}

int CSmsPdu::ports(CSmsPorts8 &ports)
{
    int result = SmsNotPresent;
    const unsigned char *element = findElement(4, 1);
    if (element) {
        element += 2;
        ports.m_destination = *element++;
        ports.m_originator = *element;
        result = SmsOk;
    }
    return result;
}

int CSmsPdu::ports(CSmsPorts16 &ports)
{
    int result = SmsNotPresent;
    const unsigned char *element = findElement(5, 1);
    if (element) {
        element += 2;
        unsigned char low = *++element;
        unsigned char high = *--element;
        ports.m_destination = (high << 8) | low;
        element += 2;
        unsigned char originatorLow = *++element;
        element--;
        ports.m_originator = (*element << 8) | originatorLow;
        result = SmsOk;
    }
    return result;
}

int CSmsPdu::decode(const int storage, const CHBString &hex)
{
    unsigned size = (unsigned)hex.length() >> 1;
    unsigned char *octets = new unsigned char[size];
    unsigned count = smsHexToOctets(size, octets, hex);
    int result = SmsMalformed;
    if (isEqual(count, size)) {
        unsigned offset = m_serviceCentre.decodeServiceCentre(size, octets);
        unsigned used = offset + 1;
        if (used <= size) {
            unsigned char first = octets[offset];
            m_hasHeader = first >> 6 & 1;
            result = CSmsPdu::setType(storage, smsMessageType(storage, first));
            if (!result)
                result = m_message->decode(first, count - used, octets + used);
        }
    }
    delete[] octets;
    return result;
}
