/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN11CTmcDataFSMC1EP21ITmcDataActionHandler=0x080e5b38 _ZN15CTmcDataFSMBaseC2Ev=0x080e5b14 _ZTV11CTmcDataFSM=0x093e5144 */
#include "CTmcDataFSM.h"

extern const char s_file[] __asm__("s_093e5230");
extern const char s_invalidEvent[] __asm__("s_093e53fc");

void reportFatalError(int line, const char *file, const char *text) __asm__("FUN_0807eebc");

class CTmcDataFSMEvent {
public:
    int m_0[5];
    unsigned m_kind;
};

CTmcDataFSM::CTmcDataFSM(ITmcDataActionHandler *handler)
{
    m_handler = handler;
    m_isProcessing = 0;
    m_isMemoryValid = 0;
    m_state = NO_STATE;
    m_parentStates[0] = 10;
    m_parentStates[1] = 2;
    m_parentStates[2] = NO_STATE;
    m_parentStates[3] = 4;
    m_parentStates[4] = NO_STATE;
    m_parentStates[5] = NO_STATE;
    m_parentStates[6] = NO_STATE;
    m_parentStates[7] = 8;
    m_parentStates[8] = NO_STATE;
    m_parentStates[9] = NO_STATE;
    m_parentStates[10] = NO_STATE;
    m_parentStates[11] = NO_STATE;
    m_parentStates[12] = NO_STATE;
    enterInitialState();
}

void CTmcDataFSM::processEvent(const CTmcDataFSMEvent &event)
{
    switch (event.m_kind) {
    case NEW_CLIENT:
        processNewClient();
        break;
    case INITIALIZED:
        processInitialized();
        break;
    case REFRESH_CLIENT:
        processRefreshClient();
        break;
    case REGISTER_CLIENT:
        processRegisterClient();
        break;
    default:
        reportFatalError(1959, s_file, s_invalidEvent);
        break;
    }
}
