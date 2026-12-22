#ifndef CSWDLDATATARGET_H
#define CSWDLDATATARGET_H

#pragma interface

#include "CSwdlString.h"

class CAGetFFSDataTarget {
public:
    CAGetFFSDataTarget();
    ~CAGetFFSDataTarget();
    bool open(const CSwdlString &name, int raw, int block) __asm__("FUN_086e6970");
    bool readLine(CSwdlString &line) __asm__("FUN_086e7ab4");
    bool readBlock(char *data, unsigned size, unsigned *read) __asm__("FUN_086e6dc8");
    int close() __asm__("FUN_086e63c4");
    bool exists(const CSwdlString &name, int *size) __asm__("FUN_086e732c");

private:
    char m_0[200];
};

class CAWriteFFSDataTarget {
public:
    CAWriteFFSDataTarget();
    ~CAWriteFFSDataTarget();
    bool open(const CSwdlString &name, int uncompressed) __asm__("FUN_086e5588");
    bool openAppend(const CSwdlString &name) __asm__("FUN_086e48ac");
    bool makeDirectories(const CSwdlString &name) __asm__("FUN_086e4618");
    bool write(const CSwdlString &text) __asm__("FUN_086e45d0");
    bool writeBlock(const char *data, unsigned size) __asm__("FUN_086e4a60");
    bool close() __asm__("FUN_086e5ac0");
    bool remove(const CSwdlString &name) __asm__("FUN_086e4b88");
    bool rename(const CSwdlString &from, const CSwdlString &to) __asm__("FUN_086e4ce4");

private:
    char m_0[160];
};

#endif
