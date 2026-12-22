#ifndef CSMSPRESENTATIONCONTROLLER_H
#define CSMSPRESENTATIONCONTROLLER_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

enum {
    SMS_NOTIFY_UPDATE_INDICATION = 0xc0000000,
    SMS_NOTIFY_SEND_SETTINGS = 0xc0000001,
    SMS_NOTIFY_CENTER_NUMBER = 0xc0000005
};

class CSmsValidity {
public:
    CSmsValidity(unsigned char period);
    ~CSmsValidity();

private:
    void *m_vtable;
    int m_data[7];
};

class CSmsSubmitMessage {
public:
    CSmsSubmitMessage(const CSmsSubmitMessage &other);
    CSmsSubmitMessage();
    ~CSmsSubmitMessage();
    CSmsSubmitMessage &operator=(const CSmsSubmitMessage &other) __asm__("FUN_08962b84");
    void setValidity(const CSmsValidity &validity) __asm__("FUN_08f78b44");
    void setStatusReport(const int &requested) __asm__("FUN_08f78b80");

private:
    int m_data[20];
};

class CSmsFolder {
public:
    CSmsFolder();

    int m_storage;
    short m_total;
    short m_used;
};

class CSmsFolderMap {
public:
    CSmsFolderMap();
    CSmsFolderMap(int count);
    ~CSmsFolderMap();
    CSmsFolderMap &operator=(const CSmsFolderMap &other) __asm__("FUN_08964040");
    void append(const CSmsFolder &folder) __asm__("FUN_08964e78");

private:
    int m_data[5];
};

class CSmsTime {
public:
    CSmsTime() {}
    ~CSmsTime() {}

    short m_year;
    unsigned char m_month;
    unsigned char m_day;
    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
};

class CSmsEntry {
public:
    CSmsEntry();
    ~CSmsEntry();
    CSmsEntry &operator=(const CSmsEntry &other) __asm__("FUN_08961fb8");

    int m_index;
    int m_storage;
    CHBString m_number;
    CHBString m_name;
    int m_type;
    int m_status;
    CSmsTime m_time;
    unsigned char m_reference;
    unsigned char m_partCount;
    unsigned char m_part;
};

class CSmsMessage {
public:
    CSmsMessage();
    ~CSmsMessage();

    int m_storage;
    CHBString m_number;
    CHBString m_name;
    int m_type;
    int m_status;
    CHBString m_text;
    CSmsTime m_time;
    unsigned char m_reference;
    unsigned char m_partCount;
    unsigned char m_part;
};

class CSmsStatusReport {
public:
    CSmsStatusReport();
    ~CSmsStatusReport();

    int m_storage;
    CHBString m_number;
    CHBString m_name;
    int m_messageStatus;
    int m_status;
    CSmsTime m_submitTime;
    CSmsTime m_dischargeTime;
};

class CSmsTimeStamp {
public:
    CSmsTimeStamp();
    CSmsTimeStamp(const CSmsTimeStamp &other);
    ~CSmsTimeStamp();

private:
    void *m_vtable;
    int m_data[4];
};

class CSmsAddress {
public:
    CSmsAddress();
    CSmsAddress(const CHBString &number);
    ~CSmsAddress();
    CHBString text() const __asm__("FUN_08f7d210");

private:
    void *m_vtable;
    int m_data[8];
};

struct CSmsConcatHeader8 {
    unsigned char m_reference;
    unsigned char m_partCount;
    unsigned char m_part;
};

struct CSmsConcatHeader16 {
    unsigned short m_reference;
    unsigned char m_partCount;
    unsigned char m_part;
};

struct CSmsDataCoding {
    unsigned char m_value;
    unsigned char m_extension[2];

    int isBinary() const { return (m_value >> 2) & 1; }
};

class CSmsPdu {
public:
    CSmsPdu(const CSmsSubmitMessage &submit);
    ~CSmsPdu();
    int decode(int status, const CHBString &data) __asm__("FUN_08f78450");
    int text(CHBString &text) __asm__("FUN_08f783e0");
    int status(unsigned char &status) __asm__("FUN_08f7833c");
    int dischargeTime(CSmsTimeStamp &time) __asm__("FUN_08f78304");
    int submitTime(CSmsTimeStamp &time) __asm__("FUN_08f782cc");
    int type(int &type) __asm__("FUN_08f77f54");
    int originator(CSmsAddress &address) __asm__("FUN_08f78144");
    int destination(CSmsAddress &address) __asm__("FUN_08f7817c");
    int recipient(CSmsAddress &address) __asm__("FUN_08f781b4");
    int dataCoding(CSmsDataCoding &coding) __asm__("FUN_08f78224");
    int concatHeader(CSmsConcatHeader8 &header) __asm__("FUN_08f7873c");
    int concatHeader(CSmsConcatHeader16 &header) __asm__("FUN_08f787e8");

private:
    int m_data[129];
};

class CSmsObject {
public:
    CSmsObject();
    int m_objectId;
    int m_index;
    int m_status;
    CHBString m_number;
};

class CSmsObjectList {
public:
    CSmsObjectList();
    ~CSmsObjectList();
    const CSmsObject &at(int i) const __asm__("FUN_08968180");
    const CSmsObject &first() const __asm__("FUN_089681b8");
    const CSmsObject &operator[](int i) const __asm__("FUN_089632d8");
    int count() const { return m_count; }
    void append(const CSmsObject &object) __asm__("FUN_0896516c");
    void clear() __asm__("FUN_08969abc");
    void remove(int first, int last) __asm__("FUN_08963d34");

private:
    int m_count;
    int m_data[6];
};

struct CSmsDeviceObjects {
    int m_device;
    int m_storage;
    int m_capacity;
    int m_used;
    CSmsObjectList m_objects;
};

class CSmsStorageBuffer {
public:
    CSmsStorageBuffer();
    CSmsStorageBuffer &operator=(const CSmsStorageBuffer &other) __asm__("FUN_08966d4c");
    CSmsDeviceObjects &operator[](int i) __asm__("FUN_08963310");
    void clear() __asm__("FUN_08969c48");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[13];
};

class CStringList {
public:
    CStringList(int count);
    CHBString &operator[](int i) __asm__("FUN_080643b4");
    const CHBString &operator[](int i) const __asm__("FUN_0806c590");
    ~CStringList();
    void append(const CHBString &value) __asm__("FUN_08064d54");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[3];
};

class CSmsNameResolver {
public:
    int resolve(const CStringList &numbers) __asm__("FUN_08836600");

private:
    int m_0[8];
};

class CSmsEntryList {
public:
    CSmsEntryList();
    CSmsEntryList(int count);
    ~CSmsEntryList();
    CSmsEntry &operator[](int i) __asm__("FUN_08963148");
    const CSmsEntry &operator[](int i) const __asm__("FUN_08963148");
    CSmsEntryList &operator=(const CSmsEntryList &other) __asm__("FUN_08964190");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[11];
};

class CSmsSortedEntryList : public CSmsEntryList {
public:
    CSmsSortedEntryList(int capacity);
    ~CSmsSortedEntryList();
    int append(const CSmsEntry &entry) __asm__("FUN_0896526c");

private:
    int m_order[2];
};

struct CSmsSendSettings {
    unsigned char m_validity;
    int m_statusReport;
    int m_storeOnSend;
};

class CHBStubBase {
public:
    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");
};

class CIdList {
public:
    CIdList();
    CIdList(int capacity);
    CIdList(const CIdList &other);
    ~CIdList();
    int &operator[](int i) __asm__("FUN_08073230");
    const int &operator[](int i) const __asm__("FUN_08073230");
    void append(const int &value) __asm__("FUN_0806dfe8");
    void resize(int count, const int &fill) __asm__("FUN_0806de7c");
    int indexOf(const int &value) const __asm__("FUN_08080b28");
    void remove(int first, int last) __asm__("FUN_08080b58");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[3];
};

class CSmsListItem {
public:
    CSmsListItem();
    CSmsListItem(const CSmsListItem &other);
    ~CSmsListItem();

    int m_storage;
    int m_index;
    int m_status;
    CHBString m_data;
    CHBString m_name;
};

class CSmsItemList {
public:
    CSmsItemList();
    CSmsItemList(int count);
    ~CSmsItemList();
    CSmsListItem &operator[](int i) __asm__("FUN_08969814");
    const CSmsListItem &operator[](int i) const __asm__("FUN_08834bd8");
    void clear() __asm__("FUN_08964250");
    void reserve(int count) __asm__("FUN_0895e7e4");
    void append(const CSmsListItem &item) __asm__("FUN_0896482c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[7];
};

class CSmsRequestMap {
public:
    int insert(const int &request, const int &source) __asm__("FUN_08966408");
    int find(const int &request) const __asm__("FUN_08965930");
    const int &operator[](int i) const __asm__("FUN_08963fa0");
    void remove(int i) __asm__("FUN_08965a08");

private:
    int m_data[7];
};

void reportError(int code, const char *text, int a, int b) __asm__("FUN_090281c8");

class CSmsStub : public CHBStubBase {
public:
    virtual void stub0();
    virtual void stub1();
    virtual void stub2();
    virtual void stub3();
    virtual void responseSelect(const int &error);
    virtual void stub5();
    virtual void updateFolders(const CSmsFolderMap &folders);
    virtual void updateEntries(const CSmsEntryList &entries);
    virtual void updateCount(int count);
    virtual void updateCenterNumber(const CHBString &number);
    virtual void updateMode(int mode);
    virtual void stub11();
    virtual void stub12();
    virtual void stub13();
    virtual void stub14();
    virtual void stub15();
    virtual void stub16();
    virtual void stub17();
    virtual void stub18();
    virtual void stub19();
    virtual void stub20();
    virtual void stub21();
    virtual void responseReadMessage(const int &error, const CSmsMessage &message);
    virtual void responseSetRead(const int &error);
    virtual void responseSendText(const int &error);
    virtual void responseStoreText(const int &error);
    virtual void responseDelete(const int &error);
    virtual void responseDeleteAll(const int &error);
    virtual void responseSetCenterNumber(const int &error);
    virtual void responseSetValidity(const int &error);
    virtual void responseSetStatusReport(const int &error);
    virtual void responseSetStoreOnSend(const int &error);
    virtual void responseStatusReport(const int &error, const CSmsStatusReport &report);

    void notify(unsigned id) __asm__("FUN_091a77ac");

    int &updateIndication() { return m_updateIndication; }
    CSmsSendSettings &sendSettings() { return m_sendSettings; }
    CHBString &centerNumber() { return m_centerNumber; }

protected:
    int m_0[26];
    int m_updateIndication;
    CSmsSendSettings m_sendSettings;
    int m_124[5];
    CSmsEntryList m_publishedEntries;
    int m_192;
    CHBString m_centerNumber;
    int m_200[8];
};

class CSmsFolderStub : public CHBStubBase {
public:
    virtual void stub0();
    virtual void stub1();
    virtual void stub2();
    virtual void stub3();
    virtual void updateBusy(int busy);
    virtual void stub5();
    virtual void stub6();
    virtual void stub7();
    virtual void stub8();
    virtual void stub9();
    virtual void responseSendPdu(const int &error);
    virtual void responseStorePdu(const int &error);
    virtual void entryChanged(const int &change, const int &storage, const int &index, const int &status,
                              const CHBString &name, const CHBString &number);
    virtual void responseList(const int &error, const CSmsItemList &items);
    void responsePdu(const int &error, const CHBString &data) __asm__("FUN_08969194");
    int connected() const { return m_connected; }

private:
    int m_0[26];
    int m_connected;
    int m_112[2];
};

class CSmsShutdownClient {
public:
    virtual void stub0();
    virtual void stub1();
    virtual void stub2();
    virtual void stub3();
    virtual void responseShutdown(const int &state);
    virtual void stub5();
    virtual void stub6();
    virtual void shutdownComplete(const int &error);

private:
    int m_0[28];
};

class CSmsDevice {
public:
    virtual void device0();
    virtual void sendPdu(int request, const CSmsObject &object, int store, int mode);
    virtual void device2();
    virtual int sendText(int request, const CHBString &number, const CHBString &text, int store, int mode);
    virtual void storePdu(int request, const CSmsObject &object, int storage);
    virtual int storeText(int request, const CHBString &number, const CHBString &text, int storage);
    virtual void deleteObjects(int request, const CIdList &objects, int mode);
    virtual void setRead(int request, int object);
    virtual void setCenterNumber(int request, const CHBString &number);
};

class CSmsPresCntrlActions {
public:
    virtual void action0();
    virtual void action1();
    virtual void action2();
    virtual void connected();
    virtual void disconnected();
};

class CSmsPresCntrlFSM {
public:
    enum State { SmsPresCntrl, NotConnected, Connected, NoState = 6 };

    void onEventConStateChanged() __asm__("FUN_08973334");
    int isInState(int state) __asm__("FUN_08972b3c");
    void exitState(int state) __asm__("FUN_08972b74");
    void enterState(int state) __asm__("FUN_089730cc");
    void deviceReady(const int &device) __asm__("FUN_08973704");
    void downloadFinished(const int &valid) __asm__("FUN_08973530");
    void dataChanged() __asm__("FUN_08972d7c");
    void namesResolved(const CStringList &names) __asm__("FUN_08972eb0");
    int active() const { return m_active; }
    void setActive(int active) { m_active = active; }

private:
    int m_0[4];
    CSmsPresCntrlActions *m_actions;
    int m_initial[7];
    int m_state;
    int m_busy;
    int m_deviceConnected;
    int m_serviceConnected;
    int m_active;
};

class CSmsDeviceListener {
public:
    virtual void listener0();
    virtual void listener1();
    virtual void listener2();
    virtual void listener3();
    virtual void listener4();
    virtual void deviceDownloadFinished(int request, const CSmsStorageBuffer &storages, int valid);
    virtual void listener6();
    virtual void listener7();
    virtual void listener8();
    virtual void deviceStatusChanged(int request, int valid, int oldDevice, int objectId, int newDevice,
                                     const CSmsObject &object);
    virtual void listener10();
    virtual const CSmsSubmitMessage &submitMessage();

private:
    int m_0[4];
};

class CSmsPresentationController : public CSmsDeviceListener,
                                   public CSmsStub,
                                   public CSmsFolderStub,
                                   public CSmsShutdownClient {
public:
    CSmsStorageBuffer &storages() __asm__("FUN_08962c18");
    CSmsPresCntrlFSM &fsm() __asm__("FUN_08962bf0");
    int isShutdown() __asm__("FUN_08969690");
    void setCenterNumber(const CHBString &number) __asm__("FUN_08962054");
    void setValidity(const unsigned char &validity) __asm__("FUN_089620dc");
    void setStatusReport(const int &requested) __asm__("FUN_08962194");
    void setStoreOnSend(const int &store) __asm__("FUN_0896222c");
    void centerNumberChanged(const CHBString &number) __asm__("FUN_089622ac");
    void centerNumberSet(int request, int valid) __asm__("FUN_08962350");
    void deviceReady(int device) __asm__("FUN_089623f0");
    void selected(int valid) __asm__("FUN_08962448");
    void updateLists() __asm__("FUN_08962518");
    void requestShutdown() __asm__("FUN_08962c3c");
    void clear() __asm__("FUN_08962f8c");
    CHBString nameOf(int storage, int index) __asm__("FUN_08963180");
    void notifyEntryChanged(int change, int device, const CSmsObject &object) __asm__("FUN_08963228");
    void setRead(const int &index) __asm__("FUN_08963354");
    void readPdu(const int &index) __asm__("FUN_089634b8");
    void readStatusReport(const int &index) __asm__("FUN_08963620");
    void readMessage(const int &index) __asm__("FUN_089639d0");
    void requestSendText(const CHBString &number, const CHBString &text) __asm__("FUN_08966b08");
    void requestSendPdu(const CHBString &data) __asm__("FUN_08966a3c");
    void requestStorePdu(const CHBString &data, const int &storage) __asm__("FUN_08966454");
    void requestStoreText(const CHBString &number, const CHBString &text, const int &storage) __asm__("FUN_08966960");
    void requestDelete(const int &index) __asm__("FUN_089667bc");
    void requestDeleteAll(const int &storage, const int &status) __asm__("FUN_08966550");
    void requestList(const int &storage) __asm__("FUN_08964b1c");
    void downloadFinished(int request, const CSmsStorageBuffer &storages, int valid) __asm__("FUN_08966d9c");
    void copyNames(const CStringList &names, CSmsItemList &changed) __asm__("FUN_08964848");
    void requestNames() __asm__("FUN_08964348");
    int compare(const CSmsEntry &first, const CSmsEntry &second) __asm__("FUN_08961cd4");
    CSmsEntry decode(const CSmsObject &object) __asm__("FUN_0896269c");
    void convertTime(CSmsTimeStamp time, CSmsTime &converted) __asm__("FUN_089625e4");
    void storagesChanged(CSmsStorageBuffer &storages) __asm__("FUN_089652e0");
    void statusChanged(unsigned request, int valid, int oldDevice, int objectId, int newDevice, const CSmsObject &object)
        __asm__("FUN_08965544");
    void messageReceived(int device, int storage, int objectId, const CSmsObject &object) __asm__("FUN_089656fc");
    void messagesDeleted(unsigned request, int valid, const CIdList &objects) __asm__("FUN_08965a30");
    void messageSent(unsigned request, bool sent, bool stored, int device, int storage, const CSmsObjectList &objects)
        __asm__("FUN_08965c3c");
    void messageStored(unsigned request, int valid, int device, int storage, const CSmsObject &object)
        __asm__("FUN_08965f6c");

private:
    CSmsDevice *m_device;
    CSmsSubmitMessage m_submit;
    CSmsStorageBuffer m_storages;
    int m_628[3];
    CSmsPresCntrlFSM m_fsm;
    CSmsNameResolver m_names;
    int m_indication;
    CSmsFolderMap m_folders;
    CSmsEntryList m_entries;
    int m_trigger;
    CSmsRequestMap m_requests;
    int m_shutdown;
};

#endif
