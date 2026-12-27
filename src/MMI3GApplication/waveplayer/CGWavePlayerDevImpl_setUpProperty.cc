/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CWaveSetUpC1Ev=0x0854ebf4 _ZN10CWaveSetUpD1Ev=0x0854ec64 */
#include "CGWavePlayerDevImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceWavePlayer __asm__("d_09cdfe90");
extern const char sFile[] __asm__("s_095557e8");
extern const char sNextIndexZero[] __asm__("s_09555f18");
extern const char sNextSynthesizer[] __asm__("s_09555f60");
extern const char sNextUseOld[] __asm__("s_09555fb8");
extern const char sNextInvalid[] __asm__("s_09555ff8");
extern const char sCurrentIndexZero[] __asm__("s_0955604c");
extern const char sCurrentInvalid[] __asm__("s_09556098");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

void CGWavePlayerDevImpl::processWaveSetUpNext(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    if (msg->opType() != OP_SET && msg->opType() != OP_SETGET) {
        hbAssertFailed(1059, sFile);
    } else if (m_waveSetUp->getIndex() == 0) {
        trace.warning(sNextIndexZero, m_instanceId);
        m_waveSetUp->setOpType(6);
        m_waveSetUp->setErrorInfo(0);
        m_waveSetUp->setReceiver(msg->sender());
        m_waveSetUp->send();
    } else if (m_waveSetUp->getIndex() == 255) {
        trace.warning(sNextSynthesizer, m_instanceId);
        trace.warning(sNextUseOld, m_instanceId);
        m_waveSetUp->setOpType(6);
        m_waveSetUp->setErrorInfo(0);
        m_waveSetUp->setReceiver(msg->sender());
        m_waveSetUp->send();
    } else {
        CWaveSetUp setUp;
        setUp.set(m_waveSetUp->getIndex(), m_waveSetUp->getRepeatCount(), m_waveSetUp->getPulsTime(),
                  m_waveSetUp->getPauseTime());
        if (!(setUp == m_setUp)) {
            int result = m_player->validate(setUp);
            if (result) {
                trace.info(sNextInvalid, m_instanceId);
                int parameter = 0xdeadbeef;
                m_waveSetUp->setOpType(6);
                switch (result) {
                case 1:
                    parameter = 0;
                    break;
                case 2:
                    parameter = 1;
                    break;
                case 3:
                    parameter = 2;
                    break;
                case 4:
                    parameter = 3;
                    break;
                }
                m_waveSetUp->setErrorInfo(parameter);
                m_waveSetUp->setReceiver(msg->sender());
                m_waveSetUp->send();
            } else if (m_setUp.indexByte() == setUp.indexByte()) {
                m_setUp = setUp;
                m_player->setUp(m_setUp);
                setReplyReceiver(msg);
                sendMOSTSetUp(m_setUp);
            } else {
                m_nextSetUp = setUp;
            }
        } else {
            if (msg->opType() == OP_SETGET) {
                const SMOSTHeader &header = msg->header;
                m_waveSetUp->setReceiver(header.sender);
                sendMOSTSetUp(m_setUp);
            }
        }
    }
}

void CGWavePlayerDevImpl::processWaveSetUpCurrent(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    if (msg->opType() != OP_SET && msg->opType() != OP_SETGET) {
        hbAssertFailed(949, sFile);
    } else if (m_waveSetUp->getIndex() == 0) {
        trace.warning(sCurrentIndexZero, m_instanceId);
        m_waveSetUp->setOpType(6);
        m_waveSetUp->setErrorInfo(0);
        m_waveSetUp->setReceiver(msg->sender());
        m_waveSetUp->send();
    } else {
        CWaveSetUp setUp;
        setUp.set(m_waveSetUp->getIndex(), m_waveSetUp->getRepeatCount(), m_waveSetUp->getPulsTime(),
                  m_waveSetUp->getPauseTime());
        if (setUp.index() != 255) {
            if (!(setUp == m_setUp)) {
                int result = m_player->validate(setUp);
                if (result) {
                    trace.info(sCurrentInvalid, m_instanceId);
                    int parameter = 0xdeadbeef;
                    m_waveSetUp->setOpType(6);
                    switch (result) {
                    case 1:
                        parameter = 0;
                        break;
                    case 2:
                        parameter = 1;
                        break;
                    case 3:
                        parameter = 2;
                        break;
                    case 4:
                        parameter = 3;
                        break;
                    }
                    m_waveSetUp->setErrorInfo(parameter);
                    m_waveSetUp->setReceiver(msg->sender());
                    m_waveSetUp->send();
                } else {
                    m_setUp = setUp;
                    m_player->setUp(m_setUp);
                    setReplyReceiver(msg);
                    sendMOSTSetUp(m_setUp);
                }
            } else {
                setReplyReceiver(msg);
                sendMOSTSetUp(m_setUp);
            }
        } else {
            m_setUp = setUp;
            m_player->setUp(m_setUp);
            setReplyReceiver(msg);
            sendMOSTSetUp(m_setUp);
        }
    }
}
