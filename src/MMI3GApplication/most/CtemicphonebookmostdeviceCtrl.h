#ifndef CTEMICPHONEBOOKMOSTDEVICECTRL_H
#define CTEMICPHONEBOOKMOSTDEVICECTRL_H

#pragma interface

#include "CMostSubSystem.h"

extern const CHBTraceInfo phonebookTrace __asm__("d_09d08df4");

struct CMostRange {
    int m_first;
    int m_last;
};

class CPhonebookEntriesProperty {
public:
    virtual void v0();
    virtual void v1();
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
    virtual int insertRows(CMostRange range, int notify);
    virtual int deleteRows(CMostRange range, int notify);
    CMostRange range(int first, int last) __asm__("FUN_080a7010");
    CMostRange append(int position) __asm__("FUN_080a63a4");
    void setIndex(CMostRange range, unsigned short index) __asm__("FUN_080a18ec");
    int send() __asm__("FUN_08099b1a");

private:
    char m_4[80];
};

class CPhonebookType700Property : public CPhonebookEntriesProperty {
public:
    void setName(CMostRange range, int row, const CHBString &name) __asm__("FUN_0900bc64");
    void setNumber(CMostRange range, int row, const CHBString &number) __asm__("FUN_0900bc08");
    void setEntry(CMostRange range, int row, unsigned short entry) __asm__("FUN_0900bba0");
    void setCategory(CMostRange range, int row, unsigned char category) __asm__("FUN_0900bb38");
};

class CPhonebookType400Property : public CPhonebookEntriesProperty {
public:
    void setName(CMostRange range, int row, const CHBString &name) __asm__("FUN_0900c16c");
    void setNumber(CMostRange range, int row, const CHBString &number) __asm__("FUN_0900c110");
};

class CPhonebookType410Property : public CPhonebookEntriesProperty {
public:
    void setName(CMostRange range, int row, const CHBString &name) __asm__("FUN_0900c0b4");
    void setNumber(CMostRange range, int row, const CHBString &number) __asm__("FUN_0900c058");
    void setDate(CMostRange range, int row, const CHBString &date) __asm__("FUN_0900bffc");
    void setTime(CMostRange range, int row, const CHBString &time) __asm__("FUN_0900bfa0");
};

class CPhonebookType420Property : public CPhonebookEntriesProperty {
public:
    void setName(CMostRange range, int row, const CHBString &name) __asm__("FUN_0900bf44");
    void setNumber(CMostRange range, int row, const CHBString &number) __asm__("FUN_0900bee8");
    void setDate(CMostRange range, int row, const CHBString &date) __asm__("FUN_0900be8c");
    void setTime(CMostRange range, int row, const CHBString &time) __asm__("FUN_0900be30");
};

class CPhonebookType430Property : public CPhonebookEntriesProperty {
public:
    void setName(CMostRange range, int row, const CHBString &name) __asm__("FUN_0900bdd4");
    void setNumber(CMostRange range, int row, const CHBString &number) __asm__("FUN_0900bd78");
    void setDate(CMostRange range, int row, const CHBString &date) __asm__("FUN_0900bd1c");
    void setTime(CMostRange range, int row, const CHBString &time) __asm__("FUN_0900bcc0");
};

class CPhonebookInformationProperty : public CMostProperty {
public:
    int setStorage(unsigned char index, unsigned char storage) __asm__("FUN_090093c8");
    int setId(unsigned char index, unsigned short id) __asm__("FUN_09009324");
    int setName(unsigned char index, const CHBString &name) __asm__("FUN_09009564");
    int setNameCoding(unsigned char index, unsigned char coding) __asm__("FUN_09009508");
    int setAccess(unsigned char index, unsigned char access) __asm__("FUN_09009280");
    int setAvailable(unsigned char index, int available) __asm__("FUN_09009468");
    int setGroup(unsigned char index, unsigned char group) __asm__("FUN_090091dc");
    void resize(int count) __asm__("FUN_080a905e");
    int notify(int opType, int position, int count) __asm__("FUN_080ab100");
    unsigned char count() const { return m_count; }

private:
    char m_pad[144];
    unsigned char m_count;
};

class CPhonebookMemoryUsageProperty : public CMostProperty {
public:
    int setId(unsigned char index, unsigned short id) __asm__("FUN_0900908c");
    int setTotal(unsigned char index, unsigned short total) __asm__("FUN_09008fe8");
    int setUsed(unsigned char index, unsigned short used) __asm__("FUN_09008f44");
    void resize(int count) __asm__("FUN_080a905e");
    int notify(int opType, int position, int count) __asm__("FUN_080ab100");
};

class CPhonebookCapabilitiesProperty : public CMostProperty {
public:
    int setSearch(unsigned char v) __asm__("FUN_09008be8");
    int setSort(unsigned char v) __asm__("FUN_09008c40");
    int setDownload(unsigned char v) __asm__("FUN_09008c98");
    int setEdit(unsigned char v) __asm__("FUN_09008cf0");
};

class CPhonebookFblock {
public:
    void registerClient(void *client) __asm__("FUN_0808eec8");

    char m_0[660];
    CPhonebookInformationProperty information;
    char m_896[204];
    CPhonebookMemoryUsageProperty memoryUsage;
    char m_1188[304];
    CPhonebookType400Property type400;
    char m_1576[532];
    CPhonebookType410Property type410;
    char m_2192[532];
    CPhonebookType420Property type420;
    char m_2808[532];
    CPhonebookType430Property type430;
    char m_3424[532];
    CPhonebookEntriesProperty type500;
    char m_4040[532];
    CPhonebookEntriesProperty type600;
    char m_4656[532];
    CPhonebookType700Property type700;
    char m_5272[532];
    CPhonebookCapabilitiesProperty capabilities;
};

struct CPhonebookProperties {
    int m_type;
    int m_4;
    int m_8;
    int m_total;
    int m_used;
};

struct CPhonebookEntry {
    int m_0;
    const char *m_name;
    int m_index;
    int m_entry;
    const char *m_number;
    int m_category;
};

class CtemicphonebookPlatform {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual int onGetTelephoneBookProperties(const CtemicMostHandle *handle, int count, const int *types);
    virtual int onGetTelephoneBookEntries(const CtemicMostHandle *handle, int type, int first, int last);
    virtual int onGetStorageTypes(const CtemicMostHandle *handle);
    virtual int onDownloadTelephoneBooks(const CtemicMostHandle *handle, int count, const int *types);
};

class CtemicphonebookListener {
public:
    CtemicphonebookListener();
    virtual void l0();
};

class CHBSemaphore {
public:
    CHBSemaphore(int count, int limit);
    int wait(int timeout) __asm__("FUN_080804bc");
    void post() __asm__("FUN_08080678");

private:
    int m_0[7];
};

struct CPhonebookDownload {
    int m_0;
    int m_position;
};

class CtemicphonebookmostdeviceCtrl : public CMostSubSystem, public CtemicphonebookListener {
public:
    CtemicphonebookmostdeviceCtrl(const char *name, int instance, void *context);
    virtual int onCommand(void *api, const CMostMessage &msg) __asm__("FUN_089db350");
    virtual void onGetInformation(CtemicphonebookPlatform *api, const CMostMessage &msg) __asm__("FUN_089db660");
    virtual void onGetMemoryUsage(CtemicphonebookPlatform *api, const CMostMessage &msg) __asm__("FUN_089db7b0");
    virtual int RespGetProperties(int result, unsigned count, const CPhonebookProperties *properties) __asm__("FUN_089dcc30");
    virtual int RespGetTelephonebookEntries(int result, unsigned count, const CPhonebookEntry *entries) __asm__("FUN_089dbb80");
    virtual int RespGetStorageTypes(int result, unsigned count, const int *types, CHBDeviceInfoData *info) __asm__("FUN_089dc644");
    virtual int RespDownloadTelephoneBooks(int result) __asm__("FUN_089dc828");
    virtual int EventAvailability(int state) __asm__("FUN_089dc568");
    virtual CMostPayload getErrorInfo(int result) __asm__("FUN_089db584");
    void setPhoneBookAvailabilty(int available) __asm__("FUN_089db5c8");
    int getTelNumberType(int category) __asm__("FUN_089db920");
    void clearEntries() __asm__("FUN_089dc9b0");
    int startDownload(CtemicphonebookPlatform *api) __asm__("FUN_089dcb10");

private:
    static int succeeded(int error) { return error == 0; }
    int mapResult(int result) __asm__("FUN_089db334");
    CtemicphonebookPlatform *platform() __asm__("FUN_089ed8d0");
    static CPhonebookFblock *fblock(unsigned char instance, void *client, int flags) __asm__("FUN_089dce18");

    CPhonebookFblock *m_fblock;
    void *m_context;
    int m_downloading;
    unsigned char m_type;
    int m_last;
    int m_receiver;
    int m_downloaded;
    unsigned short m_total[7];
    unsigned short m_used[7];
    int m_available;
    CHBSemaphore m_semaphore;
    int m_7c;
    int m_position;
    int m_types[7];
    unsigned m_typeCount;
};

#endif
