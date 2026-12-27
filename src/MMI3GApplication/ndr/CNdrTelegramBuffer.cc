/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZTV18CNdrTelegramBuffer=0x0992f680 _ZN18CNdrTelegramBufferC1Ei=0x08f58594 _ZN18CNdrTelegramBufferD1Ev=0x08f583c0 _ZN18CNdrTelegramBufferD0Ev=0x08f58340 _ZN16CNdrTelegramListD1Ev=0x08f5832c _ZN12CNdrTelegramC1Eiii=0x08f579ac _ZN12CNdrTelegramD1Ev=0x08f57ca4 _ZN9CNdrMutexC1EPKc=0x08f5687c _ZN9CNdrMutexD1Ev=0x08f56968 _ZdlPv=0x0807e414 memcpy=0x08049910 */
#include "CNdrTelegramBuffer.h"
#include "ndrTrace.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
void *hbAlloc(unsigned size) __asm__("FUN_0805e5e0");
void *hbRealloc(void *memory, unsigned size) __asm__("FUN_0805e680");
void hbFree(void *memory) __asm__("FUN_0805e7a0");

extern CNdrTelegram invalidTelegram __asm__("d_09d76820");
extern const char sGrowFailed[] __asm__("s_0992f6cc");
extern const char sAppendFailed[] __asm__("s_0992f690");
extern const char sMutexName[] __asm__("s_0992f6fc");
extern const char sConstructFailed[] __asm__("s_0992f70c");

CNdrTelegram *CNdrTelegramList::at(int index)
{
    if (index >= 0 && index < m_count && m_entries != 0)
        return m_entries[index].telegram;
    return m_invalid;
}

int CNdrTelegramBuffer::findNotification(CNdrTelegram **telegram)
{
    m_mutex.lock(-1);
    for (int i = 0; i < m_list.count(); i++) {
        CNdrTelegram *candidate = m_list.at(i);
        if (candidate->type() == 2) {
            m_mutex.unlock();
            *telegram = candidate;
            return i;
        }
    }
    m_mutex.unlock();
    return -1;
}

int CNdrTelegramBuffer::findReply(CNdrTelegram **telegram)
{
    m_mutex.lock(-1);
    for (int i = 0; i < m_list.count(); i++) {
        CNdrTelegram *candidate = m_list.at(i);
        if (candidate->type() != 2) {
            m_mutex.unlock();
            *telegram = candidate;
            return i;
        }
    }
    m_mutex.unlock();
    return -1;
}

CNdrTelegram &CNdrTelegramBuffer::next(int *state)
{
    if (m_buffer == 0) {
        *state = -1;
        return m_telegram;
    }
    int available = m_write - m_read;
    if (m_isPartial == 1) {
        if (m_missing <= available) {
            m_telegram.append(m_missing, m_buffer + m_read);
            m_read += m_missing;
            m_isPartial = 0;
            m_missing = 0;
            *state = 0;
        } else {
            m_telegram.append(available, m_buffer + m_read);
            m_read += available;
            m_missing -= available;
            *state = -1;
        }
    } else if (available < CNdrTelegram::HeaderSize) {
        m_missing = CNdrTelegram::HeaderSize - available;
        *state = -1;
    } else {
        int size = 0;
        memcpy(&size, m_buffer + m_read + 4, sizeof size);
        if (size > available) {
            m_telegram.assign(available, m_buffer + m_read);
            m_missing = size - available;
            m_isPartial = 1;
            *state = -1;
            m_read += available;
        } else {
            m_telegram.assign(size, m_buffer + m_read);
            m_missing = 0;
            *state = 0;
            m_read += size;
        }
    }
    if (m_read >= m_write) {
        m_write = 0;
        m_read = 0;
    }
    return m_telegram;
}

void CNdrTelegramBuffer::reset()
{
    if (m_buffer != 0) {
        hbFree(m_buffer);
        m_buffer = 0;
    }
    m_read = 0;
    m_write = 0;
    m_size = 0;
    m_missing = 0;
}

void CNdrTelegramList::clear()
{
    if (m_entries != 0) {
        hbFree(m_entries);
        m_entries = 0;
    }
    m_count = 0;
    m_capacity = 0;
}

CNdrTelegramBuffer::~CNdrTelegramBuffer()
{
    if (m_buffer != 0)
        hbFree(m_buffer);
}

int CNdrTelegramList::grow(const int &count)
{
    if (count > 0) {
        int capacity = m_capacity + count;
        CNdrTelegramEntry *entries = (CNdrTelegramEntry *)hbRealloc(m_entries, capacity * sizeof(CNdrTelegramEntry));
        if (entries == 0) {
            ndrTraceCritical(sGrowFailed);
            return -5;
        }
        m_entries = entries;
        for (int i = m_capacity; i < capacity; i++)
            m_entries[i].key = -1;
        m_capacity = capacity;
        return capacity;
    }
    return -2;
}

int CNdrTelegramList::add(CNdrTelegram *telegram)
{
    if (m_entries == 0)
        return -5;
    int index = m_count;
    if (index + 1 > m_capacity) {
        if (grow(m_growth) < 0)
            return -5;
    }
    m_count++;
    m_entries[index].key = m_nextKey++;
    m_entries[index].telegram = telegram;
    return index;
}

int CNdrTelegramBuffer::add(CNdrTelegram *telegram)
{
    m_mutex.lock(-1);
    m_list.add(telegram);
    m_mutex.unlock();
}

void CNdrTelegramList::init(CNdrTelegram *invalid, int argument, const int &initial, const int &growth)
{
    m_invalid = invalid;
    m_count = 0;
    m_capacity = 0;
    m_growth = growth;
    m_argument = argument;
    m_20 = 0;
    m_nextKey = 0;
    m_entries = 0;
    grow(initial);
}

CNdrTelegramBuffer::CNdrTelegramBuffer(int size)
    : m_buffer(0), m_telegram(0, 0, 0), m_read(0), m_write(0), m_size(0), m_missing(0), m_isPartial(0),
      m_list(&invalidTelegram, 0, 20, 10), m_mutex(sMutexName)
{
    m_buffer = (char *)hbAlloc(size);
    if (m_buffer == 0) {
        CNdrLog::instance();
        CNdrLog::setCode(1400, 5);
        CNdrLog::write(1, sConstructFailed, size);
        return;
    }
    m_size = size;
}

void CNdrTelegramList::removeAt(int index)
{
    if (index < m_count - 1 && m_entries != 0) {
        for (int i = index; i < m_count - 1; i++)
            m_entries[i] = m_entries[i + 1];
        m_entries[m_count - 1].key = -1;
        m_count--;
    } else {
        m_entries[index].key = -1;
        m_count--;
    }
}

int CNdrTelegramList::remove(int index)
{
    int result = -2;
    if (index >= 0 && index < m_count) {
        result = index;
        removeAt(index);
    }
    return result;
}

void CNdrTelegramBuffer::remove(int index)
{
    m_mutex.lock(-1);
    if (m_list.count() > 0) {
        CNdrTelegram *telegram = m_list.at(index);
        m_list.remove(index);
        if (telegram)
            delete telegram;
    }
    m_mutex.unlock();
}

int CNdrTelegramBuffer::append(int length, const char *data)
{
    int result = -1;
    if (data == 0)
        return result;
    if (m_buffer == 0) {
        m_buffer = (char *)hbAlloc(length);
        if (m_buffer == 0) {
            CNdrLog::instance();
            CNdrLog::setCode(1400, 5);
            CNdrLog::write(1, sAppendFailed, length);
        } else {
            memcpy(m_buffer, data, length);
            m_read = 0;
            m_write = length;
            m_size = length;
            result = 0;
        }
    } else {
        int needed = m_write + length;
        if (m_size < needed) {
            char *buffer = (char *)hbRealloc(m_buffer, needed);
            if (buffer == 0) {
                CNdrLog::instance();
                CNdrLog::setCode(1400, 5);
                CNdrLog::write(1, sAppendFailed, length);
                reset();
            } else {
                m_buffer = buffer;
                memcpy(m_buffer + m_write, data, length);
                m_size = needed;
                m_write = needed;
                result = 0;
            }
        } else {
            memcpy(m_buffer + m_write, data, length);
            m_write += length;
            result = 0;
        }
    }
    return result;
}
