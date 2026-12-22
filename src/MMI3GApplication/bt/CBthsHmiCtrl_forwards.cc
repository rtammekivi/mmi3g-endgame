/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CBthsHmiCtrlClass.h"

extern const CHBTraceInfo traceOnPbkReadEntry __asm__("d_09cfcb84");
extern const char msgOnPbkReadEntry[] __asm__("s_0965b6c0");
extern const char msgPbkBusy[] __asm__("s_0965a730");

int CBthsHmiCtrl::onPbkReadEntry(int book, int first, int count, int userData)
{
    CHBTrace trace(&traceOnPbkReadEntry);
    trace.info(msgOnPbkReadEntry, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respPbkReadEntry(book, 0, 0, 0, 5, userData);
        trace.info(msgPbkBusy);
        return 0;
    }
    m_request.m_userData = userData;
    return m_phoneBook.readEntry(book, first, count);
}

int CBthsHmiCtrl::onSmsFolder(int a, int b, int userData)
{
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respSmsFolder(5, userData);
        return 0;
    }
    m_request.m_userData = userData;
    return m_sms.readFolder(a, b);
}

int CBthsHmiCtrl::onSmsFolderNext(int a, int b, int userData)
{
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respSmsFolder(5, userData);
        return 0;
    }
    m_request.m_userData = userData;
    return m_sms.readNextFolder(a, b);
}

int CBthsHmiCtrl::onSmsRead(int a, int b, int c, int userData)
{
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respSmsRead(0, 0, 0, 0, 5, userData);
        return 0;
    }
    m_request.m_userData = userData;
    return m_sms.read(a, b, c);
}

int CBthsHmiCtrl::onSmsReadNext(int a, int b, int c, int userData)
{
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respSmsRead(0, 0, 0, 0, 5, userData);
        return 0;
    }
    m_request.m_userData = userData;
    return m_sms.readNext(a, b, c);
}

int CBthsHmiCtrl::onSmsDelete(int a, int b, int userData)
{
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respSmsDelete(5, userData);
        return 0;
    }
    m_request.m_userData = userData;
    return m_sms.remove(a, b);
}

int CBthsHmiCtrl::onSmsStatus(int a, int b, int c, int userData)
{
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respSmsStatus(5, userData);
        return 0;
    }
    m_request.m_userData = userData;
    return m_sms.setStatus(a, b, c);
}

int CBthsHmiCtrl::convertPowerState(const int &activation, int &powerState)
{
    int converted = 0;
    int state = m_converter.powerState(activation);
    if (state != 9999) {
        powerState = state;
        if (state == 5)
            powerState = m_request.m_powerState;
        else
            m_request.m_powerState = state;
        converted = 1;
    }
    return converted;
}

int CBthsHmiCtrl::convertSimState(const int &activation, int &powerState)
{
    int state = m_converter.simState(activation);
    if (state == 9999)
        return 0;
    powerState = state;
    if (activation == 2) {
        if (m_access.bthsId() == 2)
            powerState = 4;
    } else if (activation == 3) {
        if (m_access.bthsId() == 1)
            powerState = 4;
    }
    return 1;
}
