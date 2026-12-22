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
    CSmsSubmitMessage();
    ~CSmsSubmitMessage();
    CSmsSubmitMessage &operator=(const CSmsSubmitMessage &other) __asm__("FUN_08962b84");
    void setValidity(const CSmsValidity &validity) __asm__("FUN_08f78b44");
    void setStatusReport(const int &requested) __asm__("FUN_08f78b80");

private:
    int m_data[20];
};

class CSmsFolderMap {
public:
    CSmsFolderMap(int count);
    ~CSmsFolderMap();

private:
    int m_data[5];
};

struct CSmsEntry {
    int m_index;
    int m_folder;
    int m_status;
    CHBString m_name;
    CHBString m_number;
};

class CSmsEntryList {
public:
    CSmsEntryList(int count);
    ~CSmsEntryList();
    const CSmsEntry &operator[](int i) const __asm__("FUN_08963148");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[11];
};

struct CSmsSendSettings {
    unsigned char m_validity;
    int m_statusReport;
    int m_format;
};

class CSmsStub {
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
    virtual void stub22();
    virtual void stub23();
    virtual void stub24();
    virtual void stub25();
    virtual void stub26();
    virtual void stub27();
    virtual void responseSetCenterNumber(const int &error);
    virtual void responseSetValidity(const int &error);
    virtual void responseSetStatusReport(const int &error);
    virtual void responseSetFormat(const int &error);

    void notify(unsigned id) __asm__("FUN_091a77ac");
    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");

    int &updateIndication() { return m_updateIndication; }
    CSmsSendSettings &sendSettings() { return m_sendSettings; }
    CHBString &centerNumber() { return m_centerNumber; }

private:
    int m_0[26];
    int m_updateIndication;
    CSmsSendSettings m_sendSettings;
    int m_124[18];
    CHBString m_centerNumber;
    int m_200[8];
};

class CSmsFolderStub {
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
    virtual void stub10();
    virtual void stub11();
    virtual void entryChanged(const int &change, const int &folder, const int &index, const int &status,
                              const CHBString &name, const CHBString &number);

private:
    int m_0[29];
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
    virtual void device1();
    virtual void device2();
    virtual void device3();
    virtual void device4();
    virtual void device5();
    virtual void device6();
    virtual void device7();
    virtual void setCenterNumber(int request, const CHBString &number);
};

class CSmsPresCntrlFSM {
public:
    void deviceReady(const int &device) __asm__("FUN_08973704");
    int active() const { return m_active; }

private:
    int m_0[16];
    int m_active;
    int m_68[8];
};

class CSmsDeviceListener {
public:
    virtual void listener0();

private:
    int m_0[4];
};

class CSmsPresentationController : public CSmsDeviceListener,
                                   public CSmsStub,
                                   public CSmsFolderStub,
                                   public CSmsShutdownClient {
public:
    void setCenterNumber(const CHBString &number) __asm__("FUN_08962054");
    void setValidity(const unsigned char &validity) __asm__("FUN_089620dc");
    void setStatusReport(const int &requested) __asm__("FUN_08962194");
    void setFormat(const int &format) __asm__("FUN_0896222c");
    void centerNumberChanged(const CHBString &number) __asm__("FUN_089622ac");
    void centerNumberSet(int request, int valid) __asm__("FUN_08962350");
    void deviceReady(int device) __asm__("FUN_089623f0");
    void selected(int valid) __asm__("FUN_08962448");
    void updateLists() __asm__("FUN_08962518");
    void requestShutdown() __asm__("FUN_08962c3c");
    void clear() __asm__("FUN_08962f8c");
    CHBString nameOf(int folder, int index) __asm__("FUN_08963180");
    void notifyEntryChanged(int change, int folder, const CSmsEntry &entry) __asm__("FUN_08963228");

private:
    CSmsDevice *m_device;
    CSmsSubmitMessage m_submit;
    int m_572[17];
    CSmsPresCntrlFSM m_fsm;
    int m_indication;
    CSmsFolderMap m_folders;
    CSmsEntryList m_entries;
    int m_trigger;
    int m_816[7];
    int m_shutdown;
};

#endif
