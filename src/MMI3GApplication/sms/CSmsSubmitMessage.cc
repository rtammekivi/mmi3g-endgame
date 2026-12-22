/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __udivsi3_i4=0x0804a33c _Znwj=0x0807e738 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSmsAddressC1Ev=0x08f7cf3c _ZN12CSmsValidityC1Eh=0x08f775a0 _ZN12CSmsUserTextC1ERK9CHBString=0x08f7905c _ZN12CSmsUserTextD1Ev=0x08f78e7c _ZN15CEncodedPduListC1Ev=0x08967d3c _ZN7CSmsPduC1EP15CSmsPduSettings=0x08f77a7c _ZN17CSmsSubmitMessageC1Ev=0x08f78a10 _ZTV17CSmsSubmitMessage=0x09934e70 */
#pragma interface "CSmsSubmitMessage.cc"
#include "CSmsPdu.h"

class CEncodedPduList {
public:
    CEncodedPduList();
    void append(CSmsPdu *pdu) __asm__("FUN_08f78bd0");

private:
    int m_count;
    CSmsPdu *m_first;
    CSmsPdu *m_last;
};

class CSmsSubmitMessage : public CSmsPduSettings {
public:
    CSmsSubmitMessage();
    virtual ~CSmsSubmitMessage();
    CEncodedPduList encode(const CHBString &text, const CSmsAddress &destination) __asm__("FUN_08f78c5c");

private:
    CSmsAddress m_serviceCentre;
    CSmsValidity m_validity;
    int m_statusReportRequested;
    unsigned char m_protocolId;
    unsigned short m_reference;
};

extern const unsigned char defaultValidity __asm__("d_09934d30");
int hbCheckFailed(int kind, int line) __asm__("FUN_08c7b6ec");

CSmsSubmitMessage::CSmsSubmitMessage()
    : m_validity(defaultValidity), m_statusReportRequested(0), m_protocolId(0), m_reference(0)
{
}

void CEncodedPduList::append(CSmsPdu *pdu)
{
    if (pdu || hbCheckFailed(1, 190)) {
        if (m_count == 0) {
            m_first = pdu;
            m_last = pdu;
        } else {
            m_last->setNext(pdu);
            m_last = pdu;
        }
        m_count++;
        if (m_last->next() == 0)
            m_last->next();
        else
            hbCheckFailed(1, 207);
        m_last->setNext((CSmsPdu *)-1);
    }
}

CEncodedPduList CSmsSubmitMessage::encode(const CHBString &text, const CSmsAddress &destination)
{
    CEncodedPduList pdus;
    CSmsConcatHeader16 header;
    CSmsUserText userText = CSmsUserText(CHBString(text));
    CHBStringIterator from;
    CSmsPdu *pdu;
    unsigned octets = userText.octets();
    if (octets <= 140) {
        pdu = new CSmsPdu(this);
        pdu->setText(text);
        pdu->setDestination(destination);
        pdus.append(pdu);
    } else {
        unsigned space = 133;
        unsigned position;
        if (userText.coding() == CSmsUserText::Ucs2)
            space = 132;
        unsigned count = (octets + space - 1) / space;
        unsigned short reference = m_reference++;
        from = text.begin();
        position = 0;
        for (unsigned part = 1; part <= count; part++) {
            pdu = new CSmsPdu(this);
            pdu->setDestination(destination);
            unsigned length = userText.fittingLength(position, space);
            header.m_partCount = count;
            header.m_part = part;
            header.m_reference = reference;
            pdu->setConcatHeader(header);
            pdu->setText(text.mid(from, length));
            pdu->setCoding(userText.coding());
            pdus.append(pdu);
            position += length;
            from.advance(from, length);
        }
    }
    return pdus;
}
