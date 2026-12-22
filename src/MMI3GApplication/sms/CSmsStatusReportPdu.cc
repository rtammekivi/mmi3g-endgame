/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN11CSmsAddressC1Ev=0x08f7cf3c _ZN11CSmsAddressD1Ev=0x08f7cf68 memcpy=0x08049910 _ZN13CSmsTimeStampC1Ev=0x08f7774c _ZN13CSmsTimeStampD1Ev=0x08f77780 _ZN14CSmsPduMessageC2EP7CSmsPdu=0x08f7a7fc _ZN19CSmsStatusReportPduC1EP7CSmsPdu=0x08f79558 _ZTV19CSmsStatusReportPdu=0x09934eec */
#include "CSmsPdu.h"

CSmsStatusReportPdu::CSmsStatusReportPdu(CSmsPdu *pdu)
    : CSmsPduMessage(pdu), m_statusReportQualifier(0), m_noMoreMessages(0), m_reference(0), m_status(0xff),
      m_parameterIndicator(0), m_dataCoding(0)
{
}

int CSmsStatusReportPdu::reset()
{
    m_statusReportQualifier = 0;
    m_noMoreMessages = 0;
    m_reference = 0;
    m_recipient = CSmsAddress();
    m_submitTime = CSmsTimeStamp();
    m_dischargeTime = CSmsTimeStamp();
    m_status = 0xff;
    m_parameterIndicator = 0;
    m_dataCoding = 0;
    return SmsOk;
}

int CSmsStatusReportPdu::setStorage(const unsigned &storage)
{
    if (storage > 1)
        return SmsWrongStorage;
    m_pdu->m_storage = storage;
    return SmsOk;
}

int CSmsStatusReportPdu::setDataCoding(const unsigned char &coding)
{
    m_dataCoding = coding;
    m_parameterIndicator |= 2;
    return SmsOk;
}

int CSmsStatusReportPdu::dataCoding(unsigned char &coding)
{
    if ((m_parameterIndicator >> 1) & 1) {
        coding = m_dataCoding;
        return SmsOk;
    }
    return SmsNotPresent;
}

int CSmsStatusReportPdu::protocolId(unsigned char &id)
{
    if (m_parameterIndicator & 1) {
        id = m_pdu->m_protocolId;
        return SmsOk;
    }
    return SmsNotPresent;
}

int CSmsStatusReportPdu::decode(unsigned char octet, unsigned size, const unsigned char *data)
{
    int result = SmsOk;
    if (!data) {
        result = SmsMalformed;
    } else if (!size) {
        result = SmsMalformed;
    } else {
        m_reference = data[0];
        m_statusReportQualifier = (octet >> 5) & 1;
        m_noMoreMessages = (octet >> 2) & 1;
        unsigned used = m_recipient.decode(size - 1, data + 1) + 1;
        if (used + 1 > size) {
            result = SmsMalformed;
        } else {
            used += m_submitTime.decode(size - used, data + used);
            if (used + 1 > size) {
                result = SmsMalformed;
            } else {
                used += m_dischargeTime.decode(size - used, data + used);
                if (used + 1 > size) {
                    result = SmsMalformed;
                } else {
                    m_status = data[used++];
                    if (size > used)
                        m_parameterIndicator = data[used++] & 3;
                    else
                        m_parameterIndicator = 0;
                    if ((m_parameterIndicator >> 1) & 1) {
                        if (size > used)
                            m_pdu->m_protocolId = data[used++];
                        else
                            result = SmsMalformed;
                    }
                    if (m_parameterIndicator & 1) {
                        if (size > used)
                            m_dataCoding = data[used++];
                        else
                            result = SmsMalformed;
                    }
                }
            }
        }
    }
    return result;
}

int CSmsStatusReportPdu::encode(CHBString &hex)
{
    unsigned char octets[140];
    CHBString piece;
    smsOctetsToHex(m_pdu->m_serviceCentre.encodeServiceCentre(sizeof octets, octets), octets, piece);
    hex = piece;
    unsigned char first = 2;
    if (m_statusReportQualifier)
        first = 0x22;
    if (m_noMoreMessages)
        first |= 4;
    if (m_pdu->m_hasHeader)
        first |= 0x40;
    smsOctetsToHex(1, &first, piece);
    hex.append(piece);
    smsOctetsToHex(1, &m_reference, piece);
    hex.append(piece);
    smsOctetsToHex(m_recipient.encode(sizeof octets, octets), octets, piece);
    hex.append(piece);
    smsOctetsToHex(m_submitTime.encode(sizeof octets, octets), octets, piece);
    hex.append(piece);
    smsOctetsToHex(m_dischargeTime.encode(sizeof octets, octets), octets, piece);
    hex.append(piece);
    smsOctetsToHex(1, &m_status, piece);
    hex.append(piece);
    unsigned char coding;
    unsigned char id;
    unsigned char indicator;
    if (parameterIndicator(indicator) == SmsOk) {
        smsOctetsToHex(1, &indicator, piece);
        hex.append(piece);
    }
    if (protocolId(id) == SmsOk) {
        smsOctetsToHex(1, &m_pdu->m_protocolId, piece);
        hex.append(piece);
    }
    if (dataCoding(coding) == SmsOk) {
        smsOctetsToHex(1, &coding, piece);
        hex.append(piece);
    }
    return SmsOk;
}
