#ifndef CTMCSIRIUSDRIVER_H
#define CTMCSIRIUSDRIVER_H

#pragma interface

#include "tmcDriver.h"

class CTmcAmericanTables;

struct STmcSdtpMessage {
    int m_0;
    int m_id;
    union {
        struct {
            unsigned short m_fid;
            unsigned short m_count;
            unsigned short m_time;
        } m_rate;
        struct {
            unsigned short m_fid;
            unsigned char m_psi;
            unsigned m_size;
            char m_bytes[128];
        } m_data;
        struct {
            int m_channelConfig;
            int m_configurationId;
        } m_config;
        struct {
            unsigned short m_fid;
            int m_bits;
            unsigned char m_mask[32];
        } m_filter;
        char m_isRequested;
        int m_raw[34];
    };
};

struct CTmcSdtpQueue {
    int isReady() __asm__("FUN_081fb76e");
    int store(const STmcSdtpMessage *message, unsigned size) __asm__("FUN_081fc020");

    int m_0[2];
    void (*m_callback)();
};

struct STmcSiriusTable {
    int m_time;
    unsigned char m_country;
    unsigned char m_table;
};

struct STmcSiriusSelection {
    int m_count;
    unsigned char m_filter[32];
};

class CTmcSiriusDriver : public CTmcDriver {
public:
    enum {
        Start,
        Idle,
        WaitForNotification,
        WaitForMapping,
        WaitForSelection,
        WaitForRate,
        Reset,
        ResetNotified
    };
    enum {
        EventInit,
        EventNotified,
        EventNeedsMapping,
        EventMapping,
        EventSelected,
        EventNeedsRate,
        EventRate,
        EventNeedsSelection,
        EventIdle,
        EventReset
    };

    CTmcSiriusDriver(CTmcAmericanTables *tables, int isSpeedFlow);

    virtual const char *name();
    virtual int capabilities();
    virtual int init(int restarted) __asm__("FUN_0826a898");
    virtual int work(int events) __asm__("FUN_0826a9c8");
    virtual int select(int command, void *parameter) __asm__("FUN_0826a5e8");
    virtual int control(int command, void *parameter) __asm__("FUN_0826a570");
    virtual int powerDown(int wait) __asm__("FUN_08269fbc");

    void receptionState(const STmcSdtpMessage *message) __asm__("FUN_082692ec");
    void configState(const STmcSdtpMessage *message) __asm__("FUN_08269310");
    void serviceMapping(const STmcSdtpMessage *message) __asm__("FUN_0826a7d0");
    void maskResult(const STmcSdtpMessage *message) __asm__("FUN_0826a780");
    void rateResult(const STmcSdtpMessage *message) __asm__("FUN_0826a730");
    void dataChannel(const STmcSdtpMessage *message) __asm__("FUN_0826a694");
    void data(const STmcSdtpMessage *message) __asm__("FUN_08269954");
    int decode(unsigned psi, const char *stream, unsigned size) __asm__("FUN_08269450");
    int selectStream(unsigned stream) __asm__("FUN_0826969c");
    int selectTable(int country, int table, int time) __asm__("FUN_082696e0");
    int selectTable(const STmcSiriusTable *table) __asm__("FUN_0826981c");
    int hasMask() __asm__("FUN_0826988c");
    void traceMask(const void *mask, int bits, unsigned fid, const char *name) __asm__("FUN_082698c8");
    void checkMapping() __asm__("FUN_08269a88");
    void dump(int time) __asm__("FUN_08269bd0");
    int send(const STmcSdtpMessage *message, int isTraced) __asm__("FUN_08269cf4");
    int sendNotification() __asm__("FUN_08269d68");
    int open() __asm__("FUN_08269db8");
    int sendRate() __asm__("FUN_08269e64");
    int sendMask() __asm__("FUN_08269f00");
    void sendServiceMapping() __asm__("FUN_08269ff8");
    int handle(int event, const void *parameter) __asm__("FUN_0826a05c");
    void poll() __asm__("FUN_0826a4f4");
    int pending() __asm__("FUN_0826a934");
    STmcSdtpMessage *next() __asm__("FUN_0826a94c");
    int release() __asm__("FUN_0826a98c");

    CTmcSdtpQueue *m_out;
    CTmcSdtpQueue *m_in;
    int m_isSpeedFlow;
    int m_receptionState;
    int m_channelConfig;
    int m_configurationId;
    int m_isMaskAvailable;
    int m_bits;
    unsigned char m_mask[32];
    STmcSiriusSelection m_selection;
    CTmcAmericanTables *m_tables;
    int m_selectTime;
    int m_112;
    int m_state;
    int m_needsSelection;
    int m_needsRate;
    int m_mappingTime;
    unsigned short m_fid;
    unsigned short m_notifications;
    int m_stateCalls;
    int m_dumpTime;
    int m_calls;
    int m_resetTime;
    int m_isReceiving;
};

#endif
