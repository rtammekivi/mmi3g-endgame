/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV14CHBTraceThread=0x08076178 _ZN9CHBThreadC2EiiiPKvi=0x0804dedc _ZN14CHBTraceThreadC1EiPK14CHBTraceConfigi=0x08048970 _ZN9CHBStringC1EPKc=0x08050088 _ZN9CHBStringD1Ev=0x0804fd4c _ZTV14CHBTraceDevice=0x08076194 _ZN14CHBTraceDeviceD0Ev=0x08048c14 _ZN14CHBTraceDeviceD1Ev=0x08048c6c _ZN11CHBIODeviceD1Ev=0x080568d4 _ZN16CHBTraceSinkBaseD2Ev=0x08050788 _ZdlPv=0x08054dcc */
#pragma interface
#include "CHBString.h"

extern "C" unsigned strlen(const char *text);
void hbErrorLog(int code, int level, const char *format, ...) __asm__("FUN_08059664");

class CHBThread {
public:
    CHBThread(int priority, int a, int b, const void *process, int stackSize);
    virtual ~CHBThread();

private:
    int m_4[19];
};

class CHBTraceSink {
public:
    virtual ~CHBTraceSink();
    virtual void vf8();
    virtual void vf12();
    virtual void close();
};

struct CHBTraceConfig {
    int m_level;
    int m_mask;
    int m_target;
    int m_flags;
    CHBTraceSink m_sink;
};

class CHBTracer {
public:
    void setTarget(int target) __asm__("FUN_08051304");
    void configure(int level, int mask, int enable) __asm__("FUN_08052204");

    int m_0[2];
    CHBTraceSink *m_sink;
    int m_12[12];
    int m_flags;
};

CHBTracer *hbTracer() __asm__("FUN_08051204");
void hbSetTraceThread(int thread) __asm__("FUN_08049db4");
void hbSetTraceLevel(int level) __asm__("FUN_080583d8");
extern const char mainProcess[] __asm__("d_08080504");

class CHBTraceThread : public CHBThread {
public:
    CHBTraceThread(int priority, const CHBTraceConfig *config, int thread);
    virtual ~CHBTraceThread();

private:
    CHBTraceSink *m_sink;
    CHBTracer *m_tracer;
};

CHBTraceThread::CHBTraceThread(int priority, const CHBTraceConfig *config, int thread)
    : CHBThread(priority, 0, 0, mainProcess, thread), m_sink(const_cast<CHBTraceSink *>(&config->m_sink)),
      m_tracer(hbTracer())
{
    hbSetTraceThread(thread);
    m_tracer->m_flags = config->m_flags;
    m_tracer->m_sink = m_sink;
    m_tracer->setTarget(config->m_target);
    m_tracer->configure(config->m_level, config->m_mask, 1);
    hbSetTraceLevel(4);
}

class CHBIODevice {
public:
    ~CHBIODevice();
    int open(const char *path, int mode) __asm__("FUN_080568f8");
    int close() __asm__("FUN_080569a4");
    int write(const void *data, int size, int timeout) __asm__("FUN_08056b04");

private:
    int m_0[3];
};

extern const char traceRegister[] __asm__("s_080761b4");
extern const char removeCommand[] __asm__("s_080761cc");
extern const char removeFailed[] __asm__("s_080761d0");

class CHBTraceSinkBase {
public:
    virtual void vf0();
    virtual ~CHBTraceSinkBase();
};

class CHBTraceDevice : public CHBTraceSinkBase {
public:
    virtual void vf0();
    virtual ~CHBTraceDevice();
    void close() __asm__("FUN_08048b5c");

private:
    int m_registered;
    CHBIODevice m_device;
    const char *m_name;
};

CHBTraceDevice::~CHBTraceDevice()
{
    m_device.close();
    close();
    m_name = 0;
}

void CHBTraceDevice::close()
{
    m_device.close();
    if (m_registered && m_device.open(traceRegister, 2)) {
        CHBString command(removeCommand);
        command.append(m_name);
        const char *text = command.c_str();
        if (m_device.write(text, strlen(text) + 1, -1) <= 0)
            hbErrorLog(0, 2, removeFailed, command.c_str());
        m_device.close();
    }
    m_registered = 0;
}
