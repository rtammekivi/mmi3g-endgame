/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN11CSmsAddressC1Ev=0x08f7cf3c _ZN11CSmsAddressD1Ev=0x08f7cf68 memcpy=0x08049910 _ZN13CSmsTimeStampC1Ev=0x08f7774c _ZN13CSmsTimeStampD1Ev=0x08f77780 */
#include "CSmsPdu.h"

int CSmsDeliverPdu::reset()
{
    m_noMoreMessages = 0;
    m_statusReportIndication = 0;
    m_replyPath = 0;
    m_originator = CSmsAddress();
    m_time = CSmsTimeStamp();
    return clearText();
}

int CSmsDeliverPdu::setStorage(const unsigned &storage)
{
    if (storage > 1)
        return SmsWrongStorage;
    m_pdu->m_storage = storage;
    return SmsOk;
}

int CSmsDeliverPdu::decode(unsigned char octet, unsigned size, const unsigned char *data)
{
    if (!data)
        return SmsMalformed;
    unsigned used = m_originator.decode(size, data);
    if (used + 2 > size)
        return SmsMalformed;
    m_pdu->m_protocolId = data[used++];
    unsigned char coding = data[used++];
    used += m_time.decode(size - used, data + used);
    int result = SmsMalformed;
    if (used + 1 <= size) {
        m_noMoreMessages = (octet >> 2) & 1;
        m_statusReportIndication = (octet >> 5) & 1;
        m_replyPath = (octet & 0x80) != 0;
        unsigned char count = data[used++];
        used += m_pdu->decodeHeader(size - used, data + used);
        result = m_pdu->decodeUserData(coding, count, size - used, data + used);
    }
    return result;
}

int CSmsDeliverPdu::encode(CHBString &hex)
{
    unsigned char octets[140];
    CHBString piece;
    smsOctetsToHex(m_pdu->m_serviceCentre.encodeServiceCentre(sizeof octets, octets), octets, piece);
    hex = piece;
    unsigned char first = 0;
    if (m_noMoreMessages)
        first = 4;
    if (m_statusReportIndication)
        first |= 0x20;
    if (m_pdu->m_hasHeader)
        first |= 0x40;
    if (m_replyPath)
        first |= 0x80;
    smsOctetsToHex(1, &first, piece);
    hex.append(piece);
    smsOctetsToHex(m_originator.encode(sizeof octets, octets), octets, piece);
    hex.append(piece);
    smsOctetsToHex(1, &m_pdu->m_protocolId, piece);
    hex.append(piece);
    unsigned char coding;
    dataCoding(coding);
    smsOctetsToHex(1, &coding, piece);
    hex.append(piece);
    smsOctetsToHex(m_time.encode(sizeof octets, octets), octets, piece);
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
