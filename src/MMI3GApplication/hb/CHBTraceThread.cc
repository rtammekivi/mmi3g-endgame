/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV21CHBClassLoaderRequest=0x093d45e4 _ZN14CHBEventObjectC2Ev=0x08076060 _ZN12CHBArgumentsC1EPKci=0x0806c4e0 _ZN21CHBClassLoaderRequestC1EtPKci=0x0806c144 _ZTV15CHBStateRequest=0x093d4678 _ZN14CHBRequestBaseC2Ev=0x08082564 _ZN15CHBStateRequestC1Eti=0x0806cbdc _ZN15CHBStateMessageC1Eti=0x08092350 _ZTV14CHBTraceThread=0x093d47fc _ZN9CHBThreadC2EiiiPKvi=0x080758b0 _ZN9CHBThreadD2Ev=0x08075988 _ZN14CHBTraceThreadC1EiPK14CHBTraceConfigi=0x0806cf1c _ZN14CHBTraceThreadD1Ev=0x0806cfac _ZN14CHBTraceThreadD0Ev=0x0806cff8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 */
#pragma interface
#include "CHBString.h"

extern "C" unsigned strlen(const char *text);
void hbErrorLog(int code, int level, const char *format, ...) __asm__("FUN_08082e60");

class CHBEventObject {
public:
    CHBEventObject();
    virtual ~CHBEventObject();

private:
    int m_4[4];
};

class CHBArguments {
public:
    CHBArguments(const char *name, int count);
    ~CHBArguments();
    void add(const char *text) __asm__("FUN_0806c7b4");
    void append(const CHBString &text) __asm__("FUN_08064d54");

private:
    int m_0[5];
};

class CHBClassLoaderRequest : public CHBEventObject {
public:
    CHBClassLoaderRequest(unsigned short threadId, const char *name, int count);
    virtual ~CHBClassLoaderRequest();

private:
    unsigned short m_threadId;
    CHBArguments m_arguments;
};

CHBClassLoaderRequest::CHBClassLoaderRequest(unsigned short threadId, const char *name, int count)
    : m_threadId(threadId), m_arguments(name, count)
{
}

void CHBArguments::add(const char *text)
{
    if (text)
        append(CHBString(text));
}

class CHBRequestBase {
public:
    CHBRequestBase();
    virtual ~CHBRequestBase();
};

class CHBStateRequest : public CHBRequestBase {
public:
    CHBStateRequest(unsigned short threadId, int state);
    virtual ~CHBStateRequest();
    void notify(int state) __asm__("FUN_0806cca0");

private:
    unsigned short m_threadId;
    int m_state;
};

class CHBStateMessage {
public:
    CHBStateMessage(unsigned short threadId, int state);
    virtual ~CHBStateMessage();
    virtual void vf8();
    virtual void send();

private:
    int m_4[6];
};

CHBStateRequest::CHBStateRequest(unsigned short threadId, int state) : m_threadId(threadId), m_state(state)
{
}

void *operator new(__SIZE_TYPE__ size) throw();

void CHBStateRequest::notify(int state)
{
    CHBStateMessage *message = new CHBStateMessage(m_threadId, state);
    message->send();
}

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
    void setTarget(int target) __asm__("FUN_0807a540");
    void configure(int level, int mask, int enable) __asm__("FUN_0807b40c");

    int m_0[2];
    CHBTraceSink *m_sink;
    int m_12[12];
    int m_flags;
};

CHBTracer *hbTracer() __asm__("FUN_0807a430");
void hbSetTraceThread(int thread) __asm__("FUN_0807004c");
void hbSetTraceLevel(int level) __asm__("FUN_08081ba0");
extern const char mainProcess[] __asm__("d_09a6b3b0");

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

CHBTraceThread::~CHBTraceThread()
{
    hbSetTraceThread(0);
    m_sink->close();
    m_tracer->m_sink = 0;
    m_tracer->m_flags = 0;
}

class CHBIODevice {
public:
    int open(const char *path, int mode) __asm__("FUN_0807ff70");
    void close() __asm__("FUN_0808001c");
    int write(const void *data, int size, int timeout) __asm__("FUN_0808017c");

private:
    int m_0[3];
};

extern const char traceRegister[] __asm__("s_093d4838");
extern const char removeCommand[] __asm__("s_093d4850");
extern const char removeFailed[] __asm__("s_093d4854");

class CHBTraceDevice {
public:
    void close() __asm__("FUN_0806d108");

private:
    int m_0;
    int m_registered;
    CHBIODevice m_device;
    const char *m_name;
};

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
