#ifndef CDIAGNOSIS_H
#define CDIAGNOSIS_H

#pragma interface

#include "CDiagConfig.h"
#include "CDiagMessage.h"
#include "CDiagWrapper.h"

class CDiagBlockSource {
public:
    static CDiagBlockSource *instance() __asm__("FUN_08fd3bac");
    virtual int unpack(const CDiagParameter &from, CDiagParameters *to, unsigned type);
};

class CDiagOwnerBase {
public:
    virtual void o0();
    virtual void onExternData(int size, const unsigned char *data, int isNotification,
        const unsigned char *header, int channel);
    virtual void onMessage(const CDiagMessage *message);
    virtual int sendReply(int operation, int scope, int id, int subIndex, CDiagParameters *parameters,
        CDiagParameters *&result);
    virtual void o4();
    virtual void o5();
    virtual const char *configFile();
    virtual const char *logFile();
};

class CDiagOwner : public CDiagOwnerBase, public CDiagBlockSource {
public:
    static void setInstance(CDiagOwner *owner) __asm__("FUN_08fd33b0");
    static void setBlockSource(CDiagBlockSource *source) __asm__("FUN_08fd33c8");
};

class CDiagnosis : public CDiagDataListener, public CDiagTransport {
public:
    virtual ~CDiagnosis();
    virtual void onExternData(int size, const unsigned char *data, int isNotification, const unsigned char *header,
        unsigned char channel)
        __asm__("FUN_08fd376c");
    virtual void sendRequest(int operation, int scope, int id, short subIndex, CDiagParameters *parameters, int type);
    virtual int sendReply(int operation, int scope, int id, int subIndex, CDiagParameters *parameters,
        CDiagParameters *&result);
    void start(CDiagOwner *owner, const char *fallbackConfig) __asm__("FUN_08fd3414");
    void onMessage(const CDiagMessage *message) __asm__("FUN_08fd3a88");

private:
    CDiagOwner *m_owner;
    CDiagConfig *m_config;
    int m_isStarted;
};

#endif
