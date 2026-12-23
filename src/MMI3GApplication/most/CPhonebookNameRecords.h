#ifndef CPHONEBOOKNAMERECORDS_H
#define CPHONEBOOKNAMERECORDS_H

#pragma interface

#include "CHBString.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

class CHBParameter {
public:
    void initialize() __asm__("FUN_0809e5c4");

private:
    int m_0[6];
};

class CHBParaUByte : public CHBParameter {
public:
    CHBParaUByte(int value, const void *range);
};

class CHBParaUShort : public CHBParameter {
public:
    CHBParaUShort(int value, const void *range);
};

class CHBParaString : public CHBParameter {
public:
    CHBParaString(const CHBString &value, int maxLength, int p0, int p1, int p2, int flags);

private:
    int m_24[6];
};

class CHBParameterList {
public:
    void append(CHBParameter *parameter) __asm__("FUN_0809e178");
    void reserve(int count) __asm__("FUN_0809e120");
    CHBParameter *at(int index) __asm__("FUN_0809e138");

private:
    int m_0[5];
};

class CHBParameterMask {
public:
    void resize(int count, int value) __asm__("FUN_0809b69c");

private:
    int m_0[3];
};

struct CPhonebookNameRecord {
    int m_0;
    CHBParameterList m_parameters;
    CHBParameterList m_24;
    CHBParameterList m_getParameters;
    CHBParameterList m_statusParameters;
    CHBParameterList m_84;
    int m_104[8];
    CHBParameterMask m_mask;
};

extern const char ubyteRange[] __asm__("d_09a6ba18");
extern const char ushortRange[] __asm__("d_09a6b9f8");

class CPhonebookNameRecords {
public:
    void createParameters(CPhonebookNameRecord *record);
    void initializeParameters(CPhonebookNameRecord *record);
};

#endif
