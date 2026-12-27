/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHddMgrResultC1ERKiRK16CHddMgrRequester=0x08533944 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CHBTrace.h"
#include "CHddMgrResult.h"

extern const CHBTraceInfo traceDebugMode __asm__("d_09cdfaac");
extern const char s_getStateError[] __asm__("s_095521b4");
extern const char s_sendCommand[] __asm__("s_09552208");
extern const char s_enable[] __asm__("s_09552238");
extern const char s_disable[] __asm__("s_09552240");
extern const char s_debugSent[] __asm__("s_09552248");

struct CHddDebugState {
    void clear()
    {
        m_state = 0;
        m_next = 0;
    }

    int m_state;
    int m_next;
    int m_reserved[5];
};

static inline int isEnabled(int option)
{
    if (option)
        return 1;
    return 0;
}

static inline int isFailed(int error) { return error != 0; }
static inline int isNotSet(int flag) { return flag != 1; }

void CHddMgrJob::setDebugMode()
{
    CHBTrace trace(&traceDebugMode);
    CHddMgrResult result(m_command, m_requester);
    CHddDeviceValue value;
    union {
        CHddDeviceState state;
        CHddDebugState debugState;
    };
    int ignoredError;
    CHddMgrResult &stateResult = result;
    result.m_data = m_option;
    int wasDebug = 0;
    int isStateKnown = 1;
    if (isEnabled(m_option)) {
        hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_GETSTATE_EXT, &state, sizeof(state), 0, 500, m_timeout,
                            stateResult.m_error);
        if (stateResult.m_error) {
            trace.warning(s_getStateError);
            isStateKnown = 0;
        } else if (state.m_flags >> 14 & 1) {
            wasDebug = 1;
        }
    }
    trace.info(s_sendCommand, DCMD_HB_HDDMGR_SETDEBUGMODE, m_option, m_data);
    value.m_value = m_option;
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_SETDEBUGMODE, &value, sizeof(value), 0, 500, m_timeout,
                        result.m_error);
    trace.info(s_debugSent, m_option ? s_enable : s_disable);
    if (result.m_error || !m_option) {
        result.send();
        return;
    }
    result.m_data = 1;
    trace.info(s_sendCommand, DCMD_HB_HDDMGR_SETDEBUGSTATE, m_option, m_data);
    debugState.clear();
    hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_SETDEBUGSTATE, &debugState.m_state, sizeof(debugState), 0, 500,
                        m_timeout, result.m_error);
    if ((isFailed(result.m_error) & isNotSet(wasDebug)) && isStateKnown == 1) {
        value.m_value = 0;
        hddMgrDeviceControl(m_connection, DCMD_HB_HDDMGR_SETDEBUGMODE, &value, sizeof(value), 0, 500, m_timeout,
                            ignoredError);
    }
    result.send();
}
