/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 memcpy=0x08049910 sprintf=0x0804bf58 strerror=0x080491bc __get_errno_ptr=0x0804acc0 pthread_attr_init=0x08049210 pthread_attr_setinheritsched=0x0804aa58 pthread_attr_setschedpolicy=0x0804caf0 pthread_attr_getschedparam=0x0804d164 pthread_attr_setschedparam=0x0804ce8c pthread_create=0x0804914c ipcOpen=0x093bd108 ipcRead=0x093bd184 ipcWrite=0x093bd30c ipcWaitException=0x093bd510 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBIpcProtocol.h"
#include "CHBTrace.h"

#define errno (*__get_errno_ptr())

struct ThreadAttributes {
    int m_0[19];
};

struct SchedulingParameter {
    int m_priority;
    int m_4[9];
};

extern "C" {
int *__get_errno_ptr() __attribute__((const));
void *memcpy(void *to, const void *from, unsigned size);
int sprintf(char *text, const char *format, ...);
char *strerror(int error);
int pthread_attr_init(ThreadAttributes *attributes);
int pthread_attr_setinheritsched(ThreadAttributes *attributes, int mode);
int pthread_attr_setschedpolicy(ThreadAttributes *attributes, int policy);
int pthread_attr_getschedparam(const ThreadAttributes *attributes, SchedulingParameter *parameter);
int pthread_attr_setschedparam(ThreadAttributes *attributes, const SchedulingParameter *parameter);
int pthread_create(int *thread, const ThreadAttributes *attributes, void *(*start)(CHBIpcProtocol *), void *argument);
int ipcOpen(const char *device, int flags);
int ipcRead(int handle, void *data, int size);
int ipcWrite(int handle, const void *data, int size);
}

void hbSleep(int milliseconds) __asm__("FUN_08080784");
const char *ipcDevicePrefix() __asm__("FUN_092176c4");

enum {
    SUCCESS = 0,
    NO_MEMORY = 1,
    FAILED = 2
};

enum {
    EINTR = 4,
    ENOMEM = 12
};

enum {
    EXPLICIT_SCHEDULING = 2,
    ROUND_ROBIN = 2
};

extern const CHBTraceInfo traceReceiveThread __asm__("d_09da9e44");
extern const CHBTraceInfo traceStartThread __asm__("d_09da9e50");
extern const CHBTraceInfo traceTransmitFrame __asm__("d_09da9e5c");
extern const CHBTraceInfo traceInit __asm__("d_09da9e68");
extern const char textInterrupted[] __asm__("s_09a297a8");
extern const char textWriteError[] __asm__("s_09a297f4");
extern const char textNoThread[] __asm__("s_09a2983c");
extern const char textDevice[] __asm__("s_09a29874");
extern const char textStartReceive[] __asm__("s_09a2987c");
extern const char textStartTransmit[] __asm__("s_09a298a4");
extern const char textNotOpened[] __asm__("s_09a298d0");
extern const char textNoListener[] __asm__("s_09a29908");
extern const char textReadError[] __asm__("s_09a29934");
extern const char textWrongCounter[] __asm__("s_09a29970");
extern const char textRetriesFailed[] __asm__("s_09a299bc");
extern const char textNoEndMark[] __asm__("s_09a299f8");
extern const char textAbortFailed[] __asm__("s_09a29a44");
extern const char textFragmentFailed[] __asm__("s_09a29a78");

static inline int isPresent(int value)
{
    return value != 0;
}

static inline int isLess(int value, int limit)
{
    return value < limit;
}

void CHBIpcProtocol::transmitFrame(unsigned char *frame, int size, unsigned char header)
{
    CHBTrace trace(&traceTransmitFrame);
    if (frame) {
        frame[0] = m_transmitCounter++;
        frame[1] = header;
        for (;;) {
            if (ipcWrite(m_channel, frame, size) == -1) {
                int error = errno;
                if (error == ENOMEM) {
                    hbSleep(10);
                    continue;
                } else if (error == EINTR) {
                    trace.info(textInterrupted);
                    continue;
                } else {
                    trace.error(textWriteError, strerror(error));
                }
            }
            break;
        }
    }
}

int CHBIpcProtocol::startThread(void *(*thread)(CHBIpcProtocol *), int priority, void *argument)
{
    CHBTrace trace(&traceStartThread);
    ThreadAttributes attributes;
    SchedulingParameter parameter;
    int id = 0;
    pthread_attr_init(&attributes);
    pthread_attr_setinheritsched(&attributes, EXPLICIT_SCHEDULING);
    pthread_attr_setschedpolicy(&attributes, ROUND_ROBIN);
    pthread_attr_getschedparam(&attributes, &parameter);
    parameter.m_priority = priority;
    pthread_attr_setschedparam(&attributes, &parameter);
    int result;
    do {
        result = pthread_create(&id, &attributes, thread, argument);
        errno = result;
    } while (result == EINTR);
    if (errno != 0)
        trace.error(textNoThread);
    return id;
}

int CHBIpcProtocol::init(int channel, int frameSize, CHBIpcProtocolClient *client, const int transmitPriority,
                         int receivePriority)
{
    CHBTrace trace(&traceInit);
    int result = NO_MEMORY;
    m_client = client;
    m_frameSize = frameSize;
    if (client) {
        char device[100];
        sprintf(device, textDevice, ipcDevicePrefix(), channel);
        m_channel = ipcOpen(device, 0x2002);
        if (m_channel != -1) {
            trace.info(textStartReceive, receivePriority);
            m_receiveThread = startThread(receiveThread, receivePriority, this);
            trace.info(textStartTransmit, transmitPriority);
            m_transmitThread = startThread(transmitThread, transmitPriority, this);
            result = SUCCESS;
        } else {
            trace.error(textNotOpened);
        }
    } else {
        trace.error(textNoListener);
    }
    return result;
}

void *CHBIpcProtocol::receiveThread(CHBIpcProtocol *protocol)
{
    CHBTrace trace(&traceReceiveThread);
    unsigned char frame[256];
    int counter = -1;
    if (!protocol)
        return 0;
    for (;;) {
        int size = ipcRead(protocol->m_channel, frame, 254);
        if (size == -1) {
            trace.error(textReadError, strerror(errno));
            hbSleep(1000);
            continue;
        }
        if (counter >= 0) {
            if (counter == 255)
                counter = -1;
            if (counter + 1 != frame[0])
                trace.error(textWrongCounter, frame[0], counter + 1);
        }
        counter = frame[0];
        int position = 2;
        unsigned char count = frame[1] & 0x7f;
        int hasFragment = frame[1] & 0x80;
        while (isPresent(count) & isLess(position, size)) {
            int isFailed = 0;
            unsigned char length = frame[position++];
            if (frame[position + length] == 0xfa && frame[position + length + 1] == 0xde) {
                unsigned char retries = 0;
                int result = protocol->m_client->onReceived(0, length, &frame[position]);
                while (result) {
                    hbSleep(1);
                    if (++retries == 50) {
                        trace.error(textRetriesFailed);
                        isFailed = 1;
                        break;
                    }
                    result = protocol->m_client->onReceived(0, length, &frame[position]);
                }
                position += length + 2;
                count--;
            } else {
                trace.error(textNoEndMark);
                isFailed = 1;
            }
            if (isFailed == 1) {
                if (protocol->m_client->onReceived(2, 0, 0))
                    trace.error(textAbortFailed);
                position = size;
            }
        }
        if (hasFragment) {
            unsigned char length = frame[position++];
            if (protocol->m_client->onReceived(1, length, &frame[position]))
                trace.error(textFragmentFailed);
        }
    }
}

CHBIpcTelegram *CHBIpcProtocol::firstTelegram(int waitMode)
{
    CHBIpcTelegram *telegram = 0;
    m_mutex.lock();
    if (m_telegrams.count())
        telegram = m_telegrams.at(0);
    m_mutex.unlock();
    if (waitMode == 0 & telegram == 0)
        m_semaphore.wait(-1);
    return telegram;
}

void CHBIpcProtocol::removeFirstTelegram()
{
    m_mutex.lock();
    if (m_telegrams.count()) {
        CHBIpcTelegram *telegram = m_telegrams.at(0);
        if (telegram)
            delete telegram;
        m_telegrams.remove(0, 0);
    }
    m_mutex.unlock();
}

int CHBIpcProtocol::enqueue(unsigned short size, unsigned char *data, int isUrgent)
{
    int result = FAILED;
    m_mutex.lock();
    if (isUrgent == 1 || m_maxTelegrams > m_telegrams.count()) {
        CHBIpcTelegram *telegram = new CHBIpcTelegram();
        if (telegram) {
            telegram->m_data = data;
            telegram->m_size = size;
            m_telegrams.push(telegram);
            result = SUCCESS;
        }
    }
    m_mutex.unlock();
    m_semaphore.post();
    return result;
}
