#ifndef CNAVDEVICELOCATIONINPUTCTRL_H
#define CNAVDEVICELOCATIONINPUTCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavLocationInputClient {
public:
    CSNCNavLocationInputClient();
    virtual ~CSNCNavLocationInputClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CHBStringList {
public:
    CHBStringList();
    ~CHBStringList();
    CHBStringList &operator=(const CHBStringList &other);

private:
    int m_0[4];
};

class CValueListGetStatus {
public:
    CValueListGetStatus();
    ~CValueListGetStatus();

    int m_state;
    int m_type;
    int m_list;
    int m_count;
    int m_flags;
    int m_20[3];
};

class CMatchPosition {
public:
    int distance() const __asm__("FUN_08e3a2f4");

private:
    int m_0[26];
};

class CLocationValue {
public:
    virtual ~CLocationValue();

private:
    int m_name;
    int m_count;
    int m_flags;
};

void copyLocationValues(CLocationValue *destination, const CLocationValue *source, int count) __asm__("FUN_081d8954");

struct CSNCNavLocationInputMessage;

class CSNCNavLocationInputProxy : public CHBRequestProxy {
public:
    void registerUpdate(unsigned id, CSNCNavLocationInputClient *client) __asm__("FUN_081d7e7c");
    void unregister(CSNCNavLocationInputClient *client) __asm__("FUN_081d7e90");
    void release() __asm__("FUN_081d7e34");
    CSNCNavLocationInputMessage *createMessage(int id) __asm__("FUN_081d7ea8");
    void transformCriteria(const CMostHandle &handle, const CSelectionCriteria &criteria) __asm__("FUN_081d7fa0");
    void selectionCriteriaDescription(const CMostHandle &handle, unsigned short language) __asm__("FUN_081d7efc");
    void valueCount(const CMostHandle &handle, const CSelectionCriteria &criteria, int type) __asm__("FUN_081d7ff8");
    void valueList(const CMostHandle &handle, const CSelectionCriteria &criteria, int start, unsigned char count, unsigned char mode) __asm__("FUN_081d8060");
    void bestMatch(const CMostHandle &handle, unsigned char mode, const CSelectionCriteria &criteria) __asm__("FUN_081d818c");
    void bestMatchPlus(const CMostHandle &handle, int start, int count, int type, unsigned char mode, unsigned char sorting, int flags, const CSelectionCriteria &criteria) __asm__("FUN_081d81f4");
    void prepareList(const CMostHandle &handle, const CSelectionCriteria &criteria, const CHBString &name) __asm__("FUN_081d8294");
    void listInfo(const CMostHandle &handle, const CSelectionCriteria &criteria, const CHBString &name, const CHBString &language) __asm__("FUN_081d8368");
    void translateList(const CMostHandle &handle, const CHBStringList &entries, const CHBString &name, const CHBString &from, const CHBString &to) __asm__("FUN_081d8860");
    const unsigned &errorId() const { return m_errorId; }
    const int &errorCode() const { return m_errorCode; }
    const int &errorInfo() const { return m_errorInfo; }

    int m_20[21];
    CValueListGetStatus m_status;
    int m_136[31];
    CMostHandle m_handle;
    int m_description;
    int m_criteria[8];
    int m_transformed[14];
    int m_valueCount;
    int m_valueCountState;
    unsigned char m_listState;
    unsigned char m_listCount;
    int m_values[4];
    int m_valueFlags[4];
    int m_spelling;
    int m_spellingCount;
    int m_spellingFlags;
    int m_detail[14];
    int m_matchState;
    int m_match[14];
    int m_matchFlags[4];
    int m_matchPlus;
    int m_matchPlusCount;
    int m_matchPlusType;
    int m_matchPlusMode;
    int m_matchPlusFlags;
    CMatchPosition m_matchPosition;
    unsigned m_errorId;
    int m_errorCode;
    int m_errorInfo;
    int m_preparedList;
    int m_listInfo[4];
    int m_translatedList;
};

CSNCNavLocationInputProxy *getCSNCNavLocationInputProxy(const char *name) __asm__("FUN_081d7e08");

class CNavExDeviceLocationInput {
public:
    CNavExDeviceLocationInput(int instance);
    ~CNavExDeviceLocationInput();
    int requestSelectionCriteriaDescription(const CMostHandle &handle, int &language) __asm__("FUN_08e24dd8");
    int requestValueCount(const CMostHandle &handle, CSelectionCriteria &criteria, int &type) __asm__("FUN_08e24fe0");
    int requestValueList(const CMostHandle &handle, CSelectionCriteria &criteria, int &start, unsigned char &count, unsigned char &mode) __asm__("FUN_08e250f8");
    int requestBestMatch(const CMostHandle &handle, unsigned char &mode, CSelectionCriteria &criteria) __asm__("FUN_08e253f8");
    int requestBestMatchPlus(const CMostHandle &handle, int &start, int &count, int &type, unsigned char &mode, unsigned char &sorting, int &flags, CSelectionCriteria &criteria) __asm__("FUN_08e25504");
    int requestPrepareList(CSelectionCriteria &criteria, CHBString &name) __asm__("FUN_08e256bc");
    int requestListInfo(CSelectionCriteria &criteria, CHBString &name, CHBString &language) __asm__("FUN_08e25794");
    int requestTranslateList(CHBStringList &entries, CHBString &name, CHBString &from, CHBString &to) __asm__("FUN_08e2697c");
    void responseSelectionCriteriaDescription(const CMostHandle &handle, const int &description) __asm__("FUN_08e2587c");
    void responseSelectionCriteria(const CMostHandle &handle, const int &criteria) __asm__("FUN_08e25948");
    void responseLocationDescriptionTransform(const CMostHandle &handle, const int &location) __asm__("FUN_08e25a3c");
    void responseValueCount(const CMostHandle &handle, const int &count, const int &state) __asm__("FUN_08e25b30");
    void responseValueList(const CMostHandle &handle, const unsigned char &state, const int &count, const int &values, const int &flags) __asm__("FUN_08e2676c");
    void responseValueSpell(const CMostHandle &handle, const int &spelling, const int &count, const int &flags) __asm__("FUN_08e25c28");
    void responseValueDetail(const CMostHandle &handle, const int &detail) __asm__("FUN_08e25d48");
    void responseBestMatch(const CMostHandle &handle, const int &state, const int &match, const int &flags) __asm__("FUN_08e265e0");
    void responseBestMatchPlus(const CMostHandle &handle, const int &match, const int &count, const int &type, const int &mode, const int &flags, int distance) __asm__("FUN_08e25e54");
    void responseListInfo(int target, const int &info) __asm__("FUN_08e263a4");
    void responseTranslateList(int target, const int &list) __asm__("FUN_08e2629c");
    void responseValueListStatus(const int &state, const int &type, const int &list, int count, const int &flags) __asm__("FUN_08e264ac");

private:
    int m_0[53];
};

class CNavDeviceLocationInputCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavLocationInputClient {
public:
    CNavDeviceLocationInputCtrl(int instance);
    virtual ~CNavDeviceLocationInputCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);
    int onCommand(const CMostEvent &event) __asm__("FUN_081c2884");
    void onConnected() __asm__("FUN_081c16ec");
    void onDisconnected() __asm__("FUN_081c1734");
    void sendMOSTError(const CMostHandle &handle, unsigned id, int code, int info) __asm__("FUN_081c1c70");
    void sendMOSTParamError(const CMostHandle &handle, unsigned id) __asm__("FUN_081c2178");
    void requestSDS_ReleaseList(const CMostHandle &handle) __asm__("FUN_081c1760");
    void requestSDS_GetListInfo(const CMostHandle &handle) __asm__("FUN_081c21e8");
    void requestSDS_PrepareList(const CMostHandle &handle) __asm__("FUN_081c228c");
    void requestTryBestMatchPlus(const CMostHandle &handle) __asm__("FUN_081c231c");
    void requestTryBestMatch(const CMostHandle &handle) __asm__("FUN_081c23f8");
    void requestValueDetailGet(const CMostHandle &handle) __asm__("FUN_081c247c");
    void requestValueSpellGet(const CMostHandle &handle) __asm__("FUN_081c24f0");
    void requestValueListGet(const CMostHandle &handle) __asm__("FUN_081c2564");
    void requestValueCountGet(const CMostHandle &handle) __asm__("FUN_081c260c");
    void requestLocationDescriptionTransform(const CMostHandle &handle) __asm__("FUN_081c2688");
    void requestSelectionCriteria(const CMostHandle &handle) __asm__("FUN_081c26fc");
    void requestSelectionCriteriaDescription(const CMostHandle &handle) __asm__("FUN_081c2770");
    void requestSDS_TranslateList(const CMostHandle &handle) __asm__("FUN_081c27cc");
    void updateValueListGetStatus(const SNCUpdate &update) __asm__("FUN_081c15d4");
    void handleSelectionCriteriaDescription(const SNCUpdate &update) __asm__("FUN_081c179c");
    void handleSelectionCriteria(const SNCUpdate &update) __asm__("FUN_081c17ec");
    void handleLocationDescriptionTransform(const SNCUpdate &update) __asm__("FUN_081c183c");
    void handleValueCountGet(const SNCUpdate &update) __asm__("FUN_081c1890");
    void handleValueListGet(const SNCUpdate &update) __asm__("FUN_081c18e4");
    void handleValueSpellGet(const SNCUpdate &update) __asm__("FUN_081c1958");
    void handleValueDetailGet(const SNCUpdate &update) __asm__("FUN_081c19b8");
    void handleTryBestMatch(const SNCUpdate &update) __asm__("FUN_081c1a0c");
    void handleTryBestMatchPlus(const SNCUpdate &update) __asm__("FUN_081c1a6c");
    void handleSDS_ReleaseList(const SNCUpdate &update) __asm__("FUN_081c1b08");
    void handleSDS_PrepareList(const SNCUpdate &update) __asm__("FUN_081c1b5c");
    void handleSDS_GetListInfo(const SNCUpdate &update) __asm__("FUN_081c1bc8");
    void handleSDS_TranslateList(const SNCUpdate &update) __asm__("FUN_081c1c1c");
    void handleSendMOSTError(const SNCUpdate &update) __asm__("FUN_081c1de8");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavLocationInputProxy *m_proxy;
    CNavExDeviceLocationInput m_device;
    CHBLogger m_log;
};

#endif
