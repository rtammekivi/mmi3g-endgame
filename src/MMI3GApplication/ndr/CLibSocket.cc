/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZTVN3Ndr10CLibSocketE=0x0992e998 _ZN3Ndr10CLibSocketC1Ev=0x08f54120 _ZN3Ndr10CLibSocketD1Ev=0x08f541c0 _ZN3Ndr10CLibSocketD0Ev=0x08f54278 _ZN13CClientSocketC1Eiii=0x08f55348 _ZN13CClientSocketD1Ev=0x08f55390 _ZN9CNdrMutexC1EPKc=0x08f5687c _ZN9CNdrMutexD1Ev=0x08f56968 _ZN18CNdrTelegramBufferC1Ei=0x08f58594 _ZN18CNdrTelegramBufferD1Ev=0x08f583c0 _ZdlPv=0x0807e414 _ZN3Ndr14CNdrConnectionC2Ev=0x08f58814 _ZN3Ndr14CNdrConnectionD2Ev=0x08f5882c _ZTV13CInfoXMessage=0x0992e528 _ZN13CInfoXMessageC1Ev=0x08f514c0 _ZN13CInfoXMessageD1Ev=0x08f51538 _ZN6CValueC1Ev=0x08f53860 _ZN6CValueC1Em=0x08f53550 _ZN6CValueC1El=0x08f535d0 _ZN6CValueC1EjPKvi=0x08f537e4 _ZN6CValueC1ERKS_=0x08f52770 _ZN6CValueD1Ev=0x08f51b00 _ZN12CNdrTelegramC1EiiiRK6CValue=0x08f57a38 _ZN12CNdrTelegramC1ERKS_=0x08f57c58 _ZN12CNdrTelegramC1EiPKc=0x08f57c80 _ZN12CNdrTelegramD1Ev=0x08f57ca4 */
#include "CLibSocket.h"
#include "ndrTrace.h"

void *hbAlloc(unsigned size) __asm__("FUN_0805e5e0");
void hbFree(void *memory) __asm__("FUN_0805e7a0");

extern const char sMutexName[] __asm__("s_0992e9dc");
extern const char sCloseFailed[] __asm__("s_0992e9e8");
extern const char sOpenFailed[] __asm__("s_0992ea04");
extern const char sNotSupported[] __asm__("s_0992ea34");
extern const char sBuildDate[] __asm__("s_0992ea68");
extern const char sWriteFailed[] __asm__("s_0992ea80");
extern const char sServerTooOld[] __asm__("s_0992ea94");
extern const char sLibraryTooOld[] __asm__("s_0992eacc");

namespace Ndr {

enum { MemorySize = 16384 };
enum { NotificationRead = 1, ReplyRead = 2 };
enum { ReadTelegram = 0, WriteTelegram = 1, NotificationTelegram = 2, VersionTelegram = 3 };

CLibSocket::CLibSocket()
    : m_mutex(sMutexName), m_isOpen(0), m_reserved(0), m_major(-1), m_minor(-1), m_date(0), m_memory(0), m_buffer(MemorySize), m_needsData(1), m_hasStamps(0)
{
    m_memory = (char *)hbAlloc(MemorySize);
}

CLibSocket::~CLibSocket()
{
    m_mutex.lock(-1);
    if (m_memory != 0)
        hbFree(m_memory);
    m_mutex.unlock();
}

int CLibSocket::close(int)
{
    int result = -1;
    if (m_socket.disconnect() >= 0)
        result = 0;
    else
        ndrTraceError(sCloseFailed);
    m_isOpen = 0;
    m_reserved = 0;
    return result;
}

int CLibSocket::open(const char *name)
{
    int result = -1;
    if (name == 0)
        return -1;
    if (m_isOpen == 0) {
        int descriptor = m_socket.open(name);
        if (descriptor < 0)
            ndrTraceError(sOpenFailed);
        else if (checkVersion(descriptor) == -1)
            CLibSocket::close(descriptor);
        else
            m_isOpen = 1;
        if (m_isOpen != 0)
            result = 0;
    } else {
        result = 0;
    }
    return result;
}

int CLibSocket::getLibraryVersion(int *major, int *minor, const char **date)
{
    *major = 2;
    *minor = 0;
    if (date != 0)
        *date = sBuildDate;
    return 0;
}

int CLibSocket::getServerVersion(int *major, int *minor, const char **date)
{
    *major = m_major;
    *minor = m_minor;
    if (date != 0)
        *date = m_date;
    return 0;
}

int CLibSocket::wait(int, int timeout)
{
    CNdrTelegram *telegram = 0;
    m_mutex.lock(-1);
    int index = m_buffer.findNotification(&telegram);
    m_mutex.unlock();
    if (index >= 0)
        return 1;
    return m_socket.waitForData(timeout);
}

int CLibSocket::readNotification(int, CInfoXMessage &message)
{
    int result = 0;
    int status = 0;
    message.setType(-1);
    m_mutex.lock(-1);
    CNdrTelegram *telegram = 0;
    int index = m_buffer.findNotification(&telegram);
    if (index < 0) {
        if (receive(0, &status)) {
            int state = -1;
            CNdrTelegram &next = m_buffer.next(&state);
            if (state >= 0) {
                CValue value;
                if (next.type() == 2) {
                    if (next.length() > 0)
                        value.import(next.length(), next.value());
                    message.setType(0);
                    message.setValue(value);
                    message.setId(next.id());
                    result = 1;
                } else {
                    CNdrTelegram *copy = new CNdrTelegram(next);
                    m_buffer.add(copy);
                    result = 2;
                }
            } else {
                m_needsData = 1;
            }
        }
    } else {
        CValue &value = message.value();
        if (telegram->length() >= 0) {
            value.import(telegram->length(), telegram->value());
            message.setType(0);
        } else {
            message.setType(-1);
        }
        message.setId(telegram->id());
        m_buffer.remove(index);
        result = 1;
    }
    if (status < 0) {
        m_needsData = 1;
        result = -1;
    }
    m_mutex.unlock();
    return result;
}

int CLibSocket::readReply(int, CInfoXMessage &message)
{
    int result = 0;
    int status = 0;
    message.setType(-1);
    m_mutex.lock(-1);
    CNdrTelegram *telegram = 0;
    int index = m_buffer.findReply(&telegram);
    if (index < 0) {
        if (receive(0, &status)) {
            int state = -1;
            CNdrTelegram &next = m_buffer.next(&state);
            if (state >= 0) {
                CValue value;
                if (next.type() != 2) {
                    if (next.length() >= 0) {
                        value.import(next.length(), next.value());
                        message.setType(0);
                    } else {
                        message.setType(-1);
                    }
                    message.setValue(value);
                    message.setId(next.id());
                    result = 2;
                } else {
                    CNdrTelegram *copy = new CNdrTelegram(next);
                    m_buffer.add(copy);
                    result = 1;
                }
            } else {
                m_needsData = 1;
            }
        }
    } else {
        CValue &value = message.value();
        if (telegram->length() >= 0) {
            value.import(telegram->length(), telegram->value());
            message.setType(0);
        } else {
            message.setType(-1);
        }
        message.setId(telegram->id());
        m_buffer.remove(index);
        result = 2;
    }
    m_mutex.unlock();
    return result;
}

CInfoXMessage CLibSocket::command(int descriptor, const CInfoXMessage &message)
{
    CInfoXMessage reply;
    CValue value(message.value());
    int type = message.type();
    int id = message.id();
    unsigned index = message.index();
    reply.setIndex(index);
    switch (type) {
    case 5:
        if (read(descriptor, id, value, 0) > 0) {
            reply.setType(6);
            reply.setValue(value);
        }
        reply.setId(id);
        break;
    case 1:
        if (write(descriptor, id, 0, value) >= 0)
            reply.setType(2);
        reply.setId(id);
        break;
    case 19:
        if (write(descriptor, id, 64, value) >= 0)
            reply.setType(20);
        reply.setId(id);
        break;
    case 33:
        if (write(descriptor, id, 96, value) >= 0)
            reply.setType(34);
        reply.setId(id);
        break;
    case 35:
        if (write(descriptor, id, 97, value) >= 0)
            reply.setType(36);
        reply.setId(id);
        break;
    case 9:
        if (write(descriptor, id, 48, value) >= 0)
            reply.setType(10);
        reply.setId(id);
        break;
    case 13:
        if (write(descriptor, id, 0x2000, value) >= 0)
            reply.setType(14);
        reply.setId(id);
        break;
    case 15:
        if (write(descriptor, id, 0x2001, value) >= 0)
            reply.setType(16);
        reply.setId(id);
        break;
    case 17: {
        CValue key(static_cast<unsigned long>(index));
        CValue record;
        record.reset(CValue::Record);
        record.append(1, key);
        record.append(2, value);
        if (write(descriptor, id, 0x4000, record) >= 0)
            reply.setType(18);
        reply.setId(id);
        break;
    }
    case 37:
        if (write(descriptor, id, 112, value) >= 0)
            reply.setType(38);
        reply.setId(id);
        break;
    case 39:
        if (write(descriptor, id, 113, value) >= 0)
            reply.setType(40);
        reply.setId(id);
        break;
    case 41:
        if (write(descriptor, id, 114, value) >= 0)
            reply.setType(42);
        reply.setId(id);
        break;
    case 7: {
        CValue key(static_cast<unsigned long>(index));
        CValue record;
        record.reset(CValue::Record);
        record.append(1, key);
        record.append(2, value);
        if (read(descriptor, id, record, 0x4002) >= 0) {
            reply.setType(8);
            reply.setValue(record);
        }
        reply.setId(id);
        break;
    }
    case 3: {
        CValue key(static_cast<unsigned long>(index));
        CValue record;
        record.reset(CValue::Record);
        record.append(1, key);
        record.append(2, value);
        if (write(descriptor, id, 0x4001, record) >= 0)
            reply.setType(4);
        reply.setId(id);
        break;
    }
    case 23: {
        CValue key(static_cast<unsigned long>(index));
        CValue record;
        record.reset(CValue::Record);
        record.append(1, key);
        record.append(2, value);
        if (write(descriptor, id, 0x3001, record) >= 0)
            reply.setType(24);
        reply.setId(id);
        break;
    }
    case 29: {
        CValue key(static_cast<unsigned long>(index));
        CValue record;
        record.reset(CValue::Record);
        record.append(1, key);
        record.append(2, value);
        if (write(descriptor, id, 0x3004, record) >= 0)
            reply.setType(30);
        reply.setId(id);
        break;
    }
    case 27: {
        CValue key(static_cast<unsigned long>(index));
        CValue record;
        record.reset(CValue::Record);
        record.append(1, key);
        record.append(2, value);
        if (read(descriptor, id, record, 0x3003) >= 0) {
            reply.setType(28);
            reply.setValue(record);
        }
        reply.setId(id);
        break;
    }
    case 25: {
        CValue key(static_cast<unsigned long>(index));
        CValue record;
        record.reset(CValue::Record);
        record.append(1, key);
        record.append(2, value);
        if (write(descriptor, id, 0x3002, record) >= 0)
            reply.setType(26);
        reply.setId(id);
        break;
    }
    case 21: {
        CValue key(static_cast<unsigned long>(index));
        CValue record;
        record.reset(CValue::Record);
        record.append(1, key);
        record.append(2, value);
        if (read(descriptor, id, record, 0x3000) >= 0) {
            reply.setType(22);
            reply.setValue(record);
        }
        reply.setId(id);
        break;
    }
    case 31: {
        CValue key(static_cast<unsigned long>(index));
        CValue record;
        record.reset(CValue::Record);
        record.append(1, key);
        record.append(2, value);
        if (write(descriptor, id, 0x3005, record) >= 0)
            reply.setType(32);
        reply.setId(id);
        break;
    }
    default:
        ndrTraceError(sNotSupported, message.type(), message.id());
        break;
    }
    return reply;
}

int CLibSocket::write(int, int id, int index, CValue &value)
{
    int result = 0;
    if (m_hasStamps == 0)
        value.clearStamps();
    CNdrTelegram telegram(WriteTelegram, id, index, value);
    if (m_socket.write(0, telegram.m_data, telegram.m_size) == -1) {
        ndrTraceError(sWriteFailed);
        result = -1;
    } else {
        CInfoXMessage reply;
        m_mutex.lock(-1);
        do {
        } while (readReply(0, reply) != ReplyRead);
        m_mutex.unlock();
        if (reply.type() == -1)
            result = -1;
    }
    return result;
}

int CLibSocket::read(int, int id, CValue &value, int index)
{
    int result = -1;
    if (m_hasStamps == 0)
        value.clearStamps();
    CNdrTelegram telegram(ReadTelegram, id, index, value);
    if (m_socket.write(0, telegram.m_data, telegram.m_size) != -1) {
        CInfoXMessage reply;
        m_mutex.lock(-1);
        do {
        } while (readReply(0, reply) != ReplyRead);
        m_mutex.unlock();
        value = static_cast<const CInfoXMessage &>(reply).value();
        result = value.size();
    }
    return result;
}

char *CLibSocket::receive(int, int *status)
{
    char *data = 0;
    if (m_needsData == 1) {
        int length = m_socket.read(m_memory, MemorySize);
        if (length != 0) {
            m_buffer.append(length, m_memory);
            data = m_memory;
        } else {
            *status = -1;
        }
        m_needsData = 0;
    } else {
        data = m_memory;
    }
    return data;
}

static inline int isAtLeast(unsigned long version, unsigned long wanted)
{
    return version >= wanted;
}

static inline bool isOlder(unsigned long version, unsigned long wanted)
{
    return version < wanted;
}

int CLibSocket::checkVersion(int)
{
    int result = -1;
    CValue value(static_cast<unsigned long>(LibraryVersion));
    value.clearStamps();
    CNdrTelegram telegram(VersionTelegram, 0, 0, value);
    if (m_socket.write(0, telegram.m_data, telegram.m_size) >= 0) {
        CInfoXMessage reply;
        m_mutex.lock(-1);
        do {
        } while (readReply(0, reply) != ReplyRead);
        m_mutex.unlock();
        CInfoXMessage unused;
        unsigned long version = reply.toULong();
        m_major = version >> 24;
        m_minor = version & 0xffffff;
        if (reply.id() != 0) {
            result = -1;
            ndrTraceError(sLibraryTooOld);
        } else {
            if (isAtLeast(version, StampVersion))
                m_hasStamps = 1;
            else
                m_hasStamps = 0;
            if (isOlder(version, FirstVersion))
                ndrTraceError(sServerTooOld);
            else
                result = version;
        }
    }
    return result;
}

}
