#ifndef CSWDLIOC_H
#define CSWDLIOC_H

#pragma interface

#include "CASWDLClient.h"
#include "CSWDLDevice.h"

class CSWDLIocClient : public CASWDLClient {
public:
    CSWDLIocClient(const CSWString &name, int hwVersion, int swVersion);
    virtual ~CSWDLIocClient();
    virtual void requestDownload();

private:
    char m_280[256];
};

class CSWDLIoc : public CHBServiceBase, public CSPSwdlClientStub {
public:
    CSWDLIoc();
    virtual ~CSWDLIoc();
    virtual void onRequest();

private:
    CSWDLIocClient *m_client;
};

#endif
