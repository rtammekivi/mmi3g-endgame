/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CWaveSynthesizerC1Ev=0x0854ead4 _ZN16CWaveSynthesizerD1Ev=0x0854eb24 */
#include "CGWavePlayerDevImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceWavePlayer __asm__("d_09cdfe90");
extern const char sCurrentNoSet[] __asm__("s_0955631c");
extern const char sNextNoSet[] __asm__("s_09556374");

CWaveSynthesizer CGWavePlayerDevImpl::requestedSynthesizer()
{
    CWaveSynthesizer synthesizer;
    if (m_waveSynthesizer->getWaveForm() == 0)
        synthesizer.setSine(1);
    else
        synthesizer.setSine(0);
    switch (m_waveSynthesizer->getSamplerate()) {
    case 0:
        synthesizer.setSamplerate(11025);
        break;
    case 1:
        synthesizer.setSamplerate(22050);
        break;
    case 2:
        synthesizer.setSamplerate(44100);
        break;
    default:
        synthesizer.setSamplerate(0);
        break;
    }
    synthesizer.setFrequency(m_waveSynthesizer->getFrequency());
    return synthesizer;
}

void CGWavePlayerDevImpl::applyNextSetUp()
{
    if (!(m_synthesizer == m_nextSynthesizer) && m_nextSynthesizer.samplerate() != 0) {
        m_synthesizer = m_nextSynthesizer;
        m_player->setUp(m_synthesizer);
        sendMOSTWaveSynthSetUp(m_synthesizer);
    }
    if (!(m_nextSetUp == m_setUp) && m_nextSetUp.index() != 0) {
        m_setUp = m_nextSetUp;
        m_player->setUp(m_setUp);
        sendMOSTSetUp(m_setUp);
    }
}

void CGWavePlayerDevImpl::processWaveSynthesizerCurrent(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    const SMOSTHeader &header = msg->header;
    if (msg->opType() == OP_SET || msg->opType() == OP_SETGET) {
        CWaveSynthesizer synthesizer = requestedSynthesizer();
        if (header.opType == OP_SETGET)
            m_waveSynthesizer->setReceiver(header.sender);
        if (!(synthesizer == m_synthesizer)) {
            int result = m_player->validate(synthesizer);
            if (result) {
                int parameter = 0xdeadbeef;
                m_waveSynthesizer->setOpType(6);
                switch (result) {
                case 5:
                    parameter = 0;
                    break;
                case 6:
                    parameter = 1;
                    break;
                case 7:
                    parameter = 2;
                    break;
                }
                m_waveSynthesizer->setErrorInfo(parameter);
                m_waveSynthesizer->send();
            } else {
                m_synthesizer = synthesizer;
                m_player->setUp(m_synthesizer);
                sendMOSTWaveSynthSetUp(m_synthesizer);
            }
        } else {
            sendMOSTWaveSynthSetUp(m_synthesizer);
        }
    } else {
        trace.warning(sCurrentNoSet, m_instanceId);
    }
}

void CGWavePlayerDevImpl::processWaveSynthesizerNext(SMOSTMessage *msg)
{
    CHBTrace trace(&traceWavePlayer);
    const SMOSTHeader &header = msg->header;
    if (msg->opType() == OP_SET || msg->opType() == OP_SETGET) {
        CWaveSynthesizer synthesizer = requestedSynthesizer();
        if (header.opType == OP_SETGET)
            m_waveSynthesizer->setReceiver(header.sender);
        if (!(synthesizer == m_synthesizer) && !(synthesizer == m_nextSynthesizer)) {
            int result = m_player->validate(synthesizer);
            if (result) {
                int parameter = 0xdeadbeef;
                m_waveSynthesizer->setOpType(6);
                switch (result) {
                case 5:
                    parameter = 0;
                    break;
                case 6:
                    parameter = 1;
                    break;
                case 7:
                    parameter = 2;
                    break;
                }
                m_waveSynthesizer->setErrorInfo(parameter);
                m_waveSynthesizer->send();
            } else if (m_setUp.index() == 255) {
                m_nextSynthesizer = synthesizer;
            } else {
                m_synthesizer = synthesizer;
                m_player->setUp(m_synthesizer);
                sendMOSTWaveSynthSetUp(m_synthesizer);
            }
        } else if (m_setUp.index() == 255) {
            m_nextSynthesizer = synthesizer;
        } else {
            m_nextSynthesizer.setSamplerate(0);
            m_synthesizer = synthesizer;
            m_player->setUp(m_synthesizer);
            sendMOSTWaveSynthSetUp(m_synthesizer);
        }
    } else {
        trace.warning(sNextNoSet, m_instanceId);
    }
}
