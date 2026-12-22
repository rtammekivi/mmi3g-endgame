/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN11CSmsAddressC1Ev=0x08f7cf3c _ZN11CSmsAddressD1Ev=0x08f7cf68 memcpy=0x08049910 _ZN12CSmsValidityD1Ev=0x08f775c8 _ZN11CSmsTextPduC2EP7CSmsPdu=0x08f7b40c _ZN13CSmsSubmitPduC1EP7CSmsPdu=0x08f79c48 _ZTV13CSmsSubmitPdu=0x09934fc8 */
#include "CSmsPdu.h"

extern unsigned char nextReference __asm__("d_09a5c4bc");

CSmsSubmitPdu::CSmsSubmitPdu(CSmsPdu *pdu)
    : CSmsTextPdu(pdu), m_rejectDuplicates(0), m_statusReportRequest(pdu->m_settings->statusReportRequested()),
      m_replyPath(0), m_reference(0), m_validity(pdu->m_settings->validity())
{
}

int CSmsSubmitPdu::reset()
{
    m_rejectDuplicates = 0;
    m_statusReportRequest = m_pdu->m_settings->statusReportRequested();
    m_replyPath = 0;
    m_reference = 0;
    m_destination = CSmsAddress();
    m_validity = m_pdu->m_settings->validity();
    return clearText();
}

int CSmsSubmitPdu::setStorage(const unsigned &storage)
{
    if (storage < 2 || storage > 3)
        return SmsWrongStorage;
    m_pdu->m_storage = storage;
    return SmsOk;
}

int CSmsSubmitPdu::decode(unsigned char octet, unsigned size, const unsigned char *data)
{
    if (!data)
        return SmsMalformed;
    if (!size)
        return SmsMalformed;
    m_reference = data[0];
    unsigned used = m_destination.decode(size - 1, data + 1) + 1;
    if (used + 2 > size)
        return SmsMalformed;
    m_pdu->m_protocolId = data[used++];
    unsigned char coding = data[used++];
    m_rejectDuplicates = (octet >> 2) & 1;
    m_statusReportRequest = (octet >> 5) & 1;
    m_replyPath = (octet & 0x80) != 0;
    CSmsValidity::Format format;
    switch (octet & 0x18) {
    case 0x10:
        format = CSmsValidity::Relative;
        break;
    case 8:
        format = CSmsValidity::Enhanced;
        break;
    case 0x18:
        format = CSmsValidity::Absolute;
        break;
    default:
        format = CSmsValidity::NotPresent;
        break;
    }
    used += m_validity.decode(format, size - used, data + used);
    int result = SmsMalformed;
    if (used + 1 <= size) {
        unsigned char count = data[used++];
        used += m_pdu->decodeHeader(size - used, data + used);
        result = m_pdu->decodeUserData(coding, count, size - used, data + used);
    }
    return result;
}

int CSmsSubmitPdu::encode(CHBString &hex)
{
    unsigned char octets[140];
    CHBString piece;
    smsOctetsToHex(m_pdu->m_serviceCentre.encodeServiceCentre(sizeof octets, octets), octets, piece);
    hex = piece;
    unsigned char first = 1;
    if (m_rejectDuplicates)
        first = 5;
    switch (m_validity.format()) {
    case CSmsValidity::Relative:
        first |= 0x10;
        break;
    case CSmsValidity::Enhanced:
        first |= 8;
        break;
    case CSmsValidity::Absolute:
        first |= 0x18;
        break;
    }
    if (m_statusReportRequest)
        first |= 0x20;
    if (m_pdu->m_hasHeader)
        first |= 0x40;
    if (m_replyPath)
        first |= 0x80;
    smsOctetsToHex(1, &first, piece);
    hex.append(piece);
    smsOctetsToHex(1, &m_reference, piece);
    hex.append(piece);
    smsOctetsToHex(m_destination.encode(sizeof octets, octets), octets, piece);
    hex.append(piece);
    smsOctetsToHex(1, &m_pdu->m_protocolId, piece);
    hex.append(piece);
    unsigned char coding;
    dataCoding(coding);
    smsOctetsToHex(1, &coding, piece);
    hex.append(piece);
    smsOctetsToHex(m_validity.encode(sizeof octets, octets), octets, piece);
    hex.append(piece);
    unsigned char length;
    userDataLength(length);
    smsOctetsToHex(1, &length, piece);
    hex.append(piece);
    m_pdu->encodeHeader(piece);
    hex.append(piece);
    int result = m_pdu->encodeUserData(piece);
    hex.append(piece);
    return result;
}

int CSmsSubmitPdu::prepare()
{
    if (m_destination.length() == 0)
        return SmsNoAddress;
    m_reference = nextReference++;
    return SmsOk;
}
