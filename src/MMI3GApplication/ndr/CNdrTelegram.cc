/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZTV12CNdrTelegram=0x0992f5c8 _ZN12CNdrTelegramC1Eiii=0x08f579ac _ZN12CNdrTelegramC1EiiiRK6CValue=0x08f57a38 _ZN12CNdrTelegramC1ERKS_=0x08f57c58 _ZN12CNdrTelegramC1EiPKc=0x08f57c80 _ZN12CNdrTelegramD1Ev=0x08f57ca4 _ZN12CNdrTelegramD0Ev=0x08f57ce0 _ZdlPv=0x0807e414 memcpy=0x08049910 */
#include "CNdrTelegram.h"
#include "ndrTrace.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
void *hbAlloc(unsigned size) __asm__("FUN_0805e5e0");
void hbFree(void *memory) __asm__("FUN_0805e7a0");
void *hbRealloc(void *memory, unsigned size) __asm__("FUN_0805e680");

extern const char sNoMemory[] __asm__("s_0992f5d8");
extern const char sNoAppend[] __asm__("s_0992f648");

void CNdrTelegram::setHeader(int version, int size, int type, int id, int index, int length)
{
    if (m_data) {
        int *field = (int *)m_data;
        memcpy(field++, &version, sizeof version);
        memcpy(field++, &size, sizeof size);
        memcpy(field++, &type, sizeof type);
        memcpy(field++, &id, sizeof id);
        memcpy(field++, &index, sizeof index);
        memcpy(field, &length, sizeof length);
    }
}

CNdrTelegram::CNdrTelegram(int type, int id, int index)
{
    m_size = 0;
    m_data = 0;
    m_data = (char *)hbAlloc(HeaderSize);
    if (m_data == 0) {
        ndrTraceError(sNoMemory, HeaderSize);
    } else {
        m_size = HeaderSize;
        setHeader(Version, HeaderSize, type, id, index, 0);
    }
}

CNdrTelegram::CNdrTelegram(int type, int id, int index, const CValue &value)
{
    m_size = 0;
    m_data = 0;
    int size = value.size() + HeaderSize;
    if (size > MaximumSize) {
        m_data = (char *)hbAlloc(HeaderSize);
        m_size = HeaderSize;
        if (m_data == 0)
            ndrTraceError(sNoMemory, HeaderSize);
        else
            setHeader(Version, HeaderSize, Failure, id, index, 0);
    } else {
        m_data = (char *)hbAlloc(size);
        if (m_data != 0) {
            m_size = size;
            const CValueData *data = value.data();
            if (data == 0) {
                setHeader(Version, m_size, type, id, index, 0);
            } else {
                int length = value.size();
                setHeader(Version, m_size, type, id, index, length);
                memcpy(m_data + HeaderSize, data, length);
            }
        } else {
            ndrTraceError(sNoMemory, size);
        }
    }
}

int CNdrTelegram::assign(int size, const char *data)
{
    if (data == 0)
        return -1;
    int result = -1;
    if (size > MaximumSize) {
        if (m_data != 0) {
            hbFree(m_data);
            m_data = 0;
        }
        m_data = (char *)hbAlloc(HeaderSize);
        m_size = HeaderSize;
        if (m_data == 0) {
            ndrTraceError(sNoMemory, HeaderSize);
        } else {
            int id = 0;
            memcpy(&id, data + 12, sizeof id);
            int index = 0;
            memcpy(&index, data + 16, sizeof index);
            setHeader(Version, HeaderSize, Failure, id, index, 0);
            result = 0;
        }
    } else {
        if (m_data != 0) {
            hbFree(m_data);
            m_data = 0;
        }
        m_data = (char *)hbAlloc(size);
        if (m_data != 0) {
            m_size = size;
            memcpy(m_data, data, size);
            result = 0;
        } else {
            ndrTraceError(sNoMemory, size);
        }
    }
    return result;
}

CNdrTelegram::CNdrTelegram(const CNdrTelegram &telegram)
{
    m_size = 0;
    m_data = 0;
    assign(telegram.m_size, telegram.m_data);
}

CNdrTelegram::CNdrTelegram(int size, const char *data)
{
    m_size = 0;
    m_data = 0;
    assign(size, data);
}

CNdrTelegram::~CNdrTelegram()
{
    if (m_data != 0) {
        hbFree(m_data);
        m_data = 0;
    }
}

int CNdrTelegram::resize(int length)
{
    int result = -1;
    if (m_data == 0)
        return result;
    int size = length + HeaderSize;
    char *data = (char *)hbAlloc(size);
    if (data == 0) {
        ndrTraceError(sNoMemory, size);
    } else {
        if (size < m_size)
            memcpy(data, m_data, size);
        else
            memcpy(data, m_data, m_size);
        hbFree(m_data);
        m_data = data;
        m_size = length + HeaderSize;
        memcpy(data + 4, &m_size, sizeof m_size);
        result = 0;
    }
    return result;
}

int CNdrTelegram::append(int length, const char *data)
{
    if (data == 0)
        return -1;
    if (m_data == 0)
        return -1;
    int old = m_size;
    int size = old + length;
    char *grown = (char *)hbRealloc(m_data, size);
    if (grown == 0) {
        ndrTraceError(sNoAppend, size);
        return -1;
    }
    m_size = size;
    m_data = grown;
    memcpy(m_data + 4, &m_size, sizeof m_size);
    memcpy(m_data + old, data, length);
    return 0;
}


