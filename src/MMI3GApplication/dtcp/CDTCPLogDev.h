#ifndef CDTCPLOGDEV_H
#define CDTCPLOGDEV_H

#pragma interface

#include "../most/CHBLogFuncBase.h"

class CSyncDataInfoFunction : public CHBLogFuncBase {
public:
    CSyncDataInfoFunction();

private:
    char m_parameters[472 - sizeof(CHBLogFuncBase)];
};

class CDTCPFunction120 : public CHBLogFuncBase {
public:
    CDTCPFunction120();

private:
    char m_parameters[480 - sizeof(CHBLogFuncBase)];
};

class CDTCPControlPacketFunction : public CHBLogFuncBase {
public:
    CDTCPControlPacketFunction();

private:
    char m_parameters[596 - sizeof(CHBLogFuncBase)];
};

class CDTCPStatusFunction : public CHBLogFuncBase {
public:
    CDTCPStatusFunction();

private:
    char m_parameters[596 - sizeof(CHBLogFuncBase)];
};

class CDTCPCipherStatusFunction : public CHBLogFuncBase {
public:
    CDTCPCipherStatusFunction();

private:
    char m_parameters[520 - sizeof(CHBLogFuncBase)];
};

class CDTCPInfoFunction : public CHBLogFuncBase {
public:
    CDTCPInfoFunction();

private:
    char m_parameters[544 - sizeof(CHBLogFuncBase)];
};

class CDTCPFunction125 : public CHBLogFuncBase {
public:
    CDTCPFunction125();

private:
    char m_parameters[624 - sizeof(CHBLogFuncBase)];
};

class CDTCPLogDev : public CHBLogDevBase {
public:
    CDTCPLogDev(unsigned short address, CHBEventHandler *handler);
    virtual ~CDTCPLogDev();
    void registerFunctions(int reserved) __asm__("FUN_08fe5998");

private:
    int m_80[3];
    CSyncDataInfoFunction m_syncDataInfo;
    CDTCPFunction120 m_function120;
    CDTCPControlPacketFunction m_controlPacket;
    CDTCPStatusFunction m_status;
    CDTCPCipherStatusFunction m_cipherStatus;
    CDTCPInfoFunction m_info;
    CDTCPFunction125 m_function125;
};

#endif
