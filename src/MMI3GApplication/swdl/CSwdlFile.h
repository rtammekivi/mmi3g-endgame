#ifndef CSWDLFILE_H
#define CSWDLFILE_H

#include "CSwdlTypes.h"

static inline int hasFailed(int result)
{
    return result ^ 1;
}

class CSwdlInputFile {
public:
    CSwdlInputFile();
    ~CSwdlInputFile();
    int open(const CSwdlString &path, int mode, int flags) __asm__("FUN_086e6970");
    int exists(const CSwdlString &path, int flags) __asm__("FUN_086e732c");
    int readLine(CSwdlString &line) __asm__("FUN_086e7ab4");
    int get(unsigned char &value) __asm__("FUN_086e6920");
    int read(unsigned char *data, unsigned size, unsigned &count) __asm__("FUN_086e6dc8");
    int size(const CSwdlString &path) __asm__("FUN_086e7778");
    int close() __asm__("FUN_086e63c4");
    void openDirectory(const CSwdlString &path) __asm__("FUN_086e6fa0");
    int readDirectory(CSwdlString &name, CSwdlString &type) __asm__("FUN_086e7100");

private:
    int *const m_file;
    int m_4[49];
};

class CSwdlOutputFile {
public:
    CSwdlOutputFile();
    ~CSwdlOutputFile();
    int create(const CSwdlString &path) __asm__("FUN_086e48ac");
    int open(const CSwdlString &path, int append) __asm__("FUN_086e5588");
    int truncate(const CSwdlString &path) __asm__("FUN_086e4618");
    int put(unsigned char value) __asm__("FUN_086e5958");
    int close() __asm__("FUN_086e5ac0");
    int remove(const CSwdlString &path) __asm__("FUN_086e4b88");
    int rename(const CSwdlString &from, const CSwdlString &to) __asm__("FUN_086e4ce4");
    int write(const CSwdlString &text) __asm__("FUN_086e45d0");
    int write(const unsigned char *data, unsigned size) __asm__("FUN_086e4a60");
    int removeFiles(const CSwdlString &path) __asm__("FUN_086e4ffc");
    int removeDirectory(const CSwdlString &path) __asm__("FUN_086e4ed8");

private:
    int *const m_file;
    int m_4[39];
};

#endif
