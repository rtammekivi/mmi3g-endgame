#ifndef CSWDLMAINU_H
#define CSWDLMAINU_H

#pragma interface

#include "CASWDLClient.h"
#include "CSWDLDevice.h"

class CSWDLMainUClient : public CASWDLClient {
public:
    CSWDLMainUClient(int mode, const CHBString &name);
    virtual ~CSWDLMainUClient();
    virtual void requestDownload();

private:
    char m_280[176];
};

class CSWDLMainU : public CHBServiceBase, public CSPSwdlClientStub {
public:
    CSWDLMainU(int mode);
    virtual ~CSWDLMainU();
    virtual void onRequest();

private:
    CSWDLMainUClient *m_client;
};

#endif
