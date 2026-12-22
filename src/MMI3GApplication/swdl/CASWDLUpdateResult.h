#ifndef CASWDLUPDATERESULT_H
#define CASWDLUPDATERESULT_H

#pragma interface

#include "CSwdlStringVector.h"

class CSwdlUnsignedVector {
public:
    CSwdlUnsignedVector(int capacity, int increment);
    virtual ~CSwdlUnsignedVector();
    int count() const __asm__("FUN_086562f0");
    void append(const unsigned &value) __asm__("FUN_08656844");

private:
    CHBList<unsigned> m_items;
};

class CASWDLUpdateResult {
public:
    CASWDLUpdateResult();
    CASWDLUpdateResult(const CASWDLUpdateResult &other);
    ~CASWDLUpdateResult();
    int state(unsigned &installed, unsigned &target, unsigned &available, int *detail) const __asm__("FUN_08655b7c");

    CSwdlString m_device;
    CSwdlString m_module;
    int m_deviceIndex;
    unsigned char m_hardware;
    int m_isApplication;
    unsigned m_installed;
    unsigned m_target;
    unsigned m_available;
    CSwdlUnsignedVector m_errors;
    CSwdlUnsignedVector m_details;
    int m_updated;
    int m_expectedLanguage;
    CSwdlString m_expectedLanguageName;
    int m_language;
    CSwdlString m_languageName;
    int m_isCancelled;
    int m_isSkipped;
};

class CASWDLUpdateResultVector {
public:
    unsigned count() const __asm__("FUN_08651870");
    CASWDLUpdateResult &operator[](int i) __asm__("FUN_086564e8");
    const CASWDLUpdateResult &operator[](int i) const __asm__("FUN_086519e4");
    const CASWDLUpdateResult &at(int i) const __asm__("FUN_086519cc");
    void append(const CASWDLUpdateResult &result) __asm__("FUN_08656b2c");
    void remove(int i) __asm__("FUN_08657a8c");
    void clear() __asm__("FUN_08657608");
    void squeeze() __asm__("FUN_08657534");

private:
    void *m_vtable;
    CHBList<CASWDLUpdateResult> m_items;
};

#endif
