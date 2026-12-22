/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16CHBSocketTimeoutC1Ei=0x08c7ac98 memset=0x0804b7cc htons=0x0804c6ac inet_addr=0x0804a940 socket=0x0804c380 perror=0x080499f0 fcntl=0x0804cff8 setsockopt=0x08049478 bind=0x08049360 listen=0x0804cb28 select=0x08049f30 connect=0x0804baf8 __divdi3_i4=0x0804ab70 */
#include "CHBSocket.h"

enum {
    AF_INET = 2,
    SOCK_STREAM = 1,
    IPPROTO_TCP = 6,
    SOL_SOCKET = 0xffff,
    SO_REUSEADDR = 4,
    F_GETFL = 3,
    F_SETFL = 4,
    O_NONBLOCK = 0x80,
    DESCRIPTORS_PER_WORD = 32
};

struct InternetAddress {
    unsigned m_value __attribute__((packed, aligned(2)));
};

struct SocketAddress {
    unsigned char m_length;
    unsigned char m_family;
    unsigned short m_port;
    InternetAddress m_address;
    char m_zero[8];
};

struct DescriptorSet {
    void add(int descriptor) { m_bits[(unsigned)descriptor / DESCRIPTORS_PER_WORD] |= 1 << (unsigned)descriptor % DESCRIPTORS_PER_WORD; }

    int m_bits[8];
};

extern "C" {
void *memset(void *p, int value, unsigned size);
unsigned short htons(unsigned short value);
unsigned inet_addr(const char *text);
int socket(int family, int type, int protocol);
void perror(const char *text);
int fcntl(int descriptor, int command, ...);
int setsockopt(int socket, int level, int option, const void *value, unsigned size);
int bind(int socket, const SocketAddress *address, unsigned size);
int listen(int socket, int backlog);
int select(int count, DescriptorSet *read, DescriptorSet *write, DescriptorSet *error, SocketInterval *timeout);
int connect(int socket, const SocketAddress *address, unsigned size);
}
int hbGetErrno() __asm__("FUN_08081b5c");
unsigned long long hbClockTime(int id) __asm__("FUN_080807f0");
extern const char socketText[] __asm__("s_09807f48");

inline long long toNanoseconds(long long milliseconds)
{
    return milliseconds * 1000000;
}

CHBSocketTimeout::CHBSocketTimeout(int timeout) : m_started(0), m_remaining(toNanoseconds(timeout))
{
}

SocketInterval *CHBSocketTimeout::interval()
{
    if (m_remaining > 0) {
        if (m_started > 0) {
            unsigned long long now = hbClockTime(0);
            m_remaining -= now - m_started;
            if (m_remaining < 0)
                m_remaining = 0;
            m_started = now;
        } else
            m_started = hbClockTime(0);
    }
    m_interval.m_seconds = m_remaining / 1000000000;
    m_interval.m_microseconds = (unsigned)(m_remaining / 1000) % 1000000;
    return &m_interval;
}

void hbMakeSocketAddress(const CSocketAddress &address, SocketAddress &result)
{
    memset(&result, 0, sizeof result);
    result.m_family = address.m_family;
    result.m_port = htons(address.m_port);
    if (address.m_host)
        result.m_address.m_value = inet_addr(address.m_host);
}

int hbCreateSocket()
{
    int result = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (result == -1) {
        hbGetErrno();
        perror(socketText);
    }
    return result;
}

void hbSetSocketBlocking(int socket, int blocking)
{
    if (blocking) {
        int flags = fcntl(socket, F_GETFL, 0);
        fcntl(socket, F_SETFL, flags & ~O_NONBLOCK);
    } else {
        int flags = fcntl(socket, F_GETFL, 0);
        fcntl(socket, F_SETFL, flags | O_NONBLOCK);
    }
}

int hbBind(int socket, const CSocketAddress &address)
{
    SocketAddress local;
    int reuse = 1;
    setsockopt(socket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof reuse);
    hbMakeSocketAddress(address, local);
    return bind(socket, &local, sizeof local) != -1;
}

int hbListen(int socket, int backlog)
{
    return listen(socket, backlog) != -1;
}

int hbWaitConnection(int socket, int timeout)
{
    DescriptorSet descriptors;
    memset(&descriptors, 0, sizeof descriptors);
    descriptors.add(socket);
    CHBSocketTimeout limit(timeout);
    return select(socket + 1, &descriptors, 0, 0, limit.interval());
}

int hbWaitReadable(int socket, int timeout)
{
    DescriptorSet descriptors;
    memset(&descriptors, 0, sizeof descriptors);
    descriptors.add(socket);
    CHBSocketTimeout limit(timeout);
    return select(socket + 1, &descriptors, 0, 0, limit.interval());
}

int hbWaitWritable(int socket, int timeout)
{
    DescriptorSet descriptors;
    memset(&descriptors, 0, sizeof descriptors);
    descriptors.add(socket);
    CHBSocketTimeout limit(timeout);
    return select(socket + 1, 0, &descriptors, 0, limit.interval());
}

int hbConnect(int socket, const CSocketAddress &address)
{
    SocketAddress remote;
    hbMakeSocketAddress(address, remote);
    return connect(socket, &remote, sizeof remote) != -1;
}
