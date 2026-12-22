#ifndef CDIAGNOSESPEECHIMPL_H
#define CDIAGNOSESPEECHIMPL_H

#pragma interface

#include "CDiagnoseSpeechApi.h"

class CDiagnoseSpeechImpl {
public:
    virtual ~CDiagnoseSpeechImpl();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void startMonitoring(const CSpeechIntList &modes, const CHBString &path);
    virtual void stopMonitoring(const CSpeechIntList &modes, const CHBString &path);
    virtual void v23();
    virtual void reportG2pError(const unsigned char &code, const CHBString &text);

    int createApi() __asm__("FUN_086012f4");

private:
    int m_4[60];
    int m_listener[2];
    int m_fc[5];
    CDiagnoseSpeechApi *m_api;
    CHBString m_connection;
};

#endif
