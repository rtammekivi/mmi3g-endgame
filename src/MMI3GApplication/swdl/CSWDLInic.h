#ifndef CSWDLINIC_H
#define CSWDLINIC_H

#pragma interface

#include "CASWDLClient.h"
#include "CSWDLDevice.h"

class CSWDLInicClient : public CASWDLClient {
public:
    CSWDLInicClient(int network);
    virtual ~CSWDLInicClient();
    virtual void requestDownload();

private:
    char m_280[200];
};

class CSWDLInic : public CHBServiceBase, public CSPSwdlClientStub {
public:
    CSWDLInic();
    virtual ~CSWDLInic();
    virtual void onRequest();

private:
    CSWDLInicClient *m_client;
};

#endif
