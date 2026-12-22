#ifndef CSWDLFILE_H
#define CSWDLFILE_H

#include "CSwdlTypes.h"

class CSwdlInputFile {
public:
    CSwdlInputFile();
    ~CSwdlInputFile();
    int open(const CSwdlString &path, int mode, int flags) __asm__("FUN_086e6970");
    int exists(const CSwdlString &path, int flags) __asm__("FUN_086e732c");
    int readLine(CSwdlString &line) __asm__("FUN_086e7ab4");
    int close() __asm__("FUN_086e63c4");

private:
    int m_0[50];
};

class CSwdlOutputFile {
public:
    CSwdlOutputFile();
    ~CSwdlOutputFile();
    int create(const CSwdlString &path) __asm__("FUN_086e48ac");
    int open(const CSwdlString &path, int append) __asm__("FUN_086e5588");
    int put(int value) __asm__("FUN_086e5958");
    int close() __asm__("FUN_086e5ac0");
    int remove(const CSwdlString &path) __asm__("FUN_086e4b88");
    int rename(const CSwdlString &from, const CSwdlString &to) __asm__("FUN_086e4ce4");
    int write(const CSwdlString &text) __asm__("FUN_086e45d0");

private:
    int m_0[40];
};

#endif
