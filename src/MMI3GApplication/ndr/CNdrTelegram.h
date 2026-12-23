#ifndef CNDRTELEGRAM_H
#define CNDRTELEGRAM_H

#pragma interface

#include "CValue.h"

class CNdrTelegram {
public:
    enum { HeaderSize = 24, MaximumSize = 32000, Version = 0x10001, Failure = 0x100 };

    CNdrTelegram(int type, int id, int index);
    CNdrTelegram(int type, int id, int index, const CValue &value);
    CNdrTelegram(const CNdrTelegram &telegram);
    CNdrTelegram(int size, const char *data);
    virtual ~CNdrTelegram();

    void setHeader(int version, int size, int type, int id, int index, int length) __asm__("FUN_08f57924");
    int assign(int size, const char *data) __asm__("FUN_08f57b60");
    int id() __asm__("FUN_08f57d28");
    int resize(int length) __asm__("FUN_08f57d58");
    int type() __asm__("FUN_08f57e00");
    const char *value() __asm__("FUN_08f57e30");
    int length() __asm__("FUN_08f57e50");
    int append(int length, const char *data) __asm__("FUN_08f57e80");

    int m_size;
    char *m_data;
};

#endif
