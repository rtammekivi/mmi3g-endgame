/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGAMFMTunerDevCtrl.h"

extern const CHBTraceInfo traceTunerCallbacks __asm__("d_09cd90bc");
extern const char msgInvalidProgramService[] __asm__("s_09493ecc");
extern const char msgHDTunerDisabled[] __asm__("s_09493e88");

enum { HD_PROGRAM_COUNT = 8, HD_PROGRAM_NONE = 0xff };

void CTunerCallbacks::selectHDProgram(const STunerHDProgram &program)
{
    CHBTrace trace(&traceTunerCallbacks);
    if (m_devCtrl->m_config.isHDTunerEnabled()) {
        unsigned char index = HD_PROGRAM_NONE;
        for (unsigned char i = 0; i < HD_PROGRAM_COUNT; i++) {
            if (program.m_programMask == 1 << i) {
                index = i;
                break;
            }
        }
        if (index != HD_PROGRAM_NONE) {
            STunerRequest request;
            request.m_type = 9;
            request.m_station = program.m_station;
            request.m_waveband = program.m_frequency;
            request.m_program = index;
            m_devCtrl->m_requestFSM.request(request, m_devCtrl->m_config.getAbortAnnouncement(1), m_devCtrl->isRequestAborting(1));
        } else {
            trace.warning(msgInvalidProgramService);
        }
    } else {
        trace.warning(msgHDTunerDisabled);
    }
}
