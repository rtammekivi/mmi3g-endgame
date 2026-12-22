#ifndef CVCARDCTRL_H
#define CVCARDCTRL_H
#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"
#include "CTelList.h"

typedef CTelList<int> CTelIntList;

enum VCardSendState {
    VCARD_OK = 0,
    VCARD_TIMEOUT = 2,
    VCARD_INCOMPLETE = 3,
    VCARD_ABORT = 4,
    VCARD_ERROR = 5
};

enum VCardSendResult {
    SENDVCARD_OK = 0,
    SENDVCARD_TIMEOUT = 1,
    SENDVCARD_ABORT = 6,
    SENDVCARD_INCOMPLETE = 7
};

enum VCardImportResult {
    IMPORTRESULT_OK = 0,
    IMPORTRESULT_INCOMPLETE = 1,
    IMPORTRESULT_ABORT = 2
};

enum {
    BT_SERVICE_OPP = 64
};

class CTelephonyVCardService {
public:
    CTelephonyVCardService();
    virtual ~CTelephonyVCardService();
    virtual void onMessage(void *message);
    virtual void v3();
    virtual void requestSendVCards(const CTelIntList &ids, const CHBString &address);
    virtual void sendAvailableStorage(const int &device, const int &result);
    virtual void responseSendVCards(const int &result);

private:
    int m_4[26];
};

class CHBClientListener {
public:
    virtual ~CHBClientListener();
    virtual void notifyAvailable();
    virtual void notifyUnavailable();
};

class CVCardClient {
public:
    virtual ~CVCardClient();
    virtual void onMessage(void *message);

private:
    int m_4[3];
};

class CSGVCardClientBase : public CVCardClient, public CHBClientListener {
public:
    CSGVCardClientBase(const char *service);
    virtual ~CSGVCardClientBase();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual void notifyAvailable();
    virtual void notifyUnavailable();
    void request(unsigned id, bool start) __asm__("FUN_08fddd2c");
    int disconnect() __asm__("FUN_0899c874");
    int sendVCards(const CTelIntList &ids) __asm__("FUN_0899c8b0");

private:
    void *m_broker;
    int m_24;
};

class CBluetoothClient {
public:
    virtual ~CBluetoothClient();
    virtual void onMessage(void *message);

private:
    int m_4[3];
};

class CSGBluetoothClientBase : public CBluetoothClient, public CHBClientListener {
public:
    CSGBluetoothClientBase(const char *service);
    virtual ~CSGBluetoothClientBase();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int v24();
    virtual int v25();
    virtual int v26();
    virtual int v27();
    virtual int v28();
    virtual int v29();
    virtual int v30();
    virtual int v31();
    virtual int v32();
    virtual int v33();
    virtual int v34();
    virtual int v35();
    virtual int v36();
    virtual int v37();
    virtual int v38();
    virtual int v39();
    virtual int v40();
    virtual int v41();
    virtual int v42();
    virtual int v43();
    virtual int v44();
    virtual int v45();
    virtual int v46();
    virtual void notifyAvailable();
    virtual void notifyUnavailable();
    int connectService(const CHBString &address, const int &service) __asm__("FUN_0895f12c");
    int disconnectService(const CHBString &address, const int &service) __asm__("FUN_0895f170");

private:
    void *m_broker;
    int m_24;
};

class CTelephonyContext {
public:
    const CHBString &getOwnAddress() const { return m_ownAddress; }

private:
    char m_0[0xc4];
    CHBString m_ownAddress;
};

class CVCardCtrl : public CTelephonyVCardService, public CSGVCardClientBase, public CSGBluetoothClientBase {
public:
    CVCardCtrl(CTelephonyContext *context) __asm__("FUN_0899cb14");
    virtual ~CVCardCtrl();
    virtual void requestSendVCards(const CTelIntList &ids, const CHBString &address) __asm__("FUN_0899cc08");
    CTelephonyContext *getContext() __asm__("FUN_0899c8f0");
    virtual void notifyAvailable() __asm__("FUN_0899c858");
    virtual void notifyUnavailable() __asm__("FUN_0899c866");
    virtual void responseConnectService(const CHBString &address, const CHBString &name, const int &service, const int &result) __asm__("FUN_0899cdb8");
    virtual void responseDisconnectService(const CHBString &address, const int &service, const int &result) __asm__("FUN_0899cd18");
    virtual void responseSendVCard(const int &result) __asm__("FUN_0899c910");
    virtual void informationVCardsImportCompleted(const int &result) __asm__("FUN_0899c9ec");
    virtual void responseGetAvailableStorage(const int &result, int device) __asm__("FUN_0899ca8c");

private:
    CTelephonyContext *m_context;
    CTelIntList m_ids;
    int m_state;
    CHBString m_address;
};

class CPBVCTraceCBServer {
public:
    static CPBVCTraceCBServer *getInstance() __asm__("FUN_089a2ce8");
    virtual ~CPBVCTraceCBServer();
    virtual void v2();
    virtual void setState(int id, const int &state);
};

#endif
