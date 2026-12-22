/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1ERKS_=0x084442e8 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CIOControllerPresCtrl.h"

extern const CHBTraceInfo traceRequestIoctrl __asm__("d_09d01944");
extern const char threadName[] __asm__("s_096a5b80");
extern const char textCannotOpen[] __asm__("s_096a5ba8");
extern const char textWritten[] __asm__("s_096a5bdc");
extern const char textCannotClose[] __asm__("s_096a5c1c");

struct SIoctrlFrame {
    unsigned char m_domain;
    unsigned char m_reserved;
    unsigned char m_opType;
    unsigned char m_id;
    char m_data[18];
};

void CIOControllerPresCtrl::requestIoctrl(const unsigned char &domain, const unsigned char &opType,
                                          const unsigned char &id, const CPersistenceData &data)
{
    CHBTrace trace(&traceRequestIoctrl);
    CPersistenceData empty;
    if (m_thread.m_id == CHBThreadHandle::NONE) {
        subscribe();
        m_thread.m_id = CIOControllerWorkerThread::start(threadName);
    }
    if (!m_ipc.isOpen() && !m_ipc.open(devicePath, 2)) {
        CPersistenceData data;
        responseIoctrl(domain, opType, id, 6, data);
        trace.error(textCannotOpen, devicePath);
        return;
    }
    SIoctrlFrame frame;
    frame.m_domain = domain;
    frame.m_reserved = 0;
    frame.m_opType = opType;
    frame.m_id = id;
    for (signed char i = 0; i < 18; i++) {
        if (i < data.size())
            frame.m_data[i] = data.at(i);
        else
            frame.m_data[i] = 0;
    }
    int written = m_ipc.write(&frame, sizeof(frame), 2000);
    if (written != sizeof(frame)) {
        trace.error(textWritten, written, sizeof(frame));
        responseIoctrl(domain, opType, id, 6, empty);
    } else if (!m_ipc.close()) {
        trace.error(textCannotClose, devicePath);
        responseIoctrl(domain, opType, id, 6, empty);
    }
}
