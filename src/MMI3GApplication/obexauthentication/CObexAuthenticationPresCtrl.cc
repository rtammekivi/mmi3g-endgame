/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN12CHBSqlColumnC1Ev=0x08f5b138 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN16CTelephonyClientC2EPKc=0x091ca6b4 _ZN16CTelephonyClientD2Ev=0x091ca720 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN21CProfileManagerClientC2EPKc=0x0919e090 _ZN21CProfileManagerClientD2Ev=0x0919e0fc _ZN23CHBDmsSqlClientListenerD2Ev=0x08f5b1f4 _ZN23CObexAuthenticationStubC2Ev=0x09196bdc _ZN23CObexAuthenticationStubD2Ev=0x09196c08 _ZN27CObexAuthenticationPresCtrlC1Ev=0x0888f184 _ZN27CObexAuthenticationPresCtrlD0Ev=0x0888f430 _ZN27CObexAuthenticationPresCtrlD1Ev=0x0888f2ec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CPresCtrlC2Ev=0x08075388 _ZN9CPresCtrlD2Ev=0x080753b4 _ZTV23CHBDmsSqlClientListener=0x09930108 _ZTV27CObexAuthenticationPresCtrl=0x09686cac _ZdlPv=0x0807e414 */
#pragma interface

#include "CHBTrace.h"
#include "../addressbook/CHBDmsSqlClient.h"

extern const CHBTraceInfo traceRespondWithKey __asm__("d_09cff9d0");
extern const CHBTraceInfo traceObexViewChanged __asm__("d_09cff9dc");
extern const CHBTraceInfo traceSetAuthenticationInfo __asm__("d_09cff9c4");
extern const CHBTraceInfo traceResponseAuthenticate __asm__("d_09cff9b8");
extern const CHBTraceInfo traceRequestSetAuthenticationInfo __asm__("d_09cffa00");
extern const CHBTraceInfo traceInformationAuthenticationRequired __asm__("d_09cff9e8");
extern const char s_09686e90[];
extern const char s_09686ea8[];
extern const char s_09686ebc[];
extern const char s_09686ec8[];
extern const char s_09686f44[];
extern const char s_09686f54[];
extern const char s_09686f14[];
extern const char s_09686f20[];
extern const char s_09686f30[];
extern const char s_09686f70[];
extern const char s_09686f40[];
extern const char s_09686f6c[];
extern const char s_09687008[];
extern const char s_09687014[];
extern const char s_09687020[];
extern const char s_09687038[];
extern const char s_0968704c[];
extern const char s_0968705c[];
extern const char s_09687050[];
extern const char s_09687054[];
extern const char s_0968709c[];
extern const char s_096870f0[];
extern const char s_09687140[];

extern const CHBString emptyString __asm__("d_09a6b4c0");

CHBDmsSqlClient *connectDms(const CHBString &name) __asm__("FUN_08f5b488");
int parseInt(const char *text) __asm__("FUN_0804c9d8");
unsigned toProfileId(unsigned profileNumber) __asm__("FUN_0888f170");

class CPresCtrl {
public:
    CPresCtrl();
    virtual ~CPresCtrl();
    virtual void v2();

private:
    int m_4[4];
};

class CObexAuthenticationStub {
public:
    CObexAuthenticationStub();
    virtual ~CObexAuthenticationStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    void responseSetAuthenticationInfo(const int &ok) __asm__("FUN_09196d48");
    void responseAuthenticationRequired(const CHBString &service, const int &userRequired,
                                        const CHBString &deviceName) __asm__("FUN_09196ddc");

private:
    int m_4[26];
};

class CServiceListener {
public:
    virtual ~CServiceListener();
    virtual void v2();
    virtual void v3();

protected:
    const void *m_attributes;

private:
    int m_8;
};

class CProfileManagerClientService {
public:
    virtual ~CProfileManagerClientService();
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
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();

private:
    int m_4[3];
};

struct CProfileManagerAttributes {
    int m_0[25];
    unsigned m_activeProfile;
    int m_104[18];
    int m_activeProfileState;
};

class CProfileManagerClient : public CProfileManagerClientService, public CServiceListener {
public:
    CProfileManagerClient(const char *name);
    virtual ~CProfileManagerClient();
    void connect(unsigned mask, int notify) __asm__("FUN_0919e278");
    int activeProfileState() const { return attributes()->m_activeProfileState; }
    const unsigned &activeProfile() const { return attributes()->m_activeProfile; }

private:
    const CProfileManagerAttributes *attributes() const { return (const CProfileManagerAttributes *)m_attributes; }
};

class CTelephonyClientService {
public:
    virtual ~CTelephonyClientService();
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

private:
    int m_4[3];
};

class CTelephonyClient : public CTelephonyClientService, public CServiceListener {
public:
    CTelephonyClient(const char *name);
    virtual ~CTelephonyClient();
    void connect(unsigned mask, int notify) __asm__("FUN_091ca89c");
    int requestAuthenticate(const unsigned &service, const CHBString &userId, const CHBString &passKey)
        __asm__("FUN_0888f0d0");
};

class CObexAuthenticationPresCtrl : public CPresCtrl,
                                    public CObexAuthenticationStub,
                                    public CHBDmsSqlClientListener,
                                    public CProfileManagerClient,
                                    public CTelephonyClient {
public:
    CObexAuthenticationPresCtrl();
    virtual ~CObexAuthenticationPresCtrl();
    virtual void requestSetAuthenticationInfo(const CHBString &service, const CHBString &userId,
                                              const CHBString &passKey) __asm__("FUN_0888fe34");
    virtual void v4();
    virtual void informationAuthenticationRequired(const int &service, int userRequired) __asm__("FUN_0888fed0");
    virtual void responseAuthenticate(const int &service, const int &error) __asm__("FUN_0888fd4c");
    virtual void v7();
    virtual void v8();
    virtual void valuesChanged(CHBDmsSqlView *view);
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId);

private:
    unsigned activeProfileNumber() __asm__("FUN_0888f554");
    void respondWithKey() __asm__("FUN_0888f57c");
    void obexViewChanged() __asm__("FUN_0888f618");
    void setAuthenticationInfo(int command, const CHBString &service, const CHBString &userId,
                               const CHBString &passKey) __asm__("FUN_0888fadc");

    CHBDmsSqlClient *m_dms;
    CHBDmsSqlTransaction *m_transaction;
    CHBString m_service;
    CHBString m_userId;
    CHBString m_passKey;
    int m_userRequired;
    CHBDmsSqlView *m_view;
    int m_command;
};

CObexAuthenticationPresCtrl::CObexAuthenticationPresCtrl()
    : CProfileManagerClient(s_09686e90),
      CTelephonyClient(s_09686ea8),
      m_dms(connectDms(s_09686ebc)),
      m_transaction(0)
{
    CProfileManagerClient::connect(0xc0000000, 1);
    CTelephonyClient::connect(0x80000003, 1);
}

CObexAuthenticationPresCtrl::~CObexAuthenticationPresCtrl()
{
    if (m_transaction != 0) {
        m_transaction->release();
        m_transaction = 0;
    }
}

unsigned CObexAuthenticationPresCtrl::activeProfileNumber()
{
    int state = activeProfileState();
    unsigned profile = activeProfile();
    if (state != 2)
        profile = 0;
    return profile;
}

void CObexAuthenticationPresCtrl::respondWithKey()
{
    CHBTrace trace(&traceRespondWithKey);
    unsigned service = parseInt(m_service.c_str());
    if (trace.isEnabled(64))
        trace.debug(s_09686ec8, service,
                    m_userId.c_str(), m_passKey.c_str());
    requestAuthenticate(service, m_userId, m_passKey);
}

void CObexAuthenticationPresCtrl::obexViewChanged()
{
    CHBTrace trace(&traceObexViewChanged);
    CHBSqlRow row;
    CHBSqlColumn column;
    const CHBSqlColumns *columns;
    unsigned count;
    unsigned size;
    size = m_view->status();
    columns = m_view->columns();
    CHBString deviceName;
    m_userId = emptyString;
    m_passKey = emptyString;
    if (columns != 0) {
        count = columns->count();
        for (unsigned i = 0; i < size; i++) {
            if (CHBSqlRowIndex(0) != m_view->fetchRow(i, &row)) {
                trace.info(s_09686f44);
                return;
            }
            for (unsigned j = 0; j < count; j++) {
                if (CHBSqlRowIndex(0) != columns->column(j, &column)) {
                    trace.info(s_09686f54);
                    return;
                }
                if (column.name() == s_09686f14)
                    deviceName = row.value(j).toPlainString();
                else if (column.name() == s_09686f20)
                    m_userId = row.value(j).toPlainString();
                else if (column.name() == s_09686f30)
                    m_passKey = row.value(j).toPlainString();
            }
        }
    }
    m_view->release();
    m_view = 0;
    if (m_passKey.length() != 0) {
        respondWithKey();
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_09686f70,
                        m_service.c_str(), m_userRequired ? s_09686f40 : s_09686f6c, deviceName.c_str());
        responseAuthenticationRequired(m_service, m_userRequired, deviceName.c_str());
    }
}

void CObexAuthenticationPresCtrl::setAuthenticationInfo(int command, const CHBString &service,
                                                        const CHBString &userId, const CHBString &passKey)
{
    CHBTrace trace(&traceSetAuthenticationInfo);
    m_command = command;
    m_service = service;
    m_userId = userId;
    m_passKey = passKey;
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            {
                CHBVariantListBuilder builder(2, 1);
                CHBVariant value;
                value = activeProfileNumber();
                builder.add(value);
                value = service;
                builder.add(value);
                CHBVariant arguments(builder.list());
                m_transaction->addStatement(s_09687008, 0, &arguments);
            }
            {
                CHBVariantListBuilder builder(4, 1);
                CHBVariant value;
                value = activeProfileNumber();
                builder.add(value);
                value = service;
                builder.add(value);
                value = userId;
                builder.add(value);
                value = passKey;
                builder.add(value);
                CHBVariant arguments(builder.list());
                m_transaction->addStatement(s_09687014, 0, &arguments);
            }
            m_transaction->execute();
        } else {
            trace.error(s_09687020);
        }
    } else {
        trace.error(s_09687038);
    }
}

void CObexAuthenticationPresCtrl::responseAuthenticate(const int &service, const int &error)
{
    CHBTrace trace(&traceResponseAuthenticate);
    CHBString serviceName;
    serviceName.format(s_0968704c, service);
    int ok = error == 0;
    if (trace.isEnabled(64))
        trace.debug(s_0968705c, serviceName.c_str(),
                    ok ? s_09687050 : s_09687054);
    if (!ok)
        setAuthenticationInfo(2, serviceName, emptyString, emptyString);
    responseSetAuthenticationInfo(ok);
}

void CObexAuthenticationPresCtrl::requestSetAuthenticationInfo(const CHBString &service, const CHBString &userId,
                                                               const CHBString &passKey)
{
    CHBTrace trace(&traceRequestSetAuthenticationInfo);
    if (trace.isEnabled(64))
        trace.debug(s_0968709c,
                    service.c_str(), userId.c_str(), passKey.c_str());
    setAuthenticationInfo(1, service, userId, passKey);
}

void CObexAuthenticationPresCtrl::informationAuthenticationRequired(const int &service, int userRequired)
{
    CHBTrace trace(&traceInformationAuthenticationRequired);
    m_service.format(s_0968704c, service);
    m_userRequired = userRequired;
    if (trace.isEnabled(64))
        trace.debug(s_096870f0,
                    m_service.c_str(), m_userRequired ? s_09686f40 : s_09686f6c);
    CHBVariantListBuilder builder(3, 1);
    CHBVariant value;
    unsigned profile = activeProfileNumber();
    value = toProfileId(profile);
    builder.add(value);
    value = profile;
    builder.add(value);
    value = m_service;
    builder.add(value);
    CHBVariant arguments(builder.list());
    m_view = m_dms->createView(this, s_09687140, 0, -1, 0, 0, &arguments, -1);
}
