/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15SDTCPSetupFlagsC1Ev=0x0848c340 _ZN15SDTCPSetupFlagsD1Ev=0x0848c3a6 */
#include "CGDTCPDevCtrl.h"

extern const char s_startMapping[] __asm__("s_09518988");

struct SDTCPSetupFlags {
    SDTCPSetupFlags();
    ~SDTCPSetupFlags();

    unsigned char m_sourcePlug;
    unsigned char m_packetFormat;
    unsigned char m_mediaType;
    unsigned short m_packetLength;
    unsigned short m_frameSize;
};

void CGDTCPDevCtrl::startMapping(CDTCPJob *job)
{
    CHBTrace trace(&traceDTCPDevCtrl);
    int i = m_logDevs.find(job->sourceKey());
    if (i != -1) {
        CGGeneralLogDevCtrl *logDev = m_logDevs.at(i).m_logDev;
        if (logDev && logDev->isAvailable()) {
            trace.info(s_startMapping, job->m_sourcePlug, job->m_mediaType, job->m_packetFormat, job->m_packetLength,
                job->m_frameSize);
            SDTCPSetupFlags flags;
            flags.m_sourcePlug = job->m_sourcePlug;
            flags.m_mediaType = job->m_mediaType;
            flags.m_packetFormat = job->m_packetFormat;
            flags.m_packetLength = job->m_packetLength;
            flags.m_frameSize = job->m_frameSize;
            requestFlags(flags);
        }
    }
}
