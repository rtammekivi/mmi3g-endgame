#ifndef CSYNCLOGICALDEVICE_H
#define CSYNCLOGICALDEVICE_H

#include "CMostFblock.h"

#pragma interface

class CMostEventClient;

class CSyncFunction120 : public CMostPropertyBase {
public:
    CSyncFunction120();
    virtual ~CSyncFunction120();

private:
    int m_4[119];
};

class CSyncFunction124 : public CMostPropertyBase {
public:
    CSyncFunction124();
    virtual ~CSyncFunction124();

private:
    int m_4[135];
};

class CSyncFunction125 : public CMostPropertyBase {
public:
    CSyncFunction125();
    virtual ~CSyncFunction125();

private:
    int m_4[155];
};

class CSyncFunction106 : public CMostPropertyBase {
public:
    CSyncFunction106();
    virtual ~CSyncFunction106();

private:
    int m_4[113];
};

class CSyncFunction105 : public CMostPropertyBase {
public:
    CSyncFunction105();
    virtual ~CSyncFunction105();

private:
    int m_4[136];
};

class CSyncSourceInfoFunction : public CMostPropertyBase {
public:
    CSyncSourceInfoFunction();
    virtual ~CSyncSourceInfoFunction();

private:
    int m_4[134];
};

class CSyncAllocateFunction : public CMostPropertyBase {
public:
    CSyncAllocateFunction();
    virtual ~CSyncAllocateFunction();

private:
    int m_4[136];
};

class CSyncDeallocateFunction : public CMostPropertyBase {
public:
    CSyncDeallocateFunction();
    virtual ~CSyncDeallocateFunction();

private:
    int m_4[113];
};

class CSyncSinkInfoFunction : public CMostPropertyBase {
public:
    CSyncSinkInfoFunction();
    virtual ~CSyncSinkInfoFunction();

private:
    int m_4[134];
};

class CSyncConnectFunction : public CMostPropertyBase {
public:
    CSyncConnectFunction();
    virtual ~CSyncConnectFunction();

private:
    int m_4[136];
};

class CSyncDisconnectFunction : public CMostPropertyBase {
public:
    CSyncDisconnectFunction();
    virtual ~CSyncDisconnectFunction();

private:
    int m_4[113];
};

class CSyncSinkNameFunction : public CMostPropertyBase {
public:
    CSyncSinkNameFunction();
    virtual ~CSyncSinkNameFunction();

private:
    int m_4[117];
};

class CSyncFunctionF00 : public CMostPropertyBase {
public:
    CSyncFunctionF00();
    virtual ~CSyncFunctionF00();

private:
    int m_4[117];
};

class CSyncFunctionFE1 : public CMostPropertyBase {
public:
    CSyncFunctionFE1();
    virtual ~CSyncFunctionFE1();

private:
    int m_4[148];
};

class CSyncFunctionFE2 : public CMostPropertyBase {
public:
    CSyncFunctionFE2();
    virtual ~CSyncFunctionFE2();

private:
    int m_4[125];
};

class CSyncFunctionFE3 : public CMostPropertyBase {
public:
    CSyncFunctionFE3();
    virtual ~CSyncFunctionFE3();

private:
    int m_4[148];
};

class CSyncFunctionFE4 : public CMostPropertyBase {
public:
    CSyncFunctionFE4();
    virtual ~CSyncFunctionFE4();

private:
    int m_4[125];
};

class CSyncLogicalDeviceBase : public CMostFblock {
public:
    CSyncLogicalDeviceBase(unsigned char instance, unsigned char fblock, CMostEventClient *client);
    virtual ~CSyncLogicalDeviceBase();
};

class CSyncLogicalDevice : public CSyncLogicalDeviceBase {
public:
    CSyncLogicalDevice(unsigned short key, CMostEventClient *client);
    virtual ~CSyncLogicalDevice();
    void registerProperties(unsigned instance) __asm__("FUN_09040f28");

private:
    CSyncFunction120 m_function120;
    CSyncFunction124 m_function124;
    CSyncFunction125 m_function125;
    CSyncFunction106 m_function106;
    CSyncFunction105 m_function105;
    CSyncSourceInfoFunction m_sourceInfo;
    CSyncAllocateFunction m_allocate;
    CSyncDeallocateFunction m_deallocate;
    CSyncSinkInfoFunction m_sinkInfo;
    CSyncConnectFunction m_connect;
    CSyncDisconnectFunction m_disconnect;
    CSyncSinkNameFunction m_sinkName;
    CSyncFunctionF00 m_functionF00;
    CSyncFunctionFE1 m_functionFE1;
    CSyncFunctionFE2 m_functionFE2;
    CSyncFunctionFE3 m_functionFE3;
    CSyncFunctionFE4 m_functionFE4;
};

#endif
