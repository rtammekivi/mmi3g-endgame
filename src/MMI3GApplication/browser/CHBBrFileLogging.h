#ifndef CHBBRFILELOGGING_H
#define CHBBRFILELOGGING_H

#pragma interface

#include "CHBString.h"

struct FILE;

class CHBBrFileLogging {
public:
    CHBBrFileLogging(const CHBString &name);
    ~CHBBrFileLogging();
    bool open() __asm__("FUN_08f6ef80");
    void close() __asm__("FUN_08f6efb8");
    void splitTime(int *hours, int *minutes, int *seconds, int *milliseconds) __asm__("FUN_08f6efe8");
    void setName(const CHBString &name) __asm__("FUN_08f6f12c");
    void create(const CHBString &name) __asm__("FUN_08f6f1e8");
    void write(const char *text, int size, bool withTime) __asm__("FUN_08f6f258");

private:
    FILE *m_file;
    CHBString m_name;
    int m_closed;
};

#endif
