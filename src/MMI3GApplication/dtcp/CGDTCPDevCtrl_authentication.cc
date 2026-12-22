/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN7CAKEKeyC1ERKtS1_=0x08436fb0 _ZN7CAKEKeyD1Ev=0x08436fc8 _ZN7CAKEJobC1Ei=0x08436ea4 */
#include "CGDTCPDevCtrl.h"

extern const char msgInit[] __asm__("s_09518ac8");
extern const char msgNotFound[] __asm__("s_09518bfc");
extern const char msgRequest[] __asm__("s_09518b50");
extern const char msgBusy[] __asm__("s_09518b04");
extern const char msgDone[] __asm__("s_09518b74");
extern const char msgNotConnected[] __asm__("s_09518bb4");

void CGDTCPDevCtrl::initAuthentication(unsigned char sinkFBlock, unsigned char sinkInstance, unsigned char sourceFBlock,
    unsigned char sourceInstance)
{
    CHBTrace trace(&traceDTCPDevCtrl);
    trace.info(msgInit, sinkFBlock, sinkInstance, sourceFBlock, sourceInstance);
    unsigned sink = sinkFBlock << 8 | sinkInstance;
    unsigned source = sourceFBlock << 8 | sourceInstance;
    int sinkIndex = m_logDevs.find(sink);
    int sourceIndex = m_logDevs.find(source);
    int sinkFound = sinkIndex != -1;
    int sourceFound = sourceIndex != -1;
    if (sinkFound & sourceFound) {
        CGGeneralLogDevCtrl *sinkDev = m_logDevs.at(sinkIndex).m_logDev;
        CGGeneralLogDevCtrl *sourceDev = m_logDevs.at(sourceIndex).m_logDev;
        if (sinkDev && sinkDev->isConnected() && sourceDev && sourceDev->isConnected()) {
            CAKEKey key(source, sink);
            int i = m_authentications.find(key);
            if (i == -1) {
                if (sinkDev->isStartPending() || isSinkOfPending(source)) {
                    trace.info(msgBusy, sink, sinkDev->isStartPending(), source);
                } else {
                    if (!isNodeBusy(sinkDev->nodeId()) && !isNodeBusy(sourceDev->nodeId())) {
                        m_authentications.insert(key, new CAKEJob(AKE_PENDING));
                        trace.info(msgRequest);
                        sinkDev->sendStartProcedure(sourceFBlock, sourceInstance);
                    }
                }
            } else {
                trace.info(msgDone, m_authentications.at(i).m_job->m_state);
            }
        } else {
            trace.warning(msgNotConnected, sinkDev, sinkDev ? sinkDev->isConnected() : 0, sourceDev, sourceDev ? sourceDev->isConnected() : 0);
        }
    } else {
        trace.info(msgNotFound, sinkIndex, sourceIndex);
    }
}
