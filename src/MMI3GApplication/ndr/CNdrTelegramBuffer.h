#ifndef CNDRTELEGRAMBUFFER_H
#define CNDRTELEGRAMBUFFER_H

#pragma interface

#include "CNdrMutex.h"
#include "CNdrTelegram.h"

struct CNdrTelegramEntry {
    CNdrTelegramEntry &operator=(const CNdrTelegramEntry &other)
    {
        if (this != &other) {
            key = other.key;
            telegram = other.telegram;
        }
        return *this;
    }

    int key;
    CNdrTelegram *telegram;
};

class CNdrTelegramList {
public:
    CNdrTelegramList(CNdrTelegram *invalid, int argument, int initial, int growth) { init(invalid, argument, initial, growth); }
    ~CNdrTelegramList();

    void init(CNdrTelegram *invalid, int argument, const int &initial, const int &growth) __asm__("FUN_08f58568");
    int grow(const int &count) __asm__("FUN_08f58434");
    void clear() __asm__("FUN_08f582ec");
    int count() __asm__("FUN_08f57f10");
    CNdrTelegram *at(int index) __asm__("FUN_08f57f20");
    int add(CNdrTelegram *telegram) __asm__("FUN_08f584b0");
    int remove(int index) __asm__("FUN_08f586d0");
    void removeAt(int index) __asm__("FUN_08f58660");

private:
    CNdrTelegram *m_invalid;
    int m_count;
    int m_capacity;
    int m_growth;
    int m_argument;
    int m_20;
    int m_nextKey;
    CNdrTelegramEntry *m_entries;
};

class CNdrTelegramBuffer {
public:
    CNdrTelegramBuffer(int size);
    virtual ~CNdrTelegramBuffer();

    int findReply(CNdrTelegram **telegram) __asm__("FUN_08f57ff4");
    int findNotification(CNdrTelegram **telegram) __asm__("FUN_08f57f54");
    CNdrTelegram &next(int *state) __asm__("FUN_08f58094");
    void reset() __asm__("FUN_08f581a4");
    int append(int length, const char *data) __asm__("FUN_08f581ec");
    int add(CNdrTelegram *telegram) __asm__("FUN_08f58524");
    void remove(int index) __asm__("FUN_08f58708");

private:
    char *m_buffer;
    CNdrTelegram m_telegram;
    int m_read;
    int m_write;
    int m_size;
    int m_missing;
    int m_isPartial;
    CNdrTelegramList m_list;
    CNdrMutex m_mutex;
};

#endif
