#ifndef CBLUETOOTHSESSIONMETHODS_H
#define CBLUETOOTHSESSIONMETHODS_H

#pragma interface
#include "CHBLogFuncMethodUnclassified.h"
#include "CHBParaString.h"
#include "CHBParaNumber.h"

class CBluetoothSessionMethod210 : public CHBLogFuncMethodUnclassified {
public:
    CBluetoothSessionMethod210();
    virtual ~CBluetoothSessionMethod210();
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);

private:
    CHBParaInt16 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaInt16 m_parameter2;
    CHBParaUInt8 m_parameter3;
    CHBParaUInt8 m_parameter4;
};

class CBluetoothSessionMethod224 : public CHBLogFuncMethodUnclassified {
public:
    CBluetoothSessionMethod224();
    virtual ~CBluetoothSessionMethod224();
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);

private:
    CHBParaUInt8 m_parameter0;
    CHBParaUInt8 m_parameter1;
    CHBParaString m_parameter2;
    CHBParaShortStream m_parameter3;
    CHBParaFlag m_parameter4;
    CHBParaFlag m_parameter5;
};

class CBluetoothSessionMethod433 : public CHBLogFuncMethodUnclassified {
public:
    CBluetoothSessionMethod433();
    virtual ~CBluetoothSessionMethod433();
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);

private:
    CHBParaShortStream m_parameter0;
    CHBParaShortStream m_parameter1;
    CHBParaUInt8 m_parameter2;
    CHBParaUInt8 m_parameter3;
};

#endif
