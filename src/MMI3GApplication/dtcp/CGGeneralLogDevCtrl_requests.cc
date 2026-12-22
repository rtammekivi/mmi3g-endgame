/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN22CDTCPContentKeyRequestC1Ehhhh=0x0843d36e */
#include "CGGeneralLogDevCtrl.h"

extern const char msgRaiseStart[] __asm__("s_09519c5c");
extern const char msgRaiseContentKey[] __asm__("s_09519cec");
extern const char msgSendContentKey[] __asm__("s_09519e10");
extern const char msgSinkBusy[] __asm__("s_09519e60");

int CGGeneralLogDevCtrl::raiseStartProcedure(unsigned char sourceFBlock, unsigned char sourceInstance)
{
    CHBTrace trace(&traceLogDevCtrl);
    trace.info(msgRaiseStart, m_fblockKey, sourceFBlock, sourceInstance);
    if (!m_startProcedure->setSourceFBlock(sourceFBlock))
        hbAssertFailed(102, sourceFileLogDevCtrl);
    if (!m_startProcedure->setSourceInstance(sourceInstance))
        hbAssertFailed(103, sourceFileLogDevCtrl);
    if (!m_startProcedure->startResult())
        hbAssertFailed(104, sourceFileLogDevCtrl);
    m_startProcedure->startNotificationCheck();
    m_retries++;
    if (m_listener)
        m_listener->startProcedureRequested(sourceFBlock, sourceInstance, m_fblockKey >> 8, m_fblockKey);
    return 1;
}

int CGGeneralLogDevCtrl::raiseContentKeyProcedure(unsigned char sourceFBlock, unsigned char sourceInstance, unsigned char sourcePlug,
    unsigned char sinkPlug, int packetFormat, unsigned char mediaType, unsigned short packetLength, unsigned short frameSize)
{
    CHBTrace trace(&traceLogDevCtrl);
    trace.info(msgRaiseContentKey, m_fblockKey, sinkPlug);
    if (!m_contentKeyProcedure->setSourceFBlock(sourceFBlock))
        hbAssertFailed(145, sourceFileLogDevCtrl);
    if (!m_contentKeyProcedure->setSourceInstance(sourceInstance))
        hbAssertFailed(146, sourceFileLogDevCtrl);
    if (!m_contentKeyProcedure->setSourcePlug(sourcePlug))
        hbAssertFailed(147, sourceFileLogDevCtrl);
    if (!m_contentKeyProcedure->setSinkPlug(sinkPlug))
        hbAssertFailed(148, sourceFileLogDevCtrl);
    if (!m_contentKeyProcedure->setPacketFormat(packetFormat))
        hbAssertFailed(149, sourceFileLogDevCtrl);
    if (!m_contentKeyProcedure->setMediaType(mediaType))
        hbAssertFailed(150, sourceFileLogDevCtrl);
    if (!m_contentKeyProcedure->setPacketLength(packetLength))
        hbAssertFailed(151, sourceFileLogDevCtrl);
    if (!m_contentKeyProcedure->setFrameSize(frameSize))
        hbAssertFailed(152, sourceFileLogDevCtrl);
    if (!m_contentKeyProcedure->startResult())
        hbAssertFailed(154, sourceFileLogDevCtrl);
    m_contentKeyProcedure->startNotificationCheck();
    if (m_listener)
        m_listener->contentKeyRequested(sourceFBlock, sourceInstance, sourcePlug, m_fblockKey >> 8, m_fblockKey, sinkPlug);
    return 1;
}

int CGGeneralLogDevCtrl::sendContentKeyProcedure(unsigned char sourceFBlock, unsigned char sourceInstance, unsigned char sourcePlug,
    unsigned char sinkPlug, int packetFormat, unsigned char mediaType, unsigned short packetLength, unsigned short frameSize)
{
    int result = 0;
    CHBTrace trace(&traceLogDevCtrl);
    trace.info(msgSendContentKey, m_fblockKey, sourceFBlock, sourceInstance, sourcePlug);
    if (m_contentKeyRequest) {
        trace.error(msgSinkBusy);
    } else {
        m_contentKeyRequest = new CDTCPContentKeyRequest(sourceFBlock, sourceInstance, sourcePlug, sinkPlug);
        result = raiseContentKeyProcedure(sourceFBlock, sourceInstance, sourcePlug, sinkPlug, packetFormat, mediaType, packetLength, frameSize);
    }
    return result;
}
