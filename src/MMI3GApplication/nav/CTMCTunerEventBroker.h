#ifndef CTMCTUNEREVENTBROKER_H
#define CTMCTUNEREVENTBROKER_H

#pragma interface

#include "../most/CHBLogFuncPropArrayOfRecord.h"

class CHBString {
public:
    CHBString(const char *text);
    ~CHBString();
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    char *m_0;
};

class CHBLogger {
public:
    CHBLogger(const CHBString &name, int console);
    ~CHBLogger();
    void error(int level, const char *fmt, ...) __asm__("FUN_08df1c64");
    void warning(int level, const char *fmt, ...) __asm__("FUN_08df1db0");
    void info(int level, const char *fmt, ...) __asm__("FUN_08df1e54");

private:
    int m_0[3];
};

class CTmcParameterRecords {
    int m_0[4];
};

class CTmcFilterData {
    unsigned char m_0[5];
    char m_name[8];
};

int writeFilterData(void *stream, const CTmcFilterData &data) __asm__("FUN_08e4a2e0");

class CTmcSelectionFilter {
public:
    CTmcSelectionFilter();
    virtual ~CTmcSelectionFilter();
    CTmcSelectionFilter &operator=(const CTmcSelectionFilter &other)
    {
        m_mode = other.m_mode;
        m_identification = other.m_identification;
        m_data = other.m_data;
        m_24 = other.m_24;
        return *this;
    }

    unsigned short m_mode;
    unsigned short m_identification;
    CTmcFilterData m_data;
    int m_24;
};

void copyTmcSelectionFilters(CTmcSelectionFilter *destination, const CTmcSelectionFilter *source, int count)
    __asm__("FUN_081b1cc4");

struct CSdarsNotification {
    unsigned m_reason;
    unsigned short m_address;
    unsigned short m_functionId;
    int m_8[2];
    int m_handle;
};

class CSdarsEvent {
public:
    int m_0[5];
    CSdarsNotification m_notification;
};

int readFilterData(const CHBMessageStream &stream, CTmcFilterData &data) __asm__("FUN_08e4a2fc");

class CTmcFilterList {
public:
    CTmcFilterList(int capacity);
    ~CTmcFilterList();
    void append(const CTmcSelectionFilter &filter) __asm__("FUN_081b1f08");

private:
    int m_0[10];
};

class CTmcStation {
public:
    CTmcStation();
    ~CTmcStation();

    int m_0;
    int m_selection;
    unsigned short m_identification;
    CHBString m_name;
    int m_16;
    CHBMessageStream m_data;
    int m_quality;
};

class CTmcStationList {
public:
    CTmcStationList(int capacity);
    ~CTmcStationList();
    void append(const CTmcStation &station) __asm__("FUN_081b2260");

private:
    int m_0[15];
};

class CTmcNumberParameter {
public:
    int value() const __asm__("FUN_0809d03c");
};

class CTmcStreamParameter {
public:
    const CHBMessageStream &value() const __asm__("FUN_0809baa4");
};

class CTmcStatusFunction : public CHBLogFuncProperty {
public:
    CTmcStatusFunction(CHBLogFuncConfig *config);
};

class CTmcSwitchFunction : public CHBLogFuncProperty {
public:
    CTmcSwitchFunction(CHBLogFuncConfig *config);
    int set(int on) __asm__("FUN_081b12b8");
};

class CTmcDataFunction : public CHBLogFuncProperty {
public:
    CTmcDataFunction(CHBLogFuncConfig *config);
    CTmcStreamParameter m_data;
};

class CTmcFilterFunction : public CHBLogFuncPropArrayOfRecord {
public:
    CTmcFilterFunction(CHBLogFuncConfig *config);
    int setMode(int record, int mode) __asm__("FUN_081b1310");
    int setIdentification(int record, int identification) __asm__("FUN_081b1388");
    int setData(int record, const CHBMessageStream &data) __asm__("FUN_081b1404");
    int setQuality(int record, int quality) __asm__("FUN_081b1480");
    int count() const { return m_size; }
    int mode(int record) { return getShort(m_modes, record); }
    int identification(int record) { return getShort(m_identifications, record); }
    const CHBMessageStream &data(int record) { return getStream(m_datas, record); }
    int quality(int record) { return getByte(m_qualities, record); }

private:
    int getShort(const CTmcParameterRecords &records, int record) __asm__("FUN_08c624e0");
    int getByte(const CTmcParameterRecords &records, int record) __asm__("FUN_08c625b0");
    const CHBMessageStream &getStream(const CTmcParameterRecords &records, int record) __asm__("FUN_08c6222c");

    CTmcParameterRecords m_modes;
    CTmcParameterRecords m_identifications;
    CTmcParameterRecords m_datas;
    CTmcParameterRecords m_qualities;
};

class CTmcStationsFunction : public CHBLogFuncPropArrayOfRecord {
public:
    CTmcStationsFunction(CHBLogFuncConfig *config);
    int capacity() const { return m_maxRecords; }
    int count() const { return m_size; }
    int selection(int record) { return getInt(m_selections, record); }
    unsigned short identification(int record) { return getShort(m_identifications, record); }
    const CHBString &name(int record) { return getString(m_names, record); }
    int number(int record) { return getByte(m_numbers, record); }
    const CHBMessageStream &data(int record) { return getStream(m_datas, record); }
    int quality(int record) { return getByte(m_qualities, record); }

private:
    int getInt(const CTmcParameterRecords &records, int record) __asm__("FUN_08c626d8");
    int getShort(const CTmcParameterRecords &records, int record) __asm__("FUN_08c624e0");
    int getByte(const CTmcParameterRecords &records, int record) __asm__("FUN_08c625b0");
    const CHBString &getString(const CTmcParameterRecords &records, int record) __asm__("FUN_08c62308");
    const CHBMessageStream &getStream(const CTmcParameterRecords &records, int record) __asm__("FUN_08c6222c");

    CTmcParameterRecords m_selections;
    CTmcParameterRecords m_identifications;
    CTmcParameterRecords m_names;
    CTmcParameterRecords m_numbers;
    CTmcParameterRecords m_datas;
    CTmcParameterRecords m_qualities;
};

class CTMCTunerFblock : public CHBLogDevBase {
public:
    CTMCTunerFblock(unsigned char instanceId, CHBEventHandler *handler);
    CTmcSwitchFunction *switchFunction() __asm__("FUN_081b8f80");
    CTmcFilterFunction *filterFunction() __asm__("FUN_081b8f94");
    CTmcStationsFunction *stationsFunction() __asm__("FUN_081b8fa8");
    CTmcDataFunction *dataFunction() __asm__("FUN_081b8fbc");
    CTmcStatusFunction *statusFunction() __asm__("FUN_081b8fd0");
};

class CSNCTMCTunerStub {
public:
    CSNCTMCTunerStub();
    virtual ~CSNCTMCTunerStub();
    virtual void v2();
    virtual void v3();
    virtual void updateSwitch(int on);
    virtual void updateFilters(const CTmcFilterList &filters);
    virtual void updateStations(const CTmcStationList &stations);
    virtual void updateData(const CHBMessageStream &data);
    virtual void updateStatus(const int &status);
    virtual void updateSettings(unsigned short settings);
    virtual void requestSwitch(const int &on);
    virtual void requestSwitchStatus();
    virtual void requestSelectionFilter(const unsigned char &index, const CTmcSelectionFilter &filter);
    virtual void requestSettingsSet(const unsigned short &settings);
    virtual void requestStatus();
    virtual void v15();
    virtual void v16();

private:
    int m_4[66];
};

class CTMCTunerEventBroker : public CSNCTMCTunerStub {
public:
    CTMCTunerEventBroker(CTMCTunerFblock *tuner);
    virtual ~CTMCTunerEventBroker();
    virtual void requestSwitch(const int &on) __asm__("FUN_081b1ab8");
    virtual void requestSelectionFilter(const unsigned char &index, const CTmcSelectionFilter &filter)
        __asm__("FUN_081b1980");
    void setNotifications(CTMCTunerFblock *tuner) __asm__("FUN_081b1604");
    void deleteNotifications(CTMCTunerFblock *tuner) __asm__("FUN_081b16cc");
    void activate(CTMCTunerFblock *tuner) __asm__("FUN_081b17ac");
    void onData() __asm__("FUN_081b1834");
    void setNotifications() __asm__("FUN_081b169c");
    void processEvent(const CSdarsEvent &event) __asm__("FUN_081b2578");

private:
    friend class CTMCTunerDevLogDevCtrl;

    void processSwitch() __asm__("FUN_081b17f0");
    void processSelectionFilter() __asm__("FUN_081b1f24");
    void processStations() __asm__("FUN_081b227c");
    void processStatus() __asm__("FUN_081b1764");
    void processStatusEvent(unsigned short functionId) __asm__("FUN_081b2434");
    void activateRequests() __asm__("FUN_081b1878");

    CHBLogger m_logger;
    CTMCTunerFblock *m_tuner;
    int m_active;
};

#endif
