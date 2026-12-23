#ifndef COBJECTPUSHDEVICEBLOCK_H
#define COBJECTPUSHDEVICEBLOCK_H

#pragma interface

#include "CMostPropertyBase.h"

class CMostDeviceBlock {
public:
    CMostDeviceBlock(unsigned char id, unsigned instance, void *device, void *client, void *existing);
    virtual ~CMostDeviceBlock();

private:
    int m_4[45];
};

class CObjectPushFunctionc19 : public CMostPropertyBase {
public:
    CObjectPushFunctionc19();

private:
    int m_data[89];
};

class CObjectPushFunctionc10 : public CMostPropertyBase {
public:
    CObjectPushFunctionc10();

private:
    int m_data[89];
};

class CObjectPushFunctionc12 : public CMostPropertyBase {
public:
    CObjectPushFunctionc12();

private:
    int m_data[117];
};

class CObjectPushFunctionc11 : public CMostPropertyBase {
public:
    CObjectPushFunctionc11();

private:
    int m_data[130];
};

class CObjectPushFunctionc09 : public CMostPropertyBase {
public:
    CObjectPushFunctionc09();

private:
    int m_data[89];
};

class CObjectPushFunctionc02 : public CMostPropertyBase {
public:
    CObjectPushFunctionc02();

private:
    int m_data[117];
};

class CObjectPushFunctionc01 : public CMostPropertyBase {
public:
    CObjectPushFunctionc01();

private:
    int m_data[94];
};

class CObjectPushFunctionc00 : public CMostPropertyBase {
public:
    CObjectPushFunctionc00();

private:
    int m_data[136];
};

class CObjectPushDeviceBlock : public CMostDeviceBlock {
public:
    CObjectPushDeviceBlock(unsigned char id, unsigned instance, void *device, void *client, void *existing);
    virtual ~CObjectPushDeviceBlock();

    void registerProperties(unsigned char id, void *existing) __asm__("FUN_09007da0");

private:
    CObjectPushFunctionc19 m_functionc19;
    CObjectPushFunctionc10 m_functionc10;
    CObjectPushFunctionc12 m_functionc12;
    CObjectPushFunctionc11 m_functionc11;
    CObjectPushFunctionc09 m_functionc09;
    CObjectPushFunctionc02 m_functionc02;
    CObjectPushFunctionc01 m_functionc01;
    CObjectPushFunctionc00 m_functionc00;
};

#endif
