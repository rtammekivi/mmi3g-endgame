#ifndef CSWSECURESILICON_H
#define CSWSECURESILICON_H

#pragma interface

#include "CHBString.h"

class CSWByteList {
public:
    CSWByteList();
    ~CSWByteList();
    int count() const { return m_count; }
    CSWByteList &operator=(const CSWByteList &other) __asm__("FUN_08086194");
    bool operator==(const CSWByteList &other) const __asm__("FUN_08089808");
    char &operator[](int index) __asm__("FUN_08085ef4");
    void append(const char &value) __asm__("FUN_08066ae0");
    void insert(int index, int count, const char *values) __asm__("FUN_080669f4");
    void resize(int count, const char &fill) __asm__("FUN_08066840");
    void squeeze() __asm__("FUN_0869f46c");
    void clear() { resize(0, char()); }

private:
    int m_count;
    int m_capacity;
    char *m_data;
    char m_default;
};

class CSWSecureSilicon {
public:
    CSWSecureSilicon();
    virtual ~CSWSecureSilicon();
    bool read(CSWByteList &key, CHBString &error) __asm__("FUN_086a0ecc");

private:
    void selectAddresses() __asm__("FUN_086a0574");
    void leave() __asm__("FUN_086a05bc");
    void enter() __asm__("FUN_086a0610");
    void unmap() __asm__("FUN_086a0658");
    CHBString processName(const char *process, const char *prefix) __asm__("FUN_086a0728");
    int findProcess(const char *name) __asm__("FUN_086a0854");
    bool map(CHBString &error) __asm__("FUN_086a09b0");
    bool readFlash(CSWByteList &key, CHBString &error) __asm__("FUN_086a0bc0");

    int m_unlockAddress1;
    int m_unlockAddress2;
    char *m_memory;
    int m_flash;
    int m_process;
    unsigned m_size;
};

#endif
