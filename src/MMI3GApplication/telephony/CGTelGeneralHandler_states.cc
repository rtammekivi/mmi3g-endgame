/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN20CTelSuppServiceStateC1Ev=0x0846b924 _ZN20CTelSuppServiceStateD1Ev=0x0846b970 _ZN17CTelServiceStatesC1Ev=0x08414084 _ZN17CTelServiceStatesD1Ev=0x084152e0 */
#include "CGTelGeneralHandler.h"

extern const char msgLineFree[] __asm__("s_0950af64");
extern const char msgNoLine[] __asm__("s_0950af78");
extern const char msgLineBusy[] __asm__("s_0950af8c");
extern const char msgSystemBusy[] __asm__("s_0950afac");
extern const char msgLineUnknown[] __asm__("s_0950afc4");
extern const char msgUnexpectedLineState[] __asm__("s_0950afd8");
extern const char msgUnexpectedRegisterState[] __asm__("s_0950aff0");
extern const char msgInvalidEnumValue[] __asm__("s_0950b024");

void CGTelGeneralHandler::handleNetworkName()
{
    CHBTrace trace(&traceTelGeneralHandler);
    int count = m_phone->operatorList()->count();
    CHBString name;
    int i = 0;
    if (count) {
        do {
            if (m_phone->operatorList()->state(i) == 2) {
                name = m_phone->operatorList()->name(i);
                break;
            }
            i++;
        } while (i < count);
    }
    m_stub->updateNetworkName(name);
}

void CGTelGeneralHandler::handleLineState()
{
    CHBTrace trace(&traceTelGeneralHandler);
    int state = 4;
    switch (m_phone->lineState()->enumAt(424)) {
    case 0:
        trace.info(msgLineFree);
        state = 1;
        break;
    case 1:
        trace.info(msgNoLine);
        state = 2;
        break;
    case 2:
        trace.info(msgLineBusy);
        state = 3;
        break;
    case 3:
        trace.info(msgSystemBusy);
        state = 4;
        break;
    case 255:
        trace.info(msgLineUnknown);
        state = 0;
        break;
    default:
        trace.error(msgUnexpectedLineState);
        m_stub->sendError(ATTRIBUTE_LINE_STATE);
        return;
    }
    m_stub->updateLineState(state);
}

void CGTelGeneralHandler::handleRegisterState()
{
    CHBTrace trace(&traceTelGeneralHandler);
    int state = 1;
    switch (m_phone->registerState()->enumAt(424)) {
    case 0:
        state = 4;
        break;
    case 1:
        state = 1;
        break;
    case 2:
        state = 3;
        break;
    case 3:
        state = 5;
        break;
    case 4:
    case 5:
        state = 2;
        break;
    case 255:
        state = 0;
        break;
    default:
        trace.error(msgUnexpectedRegisterState);
        m_stub->sendError(ATTRIBUTE_REGISTER_STATE);
        return;
    }
    m_stub->updateRegisterState(state);
}

void CGTelGeneralHandler::handleSuppService()
{
    CHBTrace trace(&traceTelGeneralHandler);
    const CHBString &text = m_phone->suppService()->stringAt(428);
    int state = m_phone->suppService()->enumAt(476);
    CTelSuppServiceState service;
    switch (state) {
    case 0:
        service.m_state = state;
        service.m_text = text;
        m_stub->updateSuppServiceState(service);
        m_stub->sendError(ATTRIBUTE_SUPP_SERVICE_REQUEST);
        m_stub->sendError(ATTRIBUTE_SUPP_SERVICE_NOTIFY);
        m_stub->sendError(ATTRIBUTE_SUPP_SERVICE_RELEASE);
        break;
    case 1:
        service.m_state = state;
        service.m_text = text;
        m_stub->updateSuppServiceState(service);
        m_stub->updateSuppServiceRequest(text);
        break;
    case 2:
        service.m_state = state;
        service.m_text = text;
        m_stub->updateSuppServiceState(service);
        break;
    case 3:
        service.m_state = state;
        service.m_text = text;
        m_stub->updateSuppServiceState(service);
        m_stub->updateSuppServiceNotify(text);
        break;
    case 254:
        m_stub->updateSuppServiceRelease(text);
        break;
    case 255:
        service.m_state = state;
        service.m_text = text;
        m_stub->updateSuppServiceState(service);
        break;
    default:
        hbCheckFailed(213, sourceFileTelGeneralHandler, msgInvalidEnumValue);
        break;
    }
}

void CGTelGeneralHandler::handleServices()
{
    int count = m_phone->services()->count();
    CTelServiceStates states;
    for (int i = 0; i < count; i++) {
        CServiceProperty *services = m_phone->services();
        if (services->isActive(&services->m_services, i))
            states.append(1);
        else
            states.append(2);
    }
    m_stub->updateServiceStates(states);
}
