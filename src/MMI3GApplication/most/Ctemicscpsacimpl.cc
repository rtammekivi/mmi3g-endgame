/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN21CtemicscpEventHandlerC2EPKc=0x08182f60 _ZN21CtemicscpEventHandlerD2Ev=0x08182f1c _ZTV16Ctemicscpsacimpl=0x09727980 _ZN16CtemicscpsacimplC1Ev=0x089ece84 _ZN16CtemicscpsacimplD1Ev=0x089ecdac _ZN16CtemicscpsacimplD0Ev=0x089eccd8 _ZN16CtemicscpSACStubC2Ev=0x089edbf8 _ZN16CtemicscpSACStubD2Ev=0x089edc38 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN17CSACEventReceiverC2Ev=0x089ece60 _ZN17CSACEventReceiverD2Ev=0x089ecc9c _ZN9CtemicSacC1EPKci=0x0923a8e8 _ZN9CHBThreadC1EPKci=0x08c77d14 _ZN9CHBThreadD1Ev=0x08c779a4 _ZN12CtemicSACJobC1Ev=0x089ecfd0 _ZN13CSACReadEventC1Ev=0x089ed070 */
#include "Ctemicscpsacimpl.h"

extern const char openCalled[] __asm__("s_097279f8");
extern const char readerThread[] __asm__("s_09727a1c");
extern const char eventReceived[] __asm__("s_09727a2c");

int Ctemicscpsacimpl::mapResult(unsigned result)
{
    int code = 11;
    switch (result) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    case 9:
        return 9;
    case 10:
        return 10;
    case 11:
        return 11;
    }
    return code;
}

void Ctemicscpsacimpl::requestOpen(const CHBString &device)
{
    CHBTrace trace(&sacServiceTrace);
    trace.info(openCalled, device.c_str());
    int result = 0;
    if (!m_sac) {
        m_sac = new CtemicSac(device.c_str(), 0);
        if (m_sac) {
            if (!m_thread) {
                m_thread = new CHBThread(readerThread, 1);
                if (m_thread) {
                    m_job = new CtemicSACJob;
                    if (m_job) {
                        m_job->setSac(m_sac);
                        m_thread->add(m_job);
                    } else {
                        result = 3;
                    }
                }
            }
        }
        if (!m_sac)
            result = 3;
    }
    responseOpen(result);
}

void Ctemicscpsacimpl::requestSend(const CHBString &data, int sequence)
{
    CHBTrace trace(&sacServiceTrace);
    unsigned written = 3;
    if (m_sac)
        written = m_sac->write(data.c_str(), hbStrlen(data.c_str()));
    responseSend(mapResult(written), data, sequence);
}

void Ctemicscpsacimpl::requestClose()
{
    unsigned closed = 0;
    CHBTrace trace(&sacServiceTrace);
    if (m_sac)
        closed = m_sac->close();
    else
        responseClose(3);
    responseClose(mapResult(closed));
}

void Ctemicscpsacimpl::processEvent(const CSACMessageEvent &event)
{
    CHBTrace trace(&sacServiceTrace);
    const CSACReadData &data = event.m_data;
    trace.info(eventReceived, data.text.c_str(), data.sac, m_sac);
    if (m_sac == data.sac)
        onMessage(data);
}

Ctemicscpsacimpl::Ctemicscpsacimpl()
    : m_sac(0), m_thread(0)
{
    open();
}

Ctemicscpsacimpl::~Ctemicscpsacimpl()
{
    if (m_thread) {
        m_thread->stop();
        m_thread->join();
        delete m_thread;
        m_thread = 0;
    }
    if (m_sac) {
        delete m_sac;
        m_sac = 0;
    }
}
