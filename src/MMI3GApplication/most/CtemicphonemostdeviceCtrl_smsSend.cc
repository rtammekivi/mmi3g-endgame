/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN9CSmsCoderC1Ev=0x08f78a10 _ZN9CSmsCoderD1Ev=0x08f78a5c _ZN11CSmsAddressC1ERK9CHBString=0x08f7d1cc _ZN11CSmsAddressD1Ev=0x08f7cf68 _ZN8CSmsTimeC1Ev=0x0832a81c _ZN8CSmsTimeD1Ev=0x0832a8a6 _ZN12CSmsValidityC1Ev=0x08f77578 _ZN12CSmsValidityD1Ev=0x08f775c8 _ZN13CSmsSubmitPduC1ER9CSmsCoder=0x08f77a7c _ZN13CSmsSubmitPduD1Ev=0x08f77b60 */
#include "CtemicphonemostdeviceCtrl.h"
#include "CSmsSubmitPdu.h"

extern const char emptyText[] __asm__("d_097256b4");

extern const char numberSetFormat[] __asm__("s_097263bc");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

void CtemicphonemostdeviceCtrl::onSMSSend(Ctemicphoneapi *api, const CMostMessage &msg)
{
    int request = msg.m_opType;
    CPhoneSMSSendProperty &prop = m_fblock->smsSend;
    CMostPayload payload;
    int opType = 0;
    CtemicMostHandle handle(msg);
    CSmsCoder coder;
    CSmsSubmitPdu pdu(coder);
    CHBString pduText(emptyText);
    CHBString validityText(emptyText);
    CSmsValidity validity;
    CSmsTime time;
    unsigned year = 0;
    unsigned char day = 0;
    unsigned char month = 0;
    unsigned char hour = 0;
    unsigned char minute = 0;
    unsigned char second = 0;
    unsigned char zone = 0;
    unsigned char kind = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6: {
        switch (prop.kind()) {
        case 0:
            kind = 0;
            break;
        case 1:
            kind = 2;
            break;
        case 2:
            kind = 17;
            break;
        case 3:
            kind = 6;
            break;
        case 4:
            kind = 18;
            break;
        case 5:
            kind = 4;
            break;
        default:
            kind = 0;
            break;
        }
        if (pdu.setKind(kind)) {
            opType = 32;
            payload = getErrorInfo(5);
        } else {
            if (pdu.setDestination(CSmsAddress(prop.address()))) {
                opType = 32;
                payload = getErrorInfo(4);
            } else {
                if (pdu.setServiceCenter(CSmsAddress(prop.serviceCenter()))) {
                    opType = 32;
                    payload = getErrorInfo(4);
                } else {
                    if (pdu.setText(prop.text())) {
                        opType = 32;
                        payload = getErrorInfo(4);
                    } else {
                        if (pdu.setReplyPath(prop.replyPath())) {
                            opType = 32;
                            payload = getErrorInfo(4);
                        } else {
                            if (pdu.setStatusReport(prop.statusReport())) {
                                opType = 32;
                                payload = getErrorInfo(4);
                            } else {
                                validityText = prop.validity();
                                unsigned size = validityText.size() + 1;
                                if (size > 1) {
                                    const char *text = validityText.c_str();
                                    if (text[0] == 0) {
                                        validity.setRelative(text[1]);
                                    } else if (text[0] == 1) {
                                        if (size <= 12) {
                                            opType = 32;
                                            payload = getErrorInfo(4);
                                        } else {
                                            scanText(text + 1, numberSetFormat, &year, &month, &day, &hour, &minute, &second, &zone);
                                            time.setDate(year, month, day);
                                            time.setTime(hour, minute, second, 0);
                                        }
                                        validity.setAbsolute(time, zone);
                                    } else {
                                        opType = 32;
                                        payload = getErrorInfo(4);
                                    }
                                }
                                if (!opType) {
                                    if (pdu.setValidity(validity)) {
                                        opType = 32;
                                        payload = getErrorInfo(5);
                                    } else {
                                        if (pdu.encode(pduText)) {
                                            opType = 32;
                                            payload = getErrorInfo(5);
                                        } else {
                                            if (!api->onSMSSendPDU(handle, pduText)) {
                                                opType = 32;
                                                payload = getErrorInfo(5);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    }
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}
