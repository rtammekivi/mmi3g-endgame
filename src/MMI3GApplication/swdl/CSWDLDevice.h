#ifndef CSWDLDEVICE_H
#define CSWDLDEVICE_H

#pragma interface

#include "CHBString.h"
#include "CSWString.h"
#include "CSWTimer.h"

class CASWDLClient;
class CSWDataList;

class CHBServiceBase {
public:
    CHBServiceBase();
    virtual ~CHBServiceBase();
    virtual void onRequest() = 0;

private:
    int m_4[4];
};

class CSPSwdlClientStub {
public:
    CSPSwdlClientStub();
    virtual ~CSPSwdlClientStub();
    virtual void onAttach();
    virtual void onDetach();
    virtual void onStubRequest() = 0;
    virtual void v5();
    virtual void v6();

private:
    int m_4[26];
};

#endif
