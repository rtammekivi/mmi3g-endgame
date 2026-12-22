#ifndef CASWDLDIGITALRIGHT_H
#define CASWDLDIGITALRIGHT_H

#pragma interface

#include "CHBString.h"

class CSWKeyList;

struct CSWFscContent {
    unsigned char m_0;
    unsigned char m_type;
    unsigned m_id;
    unsigned char m_6[68];
    char m_signature[128];
} __attribute__((packed));

class CASWDLDigitalRight {
public:
    CASWDLDigitalRight(const CHBString &path);
    virtual ~CASWDLDigitalRight();
    unsigned id() const __asm__("FUN_0869ef20");
    bool checkContent() __asm__("FUN_0869f3a4");
    bool checkSignature(int &keyMissing) __asm__("FUN_086a0288");
    void setError(const CHBString &text) __asm__("FUN_0869f0e0");
    void log(const CHBString &name, const CHBString &reason) __asm__("FUN_0869fd2c");

private:
    unsigned nameId() const __asm__("FUN_0869f2f8");
    void read() __asm__("FUN_0869f13c");
    static bool readKey(unsigned char *key, CHBString &error) __asm__("FUN_0869f4d4");
    static bool verify(const CHBString &path, const CSWKeyList &signature, int offset, int length, int &keyMissing)
        __asm__("FUN_0869f570");
    static int nextLogNumber() __asm__("FUN_0869efc8");

    CSWFscContent m_content;
    CHBString m_path;
    int m_valid;
};

#endif
