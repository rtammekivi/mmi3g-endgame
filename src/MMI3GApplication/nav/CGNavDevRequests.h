#ifndef CGNAVDEVREQUESTS_H
#define CGNAVDEVREQUESTS_H

#pragma interface

#include "CGNavDevTypes.h"

class CNavTripDefinition {
public:
    explicit CNavTripDefinition(int capacity);
    CNavTripDefinition(const CNavTripDefinition &other);
    ~CNavTripDefinition();
    CNavTripDefinition &operator=(const CNavTripDefinition &other) __asm__("FUN_081d3a68");

private:
    int m_0[550];
};

class CNavTripStart {
public:
    CNavTripStart();
    ~CNavTripStart();
    CNavTripStart &operator=(const CNavTripStart &other) __asm__("FUN_08e3abb0");

private:
    int m_0[14];
};

class CNavTripChange {
public:
    CNavTripChange();
    ~CNavTripChange();

private:
    int m_0[53];
};

struct CNavRouteCriteria {
    int m_criteria[32];
};

const CNavRouteCriteria &navRouteCriteria(CNavRouteCriteria &criteria, int &count, const CNavRouteOption &options) __asm__("FUN_08d8a3b8");
const CNavTripDefinition &navTripDefinition(CNavTripDefinition &definition, const CNavRoute &route) __asm__("FUN_08d8b2b0");
const CNavTripStart &navTripStart(CNavTripStart &start, const CNavLocation &location) __asm__("FUN_08d89e58");
const CGSegmentId &navSegmentId(CGSegmentId &segmentId, const CGNavDevSegmentId &source) __asm__("FUN_08d8afe4");

class CGNavDevFunction {
public:
    int send() __asm__("FUN_08c6d43a");
};

class CGNavDevRouteHandleValue {
public:
    short get() const __asm__("FUN_0809d2a8");

private:
    int m_0[1];
};

class CGNavDevKillRoute : public CGNavDevFunction {
public:
    int setRouteHandle(unsigned short routeHandle) __asm__("FUN_08d70ccc");
    int prepare() __asm__("FUN_0819012c");
};

class CGNavDevCalculateRoute : public CGNavDevFunction {
public:
    void setRouteHandle(unsigned short routeHandle) __asm__("FUN_08d70d24");
    int setOptions(unsigned short options) __asm__("FUN_08d70d7c");
    int prepare() __asm__("FUN_081906b0");
    const CGNavDevRouteHandleValue &routeHandle() const { return m_routeHandle; }

private:
    int m_0[108];
    CGNavDevRouteHandleValue m_routeHandle;
};

class CGNavDevNewTrip : public CGNavDevFunction {
public:
    const CGNavDevRouteHandleValue &routeHandle() const { return m_routeHandle; }

private:
    int m_0[131];
    CGNavDevRouteHandleValue m_routeHandle;
};

class CGNavDevStartGuidance : public CGNavDevFunction {
public:
    void setRouteHandle(unsigned short routeHandle) __asm__("FUN_08d7271c");
    int prepare() __asm__("FUN_08193974");
};

class CGNavDevStopGuidance : public CGNavDevFunction {
public:
    int clear() __asm__("FUN_08c666fc");
    int prepare() __asm__("FUN_08c66730");
};

class CGNavDevImportTours : public CGNavDevFunction {
public:
    int prepare() __asm__("FUN_081a6f80");
};

class CGNavDevByteValue {
public:
    unsigned char get() const { return value(); }

private:
    int value() const __asm__("FUN_0809d03c");

    int m_0[6];
};

class CGNavDevIntValue {
public:
    int get() const __asm__("FUN_0809d03c");

private:
    int m_0[6];
};

class CGNavDevShortValue {
public:
    unsigned short get() const { return value(); }

private:
    int value() const __asm__("FUN_0809d2a8");

    int m_0[6];
};

class CGNavDevDatabaseLanguages : public CGNavDevFunction {
public:
    int prepare() __asm__("FUN_08187ac8");
};

class CGNavDevDatabaseLanguage : public CGNavDevFunction {
public:
    int setFirst(unsigned char first) __asm__("FUN_08d77210");
    int setSecond(unsigned char second) __asm__("FUN_08d77250");
    int setVariant(unsigned short variant) __asm__("FUN_08d77290");
    const CGNavDevByteValue &first() const { return m_first; }
    const CGNavDevByteValue &second() const { return m_second; }
    const CGNavDevShortValue &variant() const { return m_variant; }
    const CGNavDevByteValue &loadStatus() const { return m_loadStatus; }

private:
    int m_0[106];
    CGNavDevByteValue m_first;
    CGNavDevByteValue m_second;
    CGNavDevShortValue m_variant;
    CGNavDevByteValue m_loadStatus;
};

class CGNavDevStatusValue {
public:
    short get() const { return value(); }

private:
    int value() const __asm__("FUN_0809d03c");

    int m_0[6];
};

class CGNavDevOperability : public CGNavDevFunction {
public:
    const CGNavDevStatusValue &status() const { return m_status; }

private:
    int m_0[106];
    CGNavDevStatusValue m_status;
};

class CGNavDevSpeechLanguages : public CGNavDevFunction {
public:
    int prepare() __asm__("FUN_08195d40");
};

class CGNavDevSpeechLanguage : public CGNavDevFunction {
public:
    const CGNavDevByteValue &first() const { return m_first; }
    const CGNavDevByteValue &second() const { return m_second; }
    const CGNavDevShortValue &variant() const { return m_variant; }

private:
    int m_0[106];
    CGNavDevByteValue m_first;
    CGNavDevByteValue m_second;
    CGNavDevShortValue m_variant;
};

class CGNavDevSpeechSpeaker : public CGNavDevFunction {
public:
    int setSpeaker(unsigned char speaker) __asm__("FUN_08d78720");
    int prepare() __asm__("FUN_081965d0");
    int sendWithMode(int mode) __asm__("FUN_08c5ae20");
    const CGNavDevByteValue &speaker() const { return m_speaker; }
    const CGNavDevByteValue &loadStatus() const { return m_loadStatus; }

private:
    int m_0[106];
    CGNavDevByteValue m_speaker;
    CGNavDevByteValue m_loadStatus;
};

class CGNavDevTextValue {
public:
    int setValueString(const CHBString &text) __asm__("FUN_08c57c08");

private:
    int m_0[8];
};

class CGNavDevFieldMask {
public:
    int isMarked(int index) const __asm__("FUN_0809b520");
    void mark(int index) __asm__("FUN_0809b566");

private:
    int m_0[19];
};

class CGNavDevVoiceRequest : public CGNavDevFunction {
public:
    const CGNavDevIntValue &flags() const { return m_flags; }

private:
    int m_0[106];
    CGNavDevIntValue m_flags;
};

class CGNavDevVoiceAdvice : public CGNavDevFunction {
public:
    int setAdvice(unsigned char advice) __asm__("FUN_08d79fa8");
    int clear() __asm__("FUN_08196898");
    int prepare() __asm__("FUN_081968b0");
};

class CGNavDevGuidanceMode : public CGNavDevFunction {
public:
    int setMode(unsigned char mode) __asm__("FUN_08d79f68");
    int prepare() __asm__("FUN_081940f0");
    int sendWithMode(int mode) __asm__("FUN_08c5ae20");
};

class CGNavDevVoiceOutput : public CGNavDevFunction {
public:
    int setHandle(unsigned short handle) __asm__("FUN_08d7a000");
    int setCommand(unsigned short command) __asm__("FUN_08d7a058");
    int setUtterance(const CHBString &utterance) __asm__("FUN_08d7a0b0");
    int prepare() __asm__("FUN_081a6990");
    const CGNavDevRouteHandleValue &resultHandle() const { return m_resultHandle; }

private:
    int m_0[83];
    CGNavDevFieldMask m_fields;
    int m_198[6];
    CGNavDevShortValue m_handle;
    CGNavDevShortValue m_command;
    CGNavDevTextValue m_utterance;
    int m_200[4];
    CGNavDevRouteHandleValue m_resultHandle;
};

class CGNavDevNotifiedFunction {
};

class CGNavDevFunctions {
public:
    virtual void slot0();
    static int deviceId() __asm__("FUN_081a9684");
    const unsigned char &instance() const { return m_instance; }
    CGNavDevNotifiedFunction *find(unsigned short functionId) __asm__("FUN_08d89134");
    CGNavDevVoiceAdvice *voiceAdvice() __asm__("FUN_081a8fdc");
    CGNavDevVoiceRequest *voiceRequest() __asm__("FUN_081a8ff4");
    CGNavDevGuidanceMode *guidanceMode() __asm__("FUN_081a8e44");
    CGNavDevVoiceOutput *voiceOutput() __asm__("FUN_081a95c4");
    CGNavDevDatabaseLanguages *databaseLanguages() __asm__("FUN_081a8a88");
    CGNavDevDatabaseLanguage *databaseLanguage() __asm__("FUN_081a8a9c");
    CGNavDevOperability *operability() __asm__("FUN_081a8b50");
    CGNavDevSpeechLanguages *speechLanguages() __asm__("FUN_081a8f7c");
    CGNavDevSpeechLanguage *speechLanguage() __asm__("FUN_081a8f94");
    CGNavDevSpeechSpeaker *speechSpeaker() __asm__("FUN_081a8fc4");
    CGNavDevNewTrip *newTrip() __asm__("FUN_081a8d08");
    CGNavDevKillRoute *killRoute() __asm__("FUN_081a8d30");
    CGNavDevCalculateRoute *calculateRoute() __asm__("FUN_081a8d58");
    CGNavDevStartGuidance *startGuidance() __asm__("FUN_081a8e14");
    CGNavDevStopGuidance *stopGuidance() __asm__("FUN_081a8e2c");
    CGNavDevImportTours *importTours() __asm__("FUN_081a95dc");

private:
    int m_4[15];
    unsigned char m_instance;
};

class CGNavDevAvailableLanguage {
public:
    CGNavDevAvailableLanguage();
    ~CGNavDevAvailableLanguage();
    void get(char &first, char &second, unsigned short &variant) const __asm__("FUN_08e3c038");
    void get(char &first, char &second, unsigned short &variant, CHBString &name) const __asm__("FUN_08e3c31c");

private:
    int m_0[2];
};

class CGNavDevAvailableLanguages {
public:
    explicit CGNavDevAvailableLanguages(int capacity);
    ~CGNavDevAvailableLanguages();
    int count() const __asm__("FUN_08e3b7b8");
    const CGNavDevAvailableLanguage &at(int index) const __asm__("FUN_08e3b9d0");

private:
    int m_0[12];
};

class CGNavDevAvailableSpeaker {
public:
    const int &id() const { return m_id; }
    const CHBString &name() const { return m_name; }

private:
    int m_0;
    int m_id;
    int m_8[2];
    CHBString m_name;
};

class CGNavDevAvailableSpeakers {
public:
    explicit CGNavDevAvailableSpeakers(int capacity);
    ~CGNavDevAvailableSpeakers();
    int count() const __asm__("FUN_08e325fc");
    const CGNavDevAvailableSpeaker &at(int index) const __asm__("FUN_08e32d80");

private:
    int m_0[16];
};

class CGNavDevSpeechRequests {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void requestSpeakers(unsigned char first, unsigned char second, unsigned short variant);
    virtual void slot6();
    virtual int languages(CGNavDevAvailableLanguages &languages) const;
    virtual int speakers(CGNavDevAvailableLanguage &language, CGNavDevAvailableSpeakers &speakers) const;

private:
    int m_4[139];
};

class CGNavDevDatabaseRequests {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual int languages(CGNavDevAvailableLanguages &languages) const;

private:
    int m_4[138];
};

class CGNavDevRequests {
public:
    void newTrip(const CNavTripDefinition &definition, int options, const CNavTripStart &start) __asm__("FUN_08e2bc38");
    int unblockAll(unsigned short routeHandle) __asm__("FUN_08e2c4c4");
    int blockAhead(unsigned short routeHandle, int length) __asm__("FUN_08e2c588");
    int blockSegments(unsigned short routeHandle, int isBlocked, int flags, const CGSegmentId &from, const CGSegmentId &to) __asm__("FUN_08e2c360");
    int blockSegment(unsigned short routeHandle, int isBlocked, int flags, const CGSegmentId &segmentId) __asm__("FUN_08e2c468");
    int changeTrip(unsigned short routeHandle, unsigned char destination, const CHBString &node, const CGNavDevByteList &criteria, const CNavTripChange &change) __asm__("FUN_08e2c8bc");
    int deleteTours(const CGNavDevIntList &handles) __asm__("FUN_08e2c7d0");
    void setTourVisibility(const CGSegmentId &segmentId, const int &visibility) __asm__("FUN_08e2bd08");

private:
    int m_0[94];
};

class CGNavDevDevice {
public:
    CGNavDevFunctions *functions() const { return m_functions; }
    CGNavDevSpeechRequests &speech() { return m_speech; }
    CGNavDevRequests &requests() { return m_requests; }
    CGNavDevDatabaseRequests &database() { return m_database; }

private:
    CGNavDevFunctions *m_functions;
    CGNavDevSpeechRequests m_speech;
    CGNavDevRequests m_requests;
    CGNavDevDatabaseRequests m_database;
};

#endif
