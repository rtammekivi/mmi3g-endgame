#ifndef CSTRINGRECORDARRAYPROPERTY_H
#define CSTRINGRECORDARRAYPROPERTY_H

#pragma interface
#include "CHBString.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

class CHBParameter {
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

private:
    int m_0[5];
};

struct CHBFunctionRecord {
    int m_0;
    CHBParameterList m_parameters;
    int m_24[5];
    CHBParameterList m_statusParameters;
};

class CHBFunctionBase {
public:
    virtual ~CHBFunctionBase();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void createParameters(CHBFunctionRecord *record) = 0;
    virtual void vf78();

    int m_4;
    int m_8;
    int m_repliesToSender;
    unsigned short m_functionId;
    int m_supported;
    int m_24[29];
};

class CHBWindowSource {
public:
    virtual ~CHBWindowSource();
};

class CHBFunctionPropDynamicArrayOfRecord : public CHBFunctionBase, public CHBWindowSource {
public:
    CHBFunctionPropDynamicArrayOfRecord();

    int m_144[53];
};

extern const char ubyteRange[] __asm__("d_09a6ba18");
extern const char ushortRange[] __asm__("d_09a6b9f8");

class CStringRecordArrayProperty : public CHBFunctionPropDynamicArrayOfRecord {
public:
    CStringRecordArrayProperty();
    virtual void createParameters(CHBFunctionRecord *record) __asm__("FUN_0923b010");

private:
    CHBParaUByte m_kind;
    CHBParaUShort m_number;
    CHBParaUShort m_reserved;
    CHBParaString m_name;
};

#endif
