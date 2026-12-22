#ifndef CREMOTESTRINGPAIRPROPERTY_H
#define CREMOTESTRINGPAIRPROPERTY_H

#pragma interface
#include "CHBString.h"

class CHBLogFuncConfig;
class CHBMOSTConfigManager;

CHBMOSTConfigManager *mostConfigManager() __asm__("FUN_08c59114");
CHBLogFuncConfig *defaultConfig(CHBMOSTConfigManager *manager) __asm__("FUN_08c594e0");

class CHBParameter {
    int m_0[6];
};

class CHBParaString : public CHBParameter {
public:
    CHBParaString(const CHBString &value, int maxLength, int p0, int p1, int p2, int flags);

private:
    int m_24[6];
};

class CHBParameterList {
public:
    void setCount(int count) __asm__("FUN_0809e120");
    void append(CHBParameter *parameter) __asm__("FUN_0809e178");
    int count() __asm__("FUN_0809e080");

private:
    int m_0[5];
};

class CHBParameterMask {
public:
    void resize(int size, int keep) __asm__("FUN_0809b69c");

private:
    int m_0[3];
};

class CHBLogFuncPropArray {
public:
    CHBLogFuncPropArray(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncPropArray();

protected:
    int m_4[3];
    int m_16;
    int m_20;
    unsigned short m_functionId;
    int m_flags;
    int m_32[50];
    int m_notifiable;
    CHBParameterList m_setParams;
    CHBParameterList m_incParams;
    CHBParameterList m_decParams;
    CHBParameterList m_setGetParams;
    CHBParameterList m_getParams;
    CHBParameterList m_statusParams;
    int m_356[5];
    CHBParameterMask m_setMask;
    CHBParameterMask m_getMask;
    CHBParameterMask m_incMask;
    CHBParameterMask m_decMask;
    unsigned char m_size;
};

class CRemoteStringPairProperty : public CHBLogFuncPropArray {
public:
    CRemoteStringPairProperty();
    virtual ~CRemoteStringPairProperty();

private:
    CHBParaString m_first;
    CHBParaString m_second;
};

#endif
