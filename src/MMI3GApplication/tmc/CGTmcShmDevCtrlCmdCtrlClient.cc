/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -fcheck-new */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN23CSGTmcCmdCtrlClientBaseC2EPv=0x080f1750 _ZN28CGTmcShmDevCtrlCmdCtrlClientC1EP16CSGTmcWndCmdStubP19CGTmcCentralBuilder=0x080e1be0 _ZTV28CGTmcShmDevCtrlCmdCtrlClient=0x093e41c4 _ZN22CGTmcShmDevCtrlCmdCtrlnwEj=0x0807e738 _ZN22CGTmcShmDevCtrlCmdCtrlC1EP28CGTmcShmDevCtrlCmdCtrlClientP19CGTmcCentralBuilder=0x080e2528 */
#include "CGTmcShmDevCtrlCmdCtrl.h"

enum { ATTRIBUTE_VALID = 2 };

enum {
    ATTRIBUTE_STATE = 0xc0000001,
    ATTRIBUTE_CURRENT_COUNTRY = 0xc0000004,
    ATTRIBUTE_COUNTRY_NAME = 0xc0000005,
    ATTRIBUTE_VERSION = 0xc0000000,
    ATTRIBUTE_RECEPTION = 0xc0000008,
    ATTRIBUTE_LOCATION_TABLES = 0xc0000006,
    ATTRIBUTE_SOURCE_STATE = 0xc0000002,
    ATTRIBUTE_MESSAGE_DIRECTORY = 0xc0000003
};

const char *const &tmcDeviceName() __asm__("FUN_0804d424");
extern const char s_dataCtrl[] __asm__("s_093e4258");

CGTmcShmDevCtrlCmdCtrlClient::CGTmcShmDevCtrlCmdCtrlClient(CSGTmcWndCmdStub *stub, CGTmcCentralBuilder *builder)
    : CSGTmcCmdCtrlClientBase((void *)s_dataCtrl), m_stub(stub), m_builder(builder), m_cmdCtrl(0)
{
    m_cmdCtrl = new CGTmcShmDevCtrlCmdCtrl(this, m_builder);
    registerClient(tmcDeviceName());
    request(ATTRIBUTE_STATE, true);
    request(ATTRIBUTE_CURRENT_COUNTRY, true);
    request(ATTRIBUTE_COUNTRY_NAME, true);
    request(ATTRIBUTE_VERSION, true);
    request(ATTRIBUTE_RECEPTION, true);
    request(ATTRIBUTE_LOCATION_TABLES, true);
    request(ATTRIBUTE_SOURCE_STATE, true);
    request(ATTRIBUTE_MESSAGE_DIRECTORY, true);
}

void CGTmcShmDevCtrlCmdCtrlClient::onStateUpdate(const signed char &state, const int &status)
{
    if (m_stub && status == ATTRIBUTE_VALID) {
        if (state == -1)
            m_stub->setState(-1);
        else if (state == 0)
            m_stub->setState(0);
        else if (state == 1)
            m_stub->setState(1);
        if (m_cmdCtrl)
            m_cmdCtrl->setState(state);
    }
}

void CGTmcShmDevCtrlCmdCtrlClient::onReceptionUpdate(const signed char &reception, const int &status)
{
    if (m_stub && status == ATTRIBUTE_VALID) {
        if (reception == 0)
            m_stub->setActive(0);
        else if (reception == 1)
            m_stub->setActive(1);
        else if (reception == 2)
            m_stub->setActive(2);
        if (m_cmdCtrl)
            m_cmdCtrl->setReception(reception);
    }
}
