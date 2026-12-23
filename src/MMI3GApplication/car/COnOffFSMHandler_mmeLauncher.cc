/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __get_errno_ptr=0x0804acc0 */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo d_09d021f4 __asm__("d_09d021f4");
extern const char s_096ac074[] __asm__("s_096ac074");
extern const char s_096ac088[] __asm__("s_096ac088");
extern const char s_096ac0b0[] __asm__("s_096ac0b0");
extern const char s_096ac0d4[] __asm__("s_096ac0d4");
extern const char s_096ac0f4[] __asm__("s_096ac0f4");
extern const char s_096ac130[] __asm__("s_096ac130");
extern const char s_096ac170[] __asm__("s_096ac170");
extern const char s_096ac198[] __asm__("s_096ac198");
extern const char s_096ac1c0[] __asm__("s_096ac1c0");
extern const char s_096ac1e8[] __asm__("s_096ac1e8");

extern "C" int *__get_errno_ptr();
int hbLastError() __asm__("FUN_08080a04");

struct SMmeLauncherState {
    int state;
    int m_4;
};

void COnOffFSMHandler::checkMmeLauncher()
{
    CHBTrace trace(&d_09d021f4);
    int error;
    if (!m_mmeLauncher.isOpen()) {
        if (m_mmeLauncher.open(s_096ac074, 1) == 1) {
            trace.info(s_096ac088);
        } else {
            error = m_mmeLauncher.error();
            trace.info(s_096ac0b0, error);
            m_2c0 = 0;
        }
    }
    if (m_mmeLauncher.isOpen()) {
        SMmeLauncherState state = { 0, 0 };
        if (m_mmeLauncher.devctl(0x40080503, &state, 8, 0, 0) == 1) {
            switch (state.state) {
            case 1:
                trace.info(s_096ac0d4);
                m_2c0 = 1;
                if (!m_mmeBusyTimer.isActive()) {
                    trace.info(s_096ac0f4);
                    m_mmeBusyTimer.start(1000, -1);
                }
                break;
            case 0:
            case 2:
            case 3:
                trace.info(s_096ac130);
                if (m_mmeLauncher.close() == 1)
                    trace.info(s_096ac170);
                else
                    trace.info(s_096ac198, m_mmeLauncher.error());
                m_mmeBusyTimer.stop();
                m_2c0 = 0;
                break;
            default:
                trace.info(s_096ac1c0, state.state);
                m_2c0 = 0;
                break;
            }
        } else {
            error = m_mmeLauncher.error();
            int last = hbLastError();
            trace.info(s_096ac1e8, error, last, *__get_errno_ptr());
            m_2c0 = 0;
        }
    }
}
