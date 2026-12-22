/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN20CHBDeviceInputStreamC1ER11CHBIODevicei=0x0807c970 _ZN20CHBDeviceInputStreamD1Ev=0x0807c9b8 _ZN15CHBTraceRequestC1ER14CHBInputStream=0x0807b634 _ZN15CHBMemoryStreamC1Ej=0x0807dc60 _ZN15CHBMemoryStreamD1Ev=0x0807d524 strlen=0x0804cc08 */
#pragma interface
#include "CHBString.h"

extern "C" unsigned strlen(const char *text);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorLog(int thread, int level, const char *format, ...) __asm__("FUN_08082e60");

extern const char channelFile[] __asm__("s_093d4888");
extern const char tracePath[] __asm__("s_093d4874");
extern const char registerPath[] __asm__("s_093d4838");
extern const char makeCommand[] __asm__("s_093d4884");
extern const char cannotOpen[] __asm__("s_093d48a0");
extern const char cannotConnect[] __asm__("s_093d48c0");
extern const char readFailed[] __asm__("s_093d48e4");
extern const char writeFailed[] __asm__("s_093d4910");

class CHBIODevice {
public:
    int open(const char *path, int mode) __asm__("FUN_0807ff70");
    int close() __asm__("FUN_0808001c");
    int write(const void *data, int size, int timeout) __asm__("FUN_0808017c");
    int isOpen() const __asm__("FUN_08082e38");
    int error() const __asm__("FUN_08082e10");
    int control(unsigned command, void *data, int size, int *info, int timeout) __asm__("FUN_0808028c");

private:
    int m_0[3];
};

class CHBInputStream {
public:
    virtual ~CHBInputStream();
};

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
};

class CHBDeviceInputStream : public CHBInputStream {
public:
    CHBDeviceInputStream(CHBIODevice &device, int timeout);
    ~CHBDeviceInputStream();

private:
    int m_4[4];
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream(unsigned capacity);
    ~CHBMemoryStream();
    const char *data() const __asm__("FUN_0807d964");
    int size() const { return m_written; }

private:
    int m_8[2];
    int m_written;
    int m_read;
};

class CHBTraceRequest {
public:
    CHBTraceRequest(CHBInputStream &stream);

private:
    char m_type;
    unsigned m_length;
    int m_8;
    CHBMemoryStream m_payload;
};

struct CHBTraceReply {
    int m_type;
    CHBMemoryStream m_payload;
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBTraceReply &reply) __asm__("FUN_08079ebc");

class CHBTraceRequestHandler {
public:
    virtual void handle(CHBTraceRequest &request);
};

struct CHBTraceStatistics {
    CHBTraceStatistics &operator=(const CHBTraceStatistics &other) __asm__("FUN_0806d09c");

    unsigned short m_0[3];
};

extern const CHBTraceStatistics noStatistics __asm__("d_09a6b5e8");

class CHBTraceChannel {
public:
    int open() __asm__("FUN_0806d268");
    void read(int timeout) __asm__("FUN_0806d3a4");
    void write(const CHBTraceReply &reply) __asm__("FUN_0806d45c");
    void statistics(CHBTraceStatistics &statistics) __asm__("FUN_0806d504");

private:
    int m_0;
    int m_open;
    CHBIODevice m_device;
    const char *m_name;
    CHBTraceRequestHandler *m_handler;
};

int CHBTraceChannel::open()
{
    int result = m_device.isOpen();
    if (!result) {
        CHBString path(tracePath);
        path.append(m_name);
        if (!m_device.open(path.c_str(), 3)) {
            if (m_device.open(registerPath, 2)) {
                CHBString command(makeCommand);
                command.append(m_name);
                const char *text = command.c_str();
                int written = m_device.write(text, strlen(text) + 1, -1);
                m_device.close();
                if (written > 0) {
                    int opened = m_device.open(path.c_str(), 3);
                    if (!opened) {
                        hbAssertFailed(97, channelFile);
                        hbErrorLog(0, 1, cannotOpen, m_device.error());
                    }
                    result = opened;
                }
            } else {
                hbErrorLog(0, 1, cannotConnect, m_device.error());
            }
        } else {
            result = 1;
        }
    }
    m_open = result;
    return result;
}

void CHBTraceChannel::read(int timeout)
{
    if (m_device.isOpen()) {
        CHBDeviceInputStream stream(m_device, timeout);
        CHBTraceRequest request(stream);
        if (m_device.error() == 0) {
            m_handler->handle(request);
        } else if (m_device.error() != 1 && m_device.error() == 3) {
            hbErrorLog(0, 2, readFailed);
            m_device.close();
            m_open = 0;
        }
    }
}

void CHBTraceChannel::write(const CHBTraceReply &reply)
{
    if (m_device.isOpen()) {
        CHBMemoryStream stream(reply.m_payload.size() + 4);
        stream << reply;
        if (m_device.write(stream.data(), stream.size(), -1) != stream.size()) {
            hbErrorLog(0, 2, writeFailed, m_device.error());
            m_device.close();
            m_open = 0;
        }
    }
}

void CHBTraceChannel::statistics(CHBTraceStatistics &statistics)
{
    int opened = 0;
    statistics = noStatistics;
    if (!m_device.isOpen())
        opened = m_device.open(registerPath, 1);
    if (m_device.isOpen()) {
        m_device.control(0x40060502, &statistics, sizeof(statistics), 0, -1);
        if (opened)
            m_device.close();
    }
}
