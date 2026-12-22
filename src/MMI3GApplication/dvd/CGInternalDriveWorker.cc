/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CGInternalDriveEventC1Ei=0x083d03a0 _ZN20CGInternalDriveEventD1Ev=0x083cff50 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGInternalDriveControl.h"

extern const char s_deleted[] __asm__("s_094f7a6c");
extern const char s_deleteError[] __asm__("s_094f7aa0");
extern const char s_closed[] __asm__("s_094f7aec");
extern const char s_closeError[] __asm__("s_094f7b10");
extern const char s_connected[] __asm__("s_094f7b3c");
extern const char s_created[] __asm__("s_094f7b50");
extern const char s_createError[] __asm__("s_094f7b74");

extern const CHBTraceInfo traceClose __asm__("d_09cd9f90");
extern const CHBTraceInfo traceOpen __asm__("d_09cd9f84");

int *errorNumber() __asm__("FUN_0804acc0");
#define errno (*errorNumber())

class CGInternalDriveQueue {
public:
    void send(const CGInternalDriveEvent &event) __asm__("FUN_08083618");
};

void sendInternalDriveEvent(const int &source, CGInternalDriveQueue &queue) __asm__("FUN_083cefe4");

void sendInternalDriveEvent(const int &source, CGInternalDriveQueue &queue)
{
    CGInternalDriveEvent event(source);
    queue.send(event);
}

void CGInternalDriveWorker::closeDevice()
{
    CHBTrace trace(&traceClose);
    if (m_device.control(0x8004050a, &m_notificationBuffer, sizeof(m_notificationBuffer), 0, m_timeout))
        trace.info(s_deleted);
    else
        trace.error(s_deleteError, errno);
    m_notificationBuffer = 0;
    if (m_device.close())
        trace.info(s_closed);
    trace.error(s_closeError);
}

int CGInternalDriveWorker::openDevice()
{
    int opened = 0;
    CHBTrace trace(&traceOpen);
    if (m_device.isOpen())
        closeDevice();
    if (m_device.open(m_configuration->m_deviceName.c_str(), 3)) {
        trace.info(s_connected, m_configuration->m_deviceName.c_str());
        int channel = 0;
        channel = m_configuration->m_channel;
        if (!m_notificationBuffer) {
            if (m_device.control(0xc0040509, &channel, sizeof(channel), 0, m_timeout)) {
                trace.info(s_created, channel);
                opened = 1;
                m_notificationBuffer = channel;
            } else {
                trace.error(s_createError, errno);
                closeDevice();
            }
        } else {
            opened = 1;
        }
    }
    return opened;
}
