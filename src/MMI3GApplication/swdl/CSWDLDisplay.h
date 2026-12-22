#ifndef CSWDLDISPLAY_H
#define CSWDLDISPLAY_H

#pragma interface

#include "CASWDLClient.h"
#include "CSWDLDevice.h"

class CSWDLDisplayClient : public CASWDLClient {
public:
    CSWDLDisplayClient(const CHBString &name, int wide);
    virtual ~CSWDLDisplayClient();
    virtual void requestDownload();

private:
    char m_280[236];
};

class CSWDLDisplay : public CHBServiceBase, public CSPSwdlClientStub {
public:
    CSWDLDisplay();
    virtual ~CSWDLDisplay();
    virtual void onRequest();

private:
    CSWDLDisplayClient *m_client;
};

#endif
