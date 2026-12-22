/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGWavePlayerDevImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceWavePlayer __asm__("d_09cdfe90");
extern const char sFile[] __asm__("s_095557e8");
extern const char sSynthErrorState[] __asm__("s_095558ec");
extern const char sSetUpErrorState[] __asm__("s_09555938");
extern const char sNoSynDataGet[] __asm__("s_09555980");
extern const char sNoSrcRoutingGet[] __asm__("s_095559c0");
extern const char sPlayErrorState[] __asm__("s_09555a00");
extern const char sBusy[] __asm__("s_09555a48");
extern const char sNoStartResult[] __asm__("s_09555a80");
extern const char sNotAllocated[] __asm__("s_09555ac8");
extern const char sUnexpectedEvent[] __asm__("s_09555b64");
extern const char sUnexpectedEventNoHw[] __asm__("s_09555ba4");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

void CGWavePlayerDevImpl::processWaveSynthesize(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    if (m_player && m_stateMachine.current()->id() != STATE_HW_ERROR) {
        m_stateMachine.playState()->processWaveSynthesizer(msg);
    } else {
        hbAssertFailed(1385, sFile);
        trace.error(sSynthErrorState, m_instanceId);
        m_waveSynthesizer->setOpType(11);
        m_waveSynthesizer->setReceiver(msg->header.sender);
        m_waveSynthesizer->send();
    }
}

void CGWavePlayerDevImpl::processWaveSetUp(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    if (m_player && m_stateMachine.current()->id() != STATE_HW_ERROR) {
        m_stateMachine.playState()->processWaveSetUp(msg);
    } else {
        hbAssertFailed(930, sFile);
        trace.error(sSetUpErrorState, m_instanceId);
        m_waveSetUp->setOpType(11);
        m_waveSetUp->setReceiver(msg->header.sender);
        m_waveSetUp->send();
    }
}

void CGWavePlayerDevImpl::processSynDataInfo(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    const SMOSTHeader &header = msg->header;
    if (header.opType == OP_GET) {
        m_synDataInfo->setOpType(3);
        m_synDataInfo->setReceiver(header.sender);
        m_synDataInfo->send();
    } else {
        hbAssertFailed(914, sFile);
        trace.error(sNoSynDataGet, m_instanceId);
    }
}

void CGWavePlayerDevImpl::processSrcRouting(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    const SMOSTHeader &header = msg->header;
    if (header.opType == OP_GET) {
        m_srcRouting->setOpType(3);
        m_srcRouting->setReceiver(header.sender);
        m_srcRouting->send();
    } else {
        hbAssertFailed(898, sFile);
        trace.error(sNoSrcRoutingGet, m_instanceId);
    }
}

void CGWavePlayerDevImpl::processSrcActivity(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    const SMOSTHeader &header = msg->header;
    if (header.opType == OP_STARTRESULT) {
        if (!m_player || m_stateMachine.current()->id() == STATE_HW_ERROR) {
            hbAssertFailed(842, sFile);
            trace.error(sPlayErrorState, m_instanceId);
            m_srcActivity->setOpType(11);
            m_srcActivity->setReceiver(header.sender);
            m_srcActivity->sendAs(15);
        } else if (m_pendingReceiver == -1) {
            m_pendingReceiver = header.sender;
            switch (m_srcActivity->activity()) {
            case 2:
                m_requestedState = 15;
                break;
            case 0:
                m_requestedState = 12;
                break;
            case 1:
                m_requestedState = 12;
                break;
            default:
                m_requestedState = 21;
                break;
            }
            m_stateMachine.playState()->processWavePlay(msg);
        } else {
            trace.warning(sBusy, m_instanceId);
            m_srcActivity->setOpType(64);
            m_srcActivity->setReceiver(header.sender);
            m_srcActivity->sendAs(15);
        }
    } else {
        hbAssertFailed(840, sFile);
        m_srcActivity->setOpType(4);
        m_srcActivity->setReceiver(header.sender);
        m_srcActivity->sendAs(15);
        trace.error(sNoStartResult, m_instanceId);
    }
}

void CGWavePlayerDevImpl::processWavePlay(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    if (m_player && m_stateMachine.current()->id() != STATE_HW_ERROR) {
        if (m_allocated == 1) {
            m_stateMachine.playState()->processWavePlay(msg);
        } else if (m_wavePlay->action() == 2) {
            trace.error(sNotAllocated, m_instanceId);
            m_wavePlay->setReceiver(msg->header.sender);
            sendMOSTPlayError(4);
        } else {
            m_stateMachine.playState()->processWavePlay(msg);
        }
    } else {
        hbAssertFailed(1168, sFile);
        trace.error(sPlayErrorState, m_instanceId);
        m_wavePlay->setOpType(11);
        m_wavePlay->setReceiver(msg->header.sender);
        m_wavePlay->send();
    }
}

void CGWavePlayerDevImpl::processEvent(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    const unsigned short &funcId = msg->header.funcId;
    if (m_player) {
        switch (funcId) {
        case 0x103:
            processSrcActivity(msg);
            break;
        case 0x107:
            processSrcRouting(msg);
            break;
        case 0x116:
            processSynDataInfo(msg);
            break;
        case 0x200:
            processWaveSetUp(msg);
            break;
        case 0x201:
            processWavePlay(msg);
            break;
        case 0x202:
            processWaveSynthesize(msg);
            break;
        default:
            trace.error(sUnexpectedEvent, m_instanceId);
            break;
        }
    } else {
        hbAssertFailed(686, sFile);
        switch (funcId) {
        case 0x103:
            m_srcActivity->setOpType(11);
            m_srcActivity->send();
            break;
        case 0x107:
            m_srcRouting->setOpType(11);
            m_srcRouting->send();
            break;
        case 0x116:
            m_synDataInfo->setOpType(11);
            m_synDataInfo->send();
            break;
        case 0x200:
            m_waveSetUp->setOpType(11);
            m_waveSetUp->send();
            break;
        case 0x201:
            m_wavePlay->setOpType(11);
            m_wavePlay->send();
            break;
        default:
            trace.error(sUnexpectedEventNoHw, m_instanceId);
            break;
        }
    }
}
