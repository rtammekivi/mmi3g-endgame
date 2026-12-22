#ifndef CTMCRDSDRIVER_H
#define CTMCRDSDRIVER_H

#pragma interface

#include "CTmcCarResolver.h"
#include "tmcDriver.h"

struct STmcRdsRequest {
    int m_0;
    int m_id;
    unsigned char m_x;
    unsigned char m_y;
    unsigned short m_mask;
    unsigned short m_code;
    unsigned char m_service;
    unsigned char m_15;
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_variant;
};

struct STmcRdsReport {
    int m_0;
    int m_id;
    char m_tuner;
    char m_hasField;
    int m_12[2];
};

class CTmcRdsQueue {
public:
    CTmcRdsQueue();

    int open(void *channel, const char *name, int count) __asm__("FUN_0826ee54");
    int send(const void *message, int size, int retries) __asm__("FUN_0826ed20");
    int errors() __asm__("FUN_0826ee20");

    void *m_channel;
    const char *m_name;
    int m_8;
    int m_count;
    int m_free;
};

struct STmcRdsInput {
    int m_0[2];
    void (*m_callback)();
};

struct STmcRdsStation {
    unsigned short m_code;
    char m_table;
    char m_service;
    char m_variant;
    char m_isEncrypted;
    char m_flags;
    char m_mask;
    char m_quality;
    char m_9;
    STmcServiceKey m_key;
    unsigned short m_frequency;
};

struct STmcRdsListMark {
    int isFirst() const { return m_flags & 1; }
    int isLast() const { return (m_flags >> 1) & 1; }
    int isEmpty() const { return (m_flags >> 2) & 1; }

    unsigned char m_flags;
};

struct STmcRdsStationMessage {
    STmcRdsListMark m_mark;
    unsigned short m_code;
    char m_service;
    char m_flags;
    char m_mask;
    char m_table;
    unsigned char m_variant;
    char m_quality;
};

struct STmcRdsGroup {
    unsigned short m_code;
    unsigned char m_table;
    unsigned char m_service;
    unsigned char m_kind;
    char m_data[5];
};

struct STmcRdsSelection {
    unsigned char m_x;
    unsigned char m_y;
    unsigned short m_mask;
    unsigned short m_code;
    unsigned char m_service;
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_variant;
    unsigned char m_10;
};

struct STmcRdsSelections {
    int m_count;
    STmcRdsSelection m_selections[4];
};

struct STmcRdsTime {
    unsigned char m_data[8];
};

struct STmcServiceFilter {
    int isFor(const STmcRdsStation *station) const __asm__("FUN_0826c288");
    int match(STmcServiceKey *service, STmcServiceKey *key, const STmcRdsStation *station) const __asm__("FUN_0826c2e4");
    int isPreferred(const STmcServiceKey *key) const __asm__("FUN_0826c3d0");

    int m_time;
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_service;
    unsigned char m_keyCountry;
    unsigned char m_keyTable;
    unsigned char m_keyService;
    short m_10;
    int m_kind;
};

struct STmcRdsEntry {
    int m_mode;
    unsigned short m_code;
    char m_variant;
    char m_table;
    char m_service;
    char m_isChanged;
};

struct STmcRdsStore {
    int m_head;
    char m_level;
    STmcServiceStore m_services;
    int m_tail;
};

struct STmcTableInfo;

class CTmcRdsDriver : public CTmcDriver {
public:
    CTmcRdsDriver();

    virtual const char *name();
    virtual int capabilities();
    virtual int init(int restarted) __asm__("FUN_0826b8f0");
    virtual int work(int events) __asm__("FUN_0826bf4c");
    virtual int select(int command, void *parameter) __asm__("FUN_0826cc80");
    virtual int control(int command, void *parameter) __asm__("FUN_0826c228");
    virtual int powerDown(int wait) __asm__("FUN_0826b1e8");

    void report() __asm__("FUN_0826ad60");
    void note(int event) __asm__("FUN_0826ae4c");
    void clearReport() __asm__("FUN_0826aee4");
    void openResolver(int isNew) __asm__("FUN_0826af14");
    void setData(const STmcDriverData *data) __asm__("FUN_0826af80");
    CTmcRdsQueue *output() __asm__("FUN_0826b02c");
    STmcRdsInput *input() __asm__("FUN_0826b084");
    int requestSwitch(int isOn) __asm__("FUN_0826b148");
    int requestStatus() __asm__("FUN_0826b228");
    int request(unsigned index, const STmcRdsStation *station, int mode, unsigned char variant, const char *name) __asm__("FUN_0826b28c");
    void clearRequests() __asm__("FUN_0826b3a8");
    int requestList(int isRetried) __asm__("FUN_0826b560");
    void completeStation(STmcRdsStation *station) __asm__("FUN_0826b604");
    int sendRequest(unsigned index) __asm__("FUN_0826b684");
    int sendRequests(int isAll) __asm__("FUN_0826b894");
    void group(const STmcRdsGroup *group, int time) __asm__("FUN_0826badc");
    void station(const STmcRdsStationMessage *message) __asm__("FUN_0826bc5c");
    void selections(const STmcRdsSelections *selections) __asm__("FUN_0826be9c");
    void selection(int x) __asm__("FUN_0826be78");
    void forgetRecent(unsigned index) __asm__("FUN_0826c4a4");
    int isUsable(const STmcRdsStation *station, const STmcTableInfo *info, const STmcServiceFilter *filter, STmcServiceKey *keys,
                 short *number) __asm__("FUN_0826c4fc");
    void peek(const STmcServiceFilter *filter) __asm__("FUN_0826c5dc");
    int choose(const STmcServiceFilter *filter) __asm__("FUN_0826caac");
    void setSwitch(int isOn) __asm__("FUN_0826ba20");
    void setTuner(int isOn) __asm__("FUN_0826ba78");

    int m_hasTime;
    CTmcCarResolver *m_resolver;
    CTmcCarResolver m_resolverData;
    STmcRdsStore *m_store;
    STmcRdsInput *m_input;
    CTmcRdsQueue m_output;
    int m_maximum;
    int m_fieldTime;
    int m_tunerTime;
    char m_isTunerOn;
    char m_hasField;
    char m_mode;
    int m_reportTime;
    STmcRdsReport m_report;
    unsigned m_stationCount;
    char m_listState;
    char m_isSwitchOn;
    unsigned char m_tunerState;
    int m_statusTime;
    int m_level;
    int m_used;
    int m_listTime;
    char m_selection;
    unsigned char m_service;
    unsigned short m_code;
    int m_isStarting;
    int m_startTime;
    STmcRdsStation m_stations[30];
    unsigned short m_recent[8];
    STmcRdsEntry m_entries[4];
};

static inline int tmcCodeCountry(unsigned short code)
{
    return (code >> 12) & 15;
}

void tmcTraceStations(const STmcRdsStation *stations, unsigned count) __asm__("FUN_0826b3e4");
int tmcServiceKey(unsigned short code, int service) __asm__("FUN_0826d368");

#endif
