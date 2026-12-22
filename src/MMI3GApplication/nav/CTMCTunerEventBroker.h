#ifndef CTMCTUNEREVENTBROKER_H
#define CTMCTUNEREVENTBROKER_H

#pragma interface

#include "../most/CHBLogFuncPropArrayOfRecord.h"

class CHBString {
public:
    CHBString(const char *text);
    ~CHBString();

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

private:
    CTmcParameterRecords m_modes;
    CTmcParameterRecords m_identifications;
    CTmcParameterRecords m_datas;
    CTmcParameterRecords m_qualities;
};

class CTMCTunerFblock : public CHBLogDevBase {
public:
    CTMCTunerFblock(unsigned char instanceId, CHBEventHandler *handler);
    CTmcSwitchFunction *switchFunction() __asm__("FUN_081b8f80");
    CTmcFilterFunction *filterFunction() __asm__("FUN_081b8f94");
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
    virtual void updateFilters(const void *filters);
    virtual void updateStations(const void *stations);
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

private:
    void activateRequests() __asm__("FUN_081b1878");

    CHBLogger m_logger;
    CTMCTunerFblock *m_tuner;
    int m_active;
};

#endif
