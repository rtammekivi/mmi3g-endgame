/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBFileLogC1ERK9CHBString=0x08f6f230 _ZN10CHBFileLogD1Ev=0x08f6ef44 _ZN12CHBEZPlusNetD0Ev=0x083c5708 _ZN12CHBEZPlusNetD1Ev=0x083c57cc _ZN17CBrowserReadEventC1Ev=0x083a4870 _ZN17CBrowserReadEventD1Ev=0x083a487e _ZN18CBrowserConnectionC1Ev=0x0839b20c _ZN20CBrowserConnectEventC1Eii=0x083a4928 _ZN20CBrowserConnectEventD1Ev=0x083a493a _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV12CHBEZPlusNet=0x094f3f88 _ZdlPv=0x0807e414 close=0x0804d12c memcpy=0x08049910 __get_errno_ptr=0x0804acc0 strerror=0x080491bc ioctl=0x08048eac socket=0x0804c380 setsockopt=0x08049478 bind=0x08049360 select=0x08049f30 send=0x0804be94 recv=0x0804b6b4 sendto=0x0804ad4c recvfrom=0x0804b740 htons=0x0804c6ac ntohs=0x0804b9e0 */
#include "CHBEZPlusNet.h"

extern const char s_file[] __asm__("s_094f40c8");
extern const char s_open[] __asm__("s_094f40dc");
extern const char s_opened[] __asm__("s_094f40f8");
extern const char s_canReadWrite[] __asm__("s_094f4118");
extern const char s_write[] __asm__("s_094f4144");
extern const char s_writeError[] __asm__("s_094f4170");
extern const char s_logName[] __asm__("s_094f41b8");
extern const char s_writeStart[] __asm__("s_094f3fdc");
extern const char s_writeEnd[] __asm__("s_094f3fd0");
extern const char s_openUdp[] __asm__("s_094f41c0");
extern const char s_sendUdp[] __asm__("s_094f4238");
extern const char s_receiveUdp[] __asm__("s_094f4278");
extern const char s_inList[] __asm__("s_094f42a0");
extern const char s_connectFailed[] __asm__("s_094f42d0");
extern const char s_wrongState[] __asm__("s_094f4308");
extern const char s_notInList[] __asm__("s_094f435c");
extern const char s_close[] __asm__("s_094f439c");
extern const char s_removeReading[] __asm__("s_094f43bc");
extern const char s_closeNoReading[] __asm__("s_094f43fc");
extern const char s_removeConnecting[] __asm__("s_094f4448");
extern const char s_closeNoConnecting[] __asm__("s_094f448c");
extern const char s_readBusy[] __asm__("s_094f44d8");
extern const char s_read[] __asm__("s_094f4528");
extern const char s_selectError[] __asm__("s_094f4568");
extern const char s_readTimeout[] __asm__("s_094f45a0");
extern const char s_alreadyReading[] __asm__("s_094f45f0");
extern const char s_readNoList[] __asm__("s_094f4624");
extern const char s_readError[] __asm__("s_094f466c");
extern const char s_readDone[] __asm__("s_094f4690");
extern const char s_readStart[] __asm__("s_094f4020");
extern const char s_readEnd[] __asm__("s_094f4014");
extern const char s_connect[] __asm__("s_094f46bc");
extern const char s_addressFormat[] __asm__("s_094f46e8");
extern const char s_addressOverflow[] __asm__("s_094f46f4");
extern const char s_alreadyConnecting[] __asm__("s_094f471c");
extern const char s_connectNoList[] __asm__("s_094f4754");

extern const CHBTraceInfo traceLog __asm__("d_09cd9bbc");
extern const CHBTraceInfo traceUdp __asm__("d_09cd9bc8");
extern const CHBTraceInfo traceOpen __asm__("d_09cd9bd4");
extern const CHBTraceInfo traceTcp __asm__("d_09cd9be0");
extern const CHBTraceInfo traceConnection __asm__("d_09cd9bec");

struct timeval {
    long tv_sec;
    long tv_usec;
};

struct fd_set {
    int fds_bits[8];
};

struct linger {
    int l_onoff;
    int l_linger;
};

struct sockaddr_in {
    unsigned char sin_len;
    unsigned char sin_family;
    unsigned short sin_port;
    unsigned sin_addr;
    char sin_zero[8];
};

#define NFDBITS 32U
#define FD_SET(n, p) ((p)->fds_bits[(n) / NFDBITS] |= (1 << ((n) % NFDBITS)))
#define FD_ISSET(n, p) (((p)->fds_bits[(n) / NFDBITS] >> ((n) % NFDBITS)) & 1)
#define FD_ZERO(p) clearMemory(p, 0, sizeof(*(p)))
#define EAGAIN 11
#define errno (*__get_errno_ptr())

extern "C" {
int *__get_errno_ptr();
char *strerror(int error);
int close(int file);
int ioctl(int file, unsigned request, ...);
int socket(int domain, int type, int protocol);
int setsockopt(int socket, int level, int option, const void *value, unsigned length);
int bind(int socket, const void *address, unsigned length);
int select(int count, fd_set *readable, fd_set *writable, fd_set *failed, struct timeval *timeout);
int send(int socket, const void *data, unsigned length, int flags);
int recv(int socket, void *data, unsigned length, int flags);
int sendto(int socket, const void *data, unsigned length, int flags, const void *address, unsigned addressLength);
int recvfrom(int socket, void *data, unsigned length, int flags, void *address, unsigned *addressLength);
unsigned short htons(unsigned short value);
unsigned short ntohs(unsigned short value);
}

void *copyMemory(void *target, const void *source, unsigned size) __asm__("memcpy");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *clearMemory(void *target, int value, unsigned size) __asm__("FUN_0804b7cc");
void *operator new(unsigned size) __asm__("FUN_0807e738");

class CBrowserReadEvent {
public:
    CBrowserReadEvent();
    ~CBrowserReadEvent();
    void post() __asm__("FUN_083c5ac0");

private:
    int m_0;
};

class CBrowserConnectEvent {
public:
    CBrowserConnectEvent(int socket, int queue);
    ~CBrowserConnectEvent();
    void post() __asm__("FUN_083c5e74");

private:
    int m_0[2];
};

int CHBEZPlusNet::openTcp(int domain)
{
    CHBTrace trace(&traceOpen);
    trace.info(s_open, domain);
    if (domain == 6)
        return -1;
    int file = socket(2, 1, 0);
    if (file == -1)
        return -1;
    struct linger option;
    option.l_onoff = 0;
    option.l_linger = 0;
    if (setsockopt(file, 0xffff, 0x80, &option, sizeof(option))) {
        close(file);
        return -1;
    }
    trace.info(s_opened, file);
    return file;
}

int CHBEZPlusNet::canReadWriteTcp(int socket, int direction)
{
    CHBTrace trace(&traceTcp);
    trace.info(s_canReadWrite, socket, direction);
    struct timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 10000;
    fd_set readable;
    FD_ZERO(&readable);
    FD_SET(socket, &readable);
    int result;
    switch (direction) {
    case 1:
        result = select(socket + 1, &readable, 0, 0, &timeout);
        if (result != 1)
            return result;
        return 1;
    case 2:
        result = select(socket + 1, 0, &readable, 0, &timeout);
        if (result != 1)
            return result;
        return 2;
    default:
        fd_set writable;
        FD_ZERO(&writable);
        FD_SET(socket, &writable);
        result = select(socket + 1, &readable, &writable, 0, &timeout);
        if (result <= 0)
            return result;
        if (result == 2)
            return 3;
        if (FD_ISSET(socket, &readable))
            return 1;
        return 2;
    }
}

int CHBEZPlusNet::writeTcp(int socket, const char *data, int length)
{
    {
        CHBTrace trace(&traceTcp);
        trace.info(s_write, socket, length);
    }
    if (!data)
        hbAssertFailed(497, s_file);
    int result = send(socket, data, length, 0);
    if (result == -1) {
        CHBTrace trace(&traceTcp);
        int &error = errno;
        trace.error(s_writeError, socket, strerror(error));
        if (error == EAGAIN)
            return -2;
        return -1;
    }
    CHBTrace log(&traceLog);
    if (log.isEnabled(8)) {
        if (!m_log)
            m_log = new CHBFileLog(CHBString(s_logName));
        if (length > 0 && m_log) {
            m_log->write(s_writeStart, 55, 1);
            m_log->write(data, length, 0);
            m_log->write(s_writeEnd, 12, 0);
        }
    }
    return result;
}

int CHBEZPlusNet::openUdp(int domain)
{
    CHBTrace trace(&traceUdp);
    trace.info(s_openUdp, domain);
    int file = socket(2, 2, 0);
    if (file == -1)
        return -1;
    int enabled = 1;
    if (ioctl(file, 0x8004667e, &enabled)) {
        close(file);
        return -1;
    }
    struct sockaddr_in address;
    address.sin_family = 2;
    address.sin_port = 0;
    address.sin_addr = 0;
    if (bind(file, &address, sizeof(address))) {
        close(file);
        return -1;
    }
    return file;
}

int CHBEZPlusNet::sendUdp(int socket, const char *data, int length, const CBrowserAddress *address, int port)
{
    CHBTrace trace(&traceUdp);
    if ((!address && (hbAssertFailed(608, s_file), 1)) || (!data && (hbAssertFailed(608, s_file), 1)))
        return -1;
    const unsigned char *bytes = address->m_bytes;
    trace.info(s_sendUdp, socket, length, bytes[0], bytes[1], bytes[2], bytes[3], port);
    struct sockaddr_in target;
    target.sin_family = 2;
    copyMemory(&target.sin_addr, bytes, 4);
    target.sin_port = htons(port);
    int result = sendto(socket, data, length, 0, &target, sizeof(target));
    if (result == -1) {
        if (errno == EAGAIN)
            return -2;
        return -1;
    }
    return result;
}

int CHBEZPlusNet::receiveUdp(int socket, char *data, int length, CBrowserAddress *address, int *port)
{
    CHBTrace trace(&traceUdp);
    trace.info(s_receiveUdp, socket, length);
    if ((!data && (hbAssertFailed(651, s_file), 1)) || (!address && (hbAssertFailed(651, s_file), 1)) ||
        (!port && (hbAssertFailed(651, s_file), 1)))
        return -1;
    struct sockaddr_in source;
    unsigned size = sizeof(source);
    int result = recvfrom(socket, data, length, 0, &source, &size);
    if (result == -1) {
        if (errno == EAGAIN)
            return -2;
        return -1;
    }
    address->m_length = 4;
    copyMemory(address->m_bytes, &source.sin_addr, 4);
    *port = ntohs(source.sin_port);
    return result;
}

int CHBEZPlusNet::findConnection(int socket)
{
    if (!m_connecting)
        return 0;
    for (int i = 0; i < m_connecting->count(); i++) {
        if (socket == (*m_connecting)[i].m_socket)
            return i;
    }
    return -1;
}

int CHBEZPlusNet::isTcpConnected(int socket)
{
    CHBTrace trace(&traceTcp);
    if (!m_connectingMutex) {
        hbAssertFailed(215, s_file);
        return -1;
    }
    {
        CBrowserGuard guard(m_connectingMutex);
        int index = findConnection(socket);
        if (index != -1) {
            if ((*m_connecting)[index].m_state == 0) {
                trace.info(s_inList, socket);
                return -3;
            }
            if ((*m_connecting)[index].m_state == 2) {
                trace.warning(s_connectFailed, socket);
                return -1;
            }
            trace.error(s_wrongState, socket);
            return -1;
        }
    }
    struct timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 10000;
    fd_set writable;
    FD_ZERO(&writable);
    FD_SET(socket, &writable);
    int result = select(socket + 1, 0, &writable, 0, &timeout);
    trace.info(s_notInList, socket, result);
    return result;
}

int CHBEZPlusNet::isReading(int socket)
{
    if (!m_reading || !m_readingMutex)
        return 0;
    CBrowserGuard guard(m_readingMutex);
    for (int i = 0; i < m_reading->count(); i++) {
        if (socket == (*m_reading)[i])
            return 1;
    }
    return 0;
}

void CHBEZPlusNet::closeTcp(int socket)
{
    CHBTrace trace(&traceConnection);
    trace.info(s_close, socket);
    if (m_reading && m_readingMutex) {
        CBrowserGuard guard(m_readingMutex);
        int index = m_reading->indexOf(socket);
        if (index != -1) {
            trace.info(s_removeReading, socket, index);
            m_reading->remove(index, index);
        }
    } else {
        trace.error(s_closeNoReading, m_reading, m_readingMutex);
    }
    if (m_connecting && m_connectingMutex) {
        CBrowserGuard guard(m_connectingMutex);
        int index = findConnection(socket);
        if (index != -1) {
            trace.info(s_removeConnecting, socket, index);
            m_connecting->remove(index, index);
        }
    } else {
        trace.error(s_closeNoConnecting, m_connecting, m_connectingMutex);
    }
    close(socket);
}

CHBEZPlusNet::~CHBEZPlusNet()
{
    if (m_reading) {
        if (m_readingMutex) {
            CBrowserGuard guard(m_readingMutex);
            m_reading->resize(0);
            m_reading = 0;
        } else {
            m_reading->resize(0);
            m_reading = 0;
        }
    }
    if (m_connecting) {
        if (m_connectingMutex) {
            CBrowserGuard guard(m_connectingMutex);
            m_connecting->clear();
            m_connecting = 0;
        } else {
            m_connecting->clear();
            m_connecting = 0;
        }
    }
    delete m_log;
}

int CHBEZPlusNet::readTcp(int socket, char *data, int length)
{
    int result = -1;
    int received = 0;
    if (!data) {
        hbAssertFailed(369, s_file);
    } else {
        CHBTrace trace(&traceTcp);
        if (isReading(socket)) {
            trace.info(s_readBusy, socket, length);
            return -3;
        }
        trace.info(s_read, socket, length);
        fd_set readable;
        FD_ZERO(&readable);
        FD_SET(socket, &readable);
        struct timeval timeout;
        timeout.tv_sec = 0;
        timeout.tv_usec = 0;
        switch (select(socket + 1, &readable, 0, 0, &timeout)) {
        case -1:
            trace.warning(s_selectError, socket);
            break;
        case 0: {
            trace.info(s_readTimeout, socket);
            if (m_reading && m_readingMutex) {
                CBrowserGuard guard(m_readingMutex);
                if (m_reading->indexOf(socket) == -1)
                    m_reading->append(socket);
                else
                    trace.warning(s_alreadyReading, socket);
            } else {
                trace.error(s_readNoList, m_reading, m_readingMutex);
            }
            CBrowserReadEvent event;
            event.post();
            result = -3;
            break;
        }
        default:
            if (FD_ISSET(socket, &readable)) {
                received = recv(socket, data, length, 0);
                if (received == -1) {
                    result = errno == EAGAIN ? -2 : -1;
                    trace.warning(s_readError, strerror(errno), result);
                } else {
                    trace.info(s_readDone, received, length);
                    result = received;
                }
            }
            break;
        }
    }
    CHBTrace log(&traceLog);
    if (log.isEnabled(8) && received > 0) {
        if (!m_log)
            m_log = new CHBFileLog(CHBString(s_logName));
        if (m_log) {
            m_log->write(s_readStart, 54, 1);
            m_log->write(data, received, 0);
            m_log->write(s_readEnd, 11, 0);
        }
    }
    return result;
}

int CHBEZPlusNet::connectTcp(int socket, const CBrowserAddress *address, int port)
{
    CHBTrace trace(&traceConnection);
    if (!address) {
        hbAssertFailed(314, s_file);
    } else if (m_connecting && m_connectingMutex) {
        CBrowserGuard guard(m_connectingMutex);
        if (findConnection(socket) == -1) {
            trace.info(s_connect, socket);
            CBrowserConnection connection;
            connection.m_socket = socket;
            if (!connection.m_address.format(s_addressFormat, address->m_bytes[0], address->m_bytes[1],
                                             address->m_bytes[2], address->m_bytes[3]))
                trace.info(s_addressOverflow);
            connection.m_port = port;
            connection.m_state = 0;
            m_connecting->append(connection);
            CBrowserConnectEvent event(socket, m_queue);
            event.post();
            return -3;
        }
        trace.warning(s_alreadyConnecting, socket);
        return -3;
    } else {
        trace.error(s_connectNoList, m_connecting, m_connectingMutex);
    }
    return -1;
}
