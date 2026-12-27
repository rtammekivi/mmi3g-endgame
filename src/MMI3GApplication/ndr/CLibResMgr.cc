/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZTVN3Ndr10CLibResMgrE=0x0992ec98 _ZN3Ndr10CLibResMgrC1Ev=0x08f55844 _ZN3Ndr10CLibResMgrD1Ev=0x08f558a0 _ZN3Ndr10CLibResMgrD0Ev=0x08f558d8 _ZdlPv=0x0807e414 _ZN3Ndr14CNdrConnectionC2Ev=0x08f58814 _ZN3Ndr14CNdrConnectionD2Ev=0x08f5882c _ZTV13CInfoXMessage=0x0992e528 _ZN13CInfoXMessageC1Ev=0x08f514c0 _ZN13CInfoXMessageD1Ev=0x08f51538 _ZN6CValueC1Ev=0x08f53860 _ZN6CValueC1Em=0x08f53550 _ZN6CValueC1El=0x08f535d0 _ZN6CValueC1EjPKvi=0x08f537e4 _ZN6CValueC1ERKS_=0x08f52770 _ZN6CValueD1Ev=0x08f51b00 _ZN12CNdrTelegramC1EiiiRK6CValue=0x08f57a38 _ZN12CNdrTelegramC1ERKS_=0x08f57c58 _ZN12CNdrTelegramC1EiPKc=0x08f57c80 _ZN12CNdrTelegramD1Ev=0x08f57ca4 memcpy=0x08049910 open=0x0804cc5c read=0x0804af98 close=0x0804d12c devctl=0x0804acdc fstat=0x0804a7d4 memset=0x0804b7cc select=0x08049f30 getpid=0x0804968c strerror=0x080491bc __get_errno_ptr=0x0804acc0 */
#include "CLibResMgr.h"
#include "ndrTrace.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
int open(const char *path, int flags, ...);
int read(int descriptor, void *data, unsigned size);
int close(int descriptor);
int devctl(int descriptor, int command, void *data, unsigned size, int *information);
char *strerror(int error);
int *__get_errno_ptr();
int fstat(int descriptor, struct stat *status);
void *memset(void *target, int value, unsigned size);
int select(int width, struct fd_set *read, struct fd_set *write, struct fd_set *except, struct timeval *timeout);
int getpid();
}

struct stat {
    int m_0[2];
    int st_size;
    int m_12[15];
};

struct fd_set {
    int fds_bits[8];
};

struct timeval {
    int tv_sec;
    int tv_usec;
};

void *hbAlloc(unsigned size) __asm__("FUN_0805e5e0");
void hbFree(void *memory) __asm__("FUN_0805e7a0");

extern const char sOpenFailed[] __asm__("s_0992ecdc");
extern const char sCloseFailed[] __asm__("s_0992ecfc");
extern const char sNotSupported[] __asm__("s_0992ed1c");
extern const char sReadFailed[] __asm__("s_0992ed50");
extern const char sReadAgain[] __asm__("s_0992ed78");
extern const char sReadInterrupted[] __asm__("s_0992ed94");
extern const char sWriteFailed[] __asm__("s_0992edb0");
extern const char sWriteAgain[] __asm__("s_0992edd8");
extern const char sTooBig[] __asm__("s_0992edf8");
extern const char sWriteInterrupted[] __asm__("s_0992ee30");
extern const char sBuildDate[] __asm__("s_0992ee4c");
extern const char sTooManyFiles[] __asm__("s_0992ee64");
extern const char sNotPossible[] __asm__("s_0992eec0");
extern const char sSelectFailed[] __asm__("s_0992eef0");
extern const char sVersionFailed[] __asm__("s_0992f0e4");
extern const char sServerTooOld[] __asm__("s_0992f114");
extern const char sLibraryTooOld[] __asm__("s_0992f150");

namespace Ndr {

enum { MemorySize = 16100, TelegramStart = 8, ShortestTelegram = 20, DescriptorLimit = 256 };
enum { ReadTelegram = 0, WriteTelegram = 1, VersionTelegram = 3 };
enum { ReadWrite = 2, WriteCommand = 0xc0040507, ReadCommand = 0xc0040508, VersionCommand = 0xc004050a };
enum { Interrupted = 4, Again = 11 };

CLibResMgr::CLibResMgr()
    : m_isOpen(0), m_major(-1), m_minor(-1), m_date(0), m_input(0), m_message(0), m_position(0), m_available(0), m_received(0), m_hasStamps(0)
{
    m_input = (char *)hbAlloc(MemorySize);
    m_message = (char *)hbAlloc(MemorySize);
}

CLibResMgr::~CLibResMgr()
{
    hbFree(m_input);
    hbFree(m_message);
}

int CLibResMgr::open(const char *name)
{
    int result = -1;
    if (name == 0)
        return result;
    int descriptor;
    descriptor = ::open(name, ReadWrite);
    if (descriptor < 0) {
        ndrTraceError(sOpenFailed, strerror(*__get_errno_ptr()));
    } else if (checkVersion(descriptor) == -1) {
        close(descriptor);
        descriptor = -1;
    }
    return descriptor;
}

int CLibResMgr::close(int descriptor)
{
    if (::close(descriptor) == -1)
        ndrTraceError(sCloseFailed, strerror(*__get_errno_ptr()));
    m_isOpen = 0;
    return -1;
}

CInfoXMessage CLibResMgr::command(int descriptor, const CInfoXMessage &message)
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
        if (write(descriptor, id, 0x3005, record) >= 0) {
            reply.setType(32);
            reply.setValue(record);
        }
        reply.setId(id);
        break;
    }
    default:
        ndrTraceError(sNotSupported, type, id);
        break;
    }
    return reply;
}

int CLibResMgr::read(int descriptor, int id, CValue &value, int index)
{
    int result = -1;
    if (m_hasStamps == 0)
        value.clearStamps();
    CNdrTelegram telegram(ReadTelegram, id, index, value);
    telegram.resize(MemorySize);
    int received = -1;
    char *data = telegram.m_data;
    int error;
    do {
        error = devctl(descriptor, ReadCommand, data, telegram.m_size, &received);
        if (error != 0) {
            switch (error) {
            case Again:
                ndrTraceInfo(sReadAgain);
                break;
            case Interrupted:
                ndrTraceInfo(sReadInterrupted);
                break;
            default:
                ndrTraceError(sReadFailed, strerror(error));
                ndrTraceError(sReadFailed, strerror(error));
                value.reset(CValue::Empty);
                result = 0;
                break;
            }
        } else {
            CNdrTelegram reply(received, data);
            const char *content = reply.value();
            if (content != 0)
                value.import(reply.length(), reply.value());
            else
                value.reset(CValue::Empty);
            result = received;
        }
    } while ((error == Interrupted || error == Again) != 0);
    return result;
}

int CLibResMgr::write(int descriptor, int id, int index, CValue &value)
{
    int result = value.size();
    if (result > MemorySize) {
        ndrTraceError(sTooBig, result);
        return 0;
    }
    if (m_hasStamps == 0)
        value.clearStamps();
    CNdrTelegram telegram(WriteTelegram, id, index, value);
    int written = -1;
    int error;
    do {
        error = devctl(descriptor, WriteCommand, telegram.m_data, telegram.m_size, &written);
        if (error != 0) {
            switch (error) {
            case Again:
                ndrTraceInfo(sWriteAgain);
                break;
            case Interrupted:
                ndrTraceInfo(sWriteInterrupted);
                break;
            default:
                ndrTraceError(sWriteFailed, strerror(error));
                result = -1;
                break;
            }
        } else {
            result = written;
        }
    } while ((error == Interrupted || error == Again) != 0);
    return result;
}

int CLibResMgr::getLibraryVersion(int *major, int *minor, const char **date)
{
    *major = 2;
    *minor = 0;
    if (date != 0)
        *date = sBuildDate;
    return 0;
}

int CLibResMgr::wait(int descriptor, int timeout)
{
    int result = -1;
    if (descriptor >= 0) {
        struct stat status;
        if (fstat(descriptor, &status) == -1)
            return result;
        m_available = status.st_size;
        if (m_available > MemorySize)
            m_available = MemorySize;
        if (m_available == 0) {
            fd_set set;
            memset(&set, 0, sizeof set);
            if (descriptor > DescriptorLimit) {
                ndrTraceCritical(sTooManyFiles, DescriptorLimit, descriptor);
                ndrTraceCritical(sNotPossible);
                return result;
            }
            set.fds_bits[(unsigned)descriptor >> 5] |= 1 << (descriptor & 31);
            if (timeout == 0)
                timeout = 1;
            int seconds = timeout / 1000;
            struct timeval time;
            time.tv_sec = seconds;
            time.tv_usec = timeout * 1000 - seconds * 1000000;
            int amount = select(descriptor + 1, &set, 0, 0, &time);
            if (amount > 0) {
                if (fstat(descriptor, &status) != -1) {
                    m_available = status.st_size;
                    if (m_available > MemorySize)
                        m_available = MemorySize;
                    result = 1;
                }
            } else if (amount == 0) {
                result = 0;
            } else {
                ndrTraceCritical(sSelectFailed, getpid());
            }
        } else {
            result = 1;
        }
    }
    return result;
}

int CLibResMgr::readNotification(int descriptor, CInfoXMessage &message)
{
    int result = 0;
    int status = 0;
    message.setType(-1);
    char *data = receive(descriptor, &status);
    if (status == -1)
        return -1;
    if (m_received > ShortestTelegram) {
        int length = 0;
        memcpy(&length, data + 4, sizeof length);
        int id = 0;
        memcpy(&id, data + 8, sizeof id);
        if (m_received - TelegramStart >= length) {
            CValue value(length, data + 12, 1);
            message.setValue(value);
            message.setType(0);
            result = 1;
        }
        message.setId(id);
        result = 1;
    } else if (m_received < 0) {
        result = -1;
    }
    return result;
}

static inline int isAtLeast(unsigned long version, unsigned long wanted)
{
    return version >= wanted;
}

static inline bool isOlder(unsigned long version, unsigned long wanted)
{
    return version < wanted;
}

int CLibResMgr::checkVersion(int descriptor)
{
    int result = 0;
    CValue value(static_cast<long>(LibraryVersion));
    value.clearStamps();
    CNdrTelegram telegram(VersionTelegram, 0, 0, value);
    int error = devctl(descriptor, VersionCommand, telegram.m_data, telegram.m_size, 0);
    if (error != 0) {
        ndrTraceError(sVersionFailed, strerror(error));
        result = -1;
    } else {
        CValue reply(value.size(), telegram.value(), 1);
        unsigned long version = reply.toULong();
        m_major = version >> 24;
        m_minor = version & 0xffffff;
        if (telegram.id() == -1) {
            result = -1;
            ndrTraceError(sLibraryTooOld);
        } else {
            if (isAtLeast(version, StampVersion))
                m_hasStamps = 1;
            else
                m_hasStamps = 0;
            if (isOlder(version, FirstVersion)) {
                result = -1;
                ndrTraceError(sServerTooOld);
            } else {
                result = version;
            }
        }
    }
    return result;
}

}
