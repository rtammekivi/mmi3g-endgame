#ifndef CDABTUNERPRESCTRL_H
#define CDABTUNERPRESCTRL_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

class CInterfaceVersion {
public:
    CInterfaceVersion(short major, short minor);
    ~CInterfaceVersion();
    bool operator==(const CInterfaceVersion &other) const __asm__("FUN_0836a704");

    short m_major;
    short m_minor;
    short m_patch;
};

struct CHBEventHeader {
    int m_0[5];
};

struct CHBNotificationData {
    unsigned short getInstance() const { return m_instance; }

    int m_reason;
    unsigned short m_instance;
    unsigned short m_functionId;
    unsigned m_id;
    int m_field;
};

struct CHBNotificationEvent : public CHBEventHeader, public CHBNotificationData {};

class CHBTimerListener;

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_id != 0; }

private:
    int m_0[3];
    int m_id;
};

int operator==(int id, const CHBTimer &timer) __asm__("FUN_080949b0");

class CHBInputStream {
public:
    CHBInputStream();
    virtual ~CHBInputStream();
};

class CHBOutputStream {
public:
    CHBOutputStream();
    virtual ~CHBOutputStream();
    virtual void v8();
    virtual void v12();
    virtual void v16();
    virtual int write(const void *data, unsigned size);
    void writeData(const void *data, unsigned size) { write(data, size); }
};

class CHBByteStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBByteStream(int capacity);
    ~CHBByteStream();
    const char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_size; }
    unsigned remaining() const { return m_size > m_position ? m_size - m_position : 0; }
    void rewind() { m_position = 0; }

private:
    char *m_data;
    unsigned m_capacity;
    unsigned m_size;
    unsigned m_position;
};

CHBInputStream &operator>>(CHBInputStream &stream, unsigned char &value) __asm__("FUN_0805e960");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned short &value) __asm__("FUN_0805e99c");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned &value) __asm__("FUN_0805e9d8");
CHBInputStream &operator>>(CHBInputStream &stream, int &value) __asm__("FUN_088acfd4");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &value) __asm__("FUN_0807809c");

CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned short &value) __asm__("FUN_0805e9ba");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned &value) __asm__("FUN_0805e9f6");
CHBOutputStream &operator<<(CHBOutputStream &stream, const int &value) __asm__("FUN_088acff2");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBString &value) __asm__("FUN_08077954");

class CDABFlagArray {
public:
    CDABFlagArray(unsigned count) __asm__("FUN_088bbb5c");
    ~CDABFlagArray();
    void set(unsigned index) __asm__("FUN_088adb40");
    void clear(unsigned index) __asm__("FUN_088adb6e");
    void clearAll() __asm__("FUN_088adb9e");
    int test(unsigned index) const __asm__("FUN_088adbca");

private:
    unsigned *m_data;
    unsigned m_count;
};

template <class T> class CDABList {
public:
    CDABList();
    CDABList(int capacity);
    ~CDABList();
    int count() const { return m_count; }
    T &operator[](int i);
    const T &operator[](int i) const;
    void append(const T &value);
    void resize(int count, const T &fill);
    void clear();

private:
    int m_count;
    int m_capacity;
    T *m_data;
    T m_default;
};

enum DABDeviceType {
    DAB_DEVICE_NONE = 1,
    DAB_DEVICE_RADIO_UNIT = 3
};

enum DABMethodState {
    METHOD_IDLE = 0,
    METHOD_ABORTING = 1,
    METHOD_RUNNING = 2
};

enum DABLinkingMode {
    LINKINGMODE_UNDEFINED = 0,
    LINKINGMODE_OFF = 1,
    LINKINGMODE_DAB_ONLY = 2,
    LINKINGMODE_ON = 3
};

enum DABSeekServiceMode {
    SEEKSERVICEMODE_UNDEFINED = 0,
    SEEKSERVICEMODE_AUTO_UP = 1,
    SEEKSERVICEMODE_AUTO_DOWN = 2,
    SEEKSERVICEMODE_SCAN_UP = 3
};

enum DABAnnouncementStatus {
    ANNOUNCEMENT_UNDEFINED = 0,
    ANNOUNCEMENT_NONE = 1
};

enum DABTestMode {
    TESTMODE_UNDEFINED = 0,
    TESTMODE_OFF = 1,
    TESTMODE_ON = 2
};

struct CDABEnsemble {
    int isValid() const { return m_id != 0; }
    CDABEnsemble();
    ~CDABEnsemble();
    CDABEnsemble &operator=(const CDABEnsemble &other) __asm__("FUN_09076084");
    void set(unsigned short id, unsigned char ecc, unsigned short labelMask, const CHBString &label) __asm__("FUN_090760a8");
    void clear() __asm__("FUN_090760bc");
    const unsigned short &getId() const { return m_id; }
    const unsigned char &getEcc() const { return m_ecc; }
    const unsigned short &getLabelMask() const { return m_labelMask; }
    const CHBString &getShortLabel() const { return m_shortLabel; }
    const CHBString &getLabel() const { return m_label; }
    void setLabel(const CHBString &label, unsigned short mask) __asm__("FUN_09075ffc");

    unsigned short m_id;
    unsigned char m_ecc;
    unsigned short m_labelMask;
    CHBString m_shortLabel;
    CHBString m_label;
};

struct CDABService : public CDABEnsemble {
    CDABService();
    ~CDABService();
    CDABService &operator=(const CDABService &other) __asm__("FUN_09076ca8");
    unsigned getSid() const { return m_sid; }
    void set(unsigned short ensembleId, unsigned char ecc, unsigned sid, unsigned short labelMask, const CHBString &label,
             const CDABList<char> &programTypes) __asm__("FUN_09076c64");

    unsigned m_sid;
    CDABList<char> m_programTypes;
};

struct CDABComponent : public CDABEnsemble {
    CDABComponent();
    ~CDABComponent();
    CDABComponent &operator=(const CDABComponent &other) __asm__("FUN_09076178");
    unsigned getSid() const { return m_sid; }
    const unsigned short &getScidi() const { return m_scidi; }
    void set(unsigned short ensembleId, unsigned char ecc, unsigned sid, unsigned short scidi, unsigned short labelMask,
             const CHBString &label, int secondary) __asm__("FUN_090761b8");
    void clear() __asm__("FUN_09076200");

    unsigned m_sid;
    unsigned short m_scidi;
    int m_secondary;
};

struct CDABFrequency {
    CDABFrequency(int frequency, const CHBString &label);
    ~CDABFrequency() {}

    int m_frequency;
    CHBString m_label;
};

struct CDABFrequencyLabel {
    CDABFrequencyLabel();
    ~CDABFrequencyLabel() {}

    int m_frequency;
    CHBString m_label;
};

struct CDABDataService : public CDABEnsemble {
    CDABDataService();
    ~CDABDataService();
    void set(unsigned short ensembleId, unsigned char ecc, unsigned sid, unsigned short scidi, int type, unsigned short labelMask,
             unsigned short componentLabelMask, const CHBString &label, const CHBString &componentLabel, const CHBString &url,
             int state) __asm__("FUN_0907643c");
    CDABDataService &operator=(const CDABDataService &other) __asm__("FUN_09076380");
    unsigned getSid() const { return m_sid; }
    const unsigned short &getScidi() const { return m_scidi; }
    int getType() const { return m_type; }
    const CHBString &getShortComponentLabel() const { return m_shortComponentLabel; }
    const CHBString &getComponentLabel() const { return m_componentLabel; }
    const CHBString &getUrl() const { return m_url; }
    const unsigned char &getState() const { return m_state; }
    void setState(unsigned char state) { m_state = state; }
    void setComponentLabel(const CHBString &label, unsigned short mask) __asm__("FUN_090763fc");

    unsigned m_sid;
    unsigned short m_scidi;
    int m_type;
    unsigned short m_componentLabelMask;
    CHBString m_shortComponentLabel;
    CHBString m_componentLabel;
    CHBString m_url;
    unsigned char m_state;
};

struct CDABEngineeringFrequency {
    CDABEngineeringFrequency();
    ~CDABEngineeringFrequency() {}

    int m_frequency;
    CHBString m_label;
    unsigned short m_ensembleId;
    unsigned char m_ecc;
};

struct CDABMOTInfo {
    CDABMOTInfo();
    void print() const __asm__("FUN_09077168");

    int m_values[12];
};

struct CDABQualityInfo {
    void clear() __asm__("FUN_09076d2c");
    void print() const __asm__("FUN_09076d6c");
    void setFrequency(int frequency) { m_frequency = frequency; }
    void set4(unsigned char value) { m_4 = value; }
    void set5(unsigned char value) { m_5 = value; }
    void set6(unsigned char value) { m_6 = value; }
    void setQuality(unsigned char quality) { m_quality = quality; }
    void set8(unsigned char value) { m_8 = value; }
    void set9(unsigned char value) { m_9 = value; }
    const unsigned char &getQuality() const { return m_quality; }

    int m_frequency;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_quality;
    unsigned char m_8;
    unsigned char m_9;
};

struct CDABRadioText {
    void setEnsembleId(unsigned short ensembleId) { m_ensembleId = ensembleId; }
    void setEcc(unsigned char ecc) { m_ecc = ecc; }
    void setSid(unsigned sid) { m_sid = sid; }
    void setScidi(unsigned short scidi) { m_scidi = scidi; }
    void setText(const CHBString &text) { m_text = text; }

    unsigned short m_ensembleId;
    unsigned char m_ecc;
    unsigned m_sid;
    unsigned short m_scidi;
    CHBString m_text;
};

struct CDABLinkingDelayInfo {
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned short m_6;
    unsigned short m_8;
    unsigned short m_10;
};

struct CDABLinkingTunerInfo {
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
};

struct CDABFollowingMasterSettings {
    void setEnforcedSource(int source) { m_enforcedSource = source; }
    void setQualityLinkingThreshold(unsigned char threshold) { m_qualityLinkingThreshold = threshold; }
    void setLinkBackDelay(unsigned char delay) { m_linkBackDelay = delay; }
    void setFMMinQualityThreshold(unsigned char threshold) { m_fmMinQualityThreshold = threshold; }
    void set7(unsigned char value) { m_7 = value; }
    void print() const __asm__("FUN_0907721c");

    int m_enforcedSource;
    unsigned char m_qualityLinkingThreshold;
    unsigned char m_linkBackDelay;
    unsigned char m_fmMinQualityThreshold;
    unsigned char m_7;
};

struct CDABFMQuality {
    CDABFMQuality();
    void print() const __asm__("FUN_090770a8");

    int m_frequency;
    unsigned short m_quality;
};

struct CDABDABQuality {
    CDABDABQuality();

    unsigned short m_ensembleId;
    unsigned char m_ecc;
    unsigned char m_quality;
    int m_sid;
    int m_frequency;
};

struct CDABServiceRequest {
    CDABServiceRequest();
    CDABServiceRequest(int pending, int mode, unsigned sid, unsigned short scidi, unsigned short ensembleId, unsigned char ecc);
    void set(int pending, int mode, unsigned sid, unsigned short scidi, unsigned short ensembleId, unsigned char ecc)
        __asm__("FUN_088add98");
    void clear() __asm__("FUN_088addcc");

    int m_pending;
    int m_mode;
    unsigned m_sid;
    unsigned short m_scidi;
    unsigned short m_ensembleId;
    unsigned char m_ecc;
};

struct CDABTuneRequest {
    CDABTuneRequest();
    void clear() __asm__("FUN_088adf02");
    void set(int mode, unsigned short ensembleId, unsigned char ecc, int frequency) __asm__("FUN_088adee4");

    int m_mode;
    unsigned short m_ensembleId;
    unsigned char m_ecc;
    int m_frequency;
};

class CDABByteValue {
public:
    unsigned char get() const __asm__("FUN_0809d03c");

private:
    char m_0[24];
};

class CDABIntByteValue {
public:
    int get() const __asm__("FUN_0809d03c");

private:
    char m_0[24];
};

class CDABShortValue {
public:
    int get() const __asm__("FUN_0809d2a8");

private:
    char m_0[24];
};

class CDABBoolValue {
public:
    int get() const __asm__("FUN_0809e6ec");

private:
    char m_0[20];
};

class CDABDeviceListener;

class CDABAttribute {
public:
    unsigned short getFunctionId() const __asm__("FUN_08186e88");
    virtual ~CDABAttribute();
    virtual void v8();
    virtual void reset();
    virtual void v16();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v32();
    virtual void v36();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v52();
    virtual void v56();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v72();
    virtual void v76();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v92();
    virtual void v96();
    virtual void v100();
    virtual unsigned getCount();
    void addListener(CDABDeviceListener *listener) __asm__("FUN_08c6dc20");
    void removeListener(CDABDeviceListener *listener) __asm__("FUN_08c6e32c");
    int enableNotification() __asm__("FUN_08c5d65c");
    int disableNotification() __asm__("FUN_08c5d4d0");
    int sendAll(int opType) __asm__("FUN_08c5b6ac");
    int start(int opType) __asm__("FUN_08c5ae20");
    int send(int opType, int field) __asm__("FUN_08c5c738");

private:
    char m_4[424 - 4];
};

class CDABMethod : public CDABAttribute {
public:
    int allocateHandle() __asm__("FUN_08c68b04");
    void releaseHandle(unsigned short handle) __asm__("FUN_08c68c40");
    int getError(unsigned short handle) __asm__("FUN_091fc8ac");
    int start(unsigned short handle, int opType) __asm__("FUN_08c65c28");
};

class CDABSeekService : public CDABMethod {
public:
    int setSender(unsigned short handle, int sender) __asm__("FUN_091f85d8");
    int setMode(unsigned short handle, int mode) __asm__("FUN_091f8650");
    int setType(unsigned short handle, int type) __asm__("FUN_091f86c8");
    int setTimeout(unsigned short handle, int timeout) __asm__("FUN_091f8740");
};

class CDABTuneEnsemble : public CDABMethod {
public:
    int setSender(unsigned short handle, int sender) __asm__("FUN_091f8cd0");
    int setMode(unsigned short handle, int mode) __asm__("FUN_091f8d48");
    int setFrequency(unsigned short handle, int frequency) __asm__("FUN_091f8dc0");
    int setEnsembleId(unsigned short handle, int ensembleId) __asm__("FUN_091f8e38");
    int setEcc(unsigned short handle, int ecc) __asm__("FUN_091f8eb0");
};

class CDABSelectAudioService : public CDABMethod {
public:
    int getError(unsigned short handle) __asm__("FUN_091f975c");
    int setSender(unsigned short handle, int sender) __asm__("FUN_091f948c");
    int setMode(unsigned short handle, int mode) __asm__("FUN_091f9504");
    int setEnsembleId(unsigned short handle, int ensembleId) __asm__("FUN_091f957c");
    int setEcc(unsigned short handle, int ecc) __asm__("FUN_091f95f4");
    int setSid(unsigned short handle, unsigned sid) __asm__("FUN_091f966c");
    int setScidi(unsigned short handle, int scidi) __asm__("FUN_091f96e4");
};

class CDABSelectUserApp : public CDABMethod {
public:
    int setSender(unsigned short handle, int sender) __asm__("FUN_091fc654");
    int setEnsembleId(unsigned short handle, int ensembleId) __asm__("FUN_091fc6cc");
    int setEcc(unsigned short handle, int ecc) __asm__("FUN_091fc744");
    int setSid(unsigned short handle, unsigned sid) __asm__("FUN_091fc7bc");
    int setScidi(unsigned short handle, int scidi) __asm__("FUN_091fc834");
};

class CDABCurrentEnsemble : public CDABAttribute {
public:
    int isValidTag(int tag) __asm__("FUN_08c5dd90");
    unsigned short getId(int i) __asm__("FUN_091f98b4");
    unsigned char getEcc(int i) __asm__("FUN_091f98e8");
    int hasLabel(int i) __asm__("FUN_091f991c");
    unsigned short getLabelMask(int i) __asm__("FUN_091f9950");
    const CHBString &getLabel(int i) __asm__("FUN_091fdc20");
};

class CDABCurrentAudioService : public CDABAttribute {
public:
    int isValidTag(int tag) __asm__("FUN_08c5dd90");
    unsigned short getEnsembleId(int i) __asm__("FUN_091f9a94");
    unsigned char getEcc(int i) __asm__("FUN_091f9ac8");
    unsigned getSid(int i) __asm__("FUN_091f9afc");
    int hasLabel(int i) __asm__("FUN_091f9b30");
    unsigned short getLabelMask(int i) __asm__("FUN_091f9b64");
    const CHBByteStream &getProgramTypes(int i) __asm__("FUN_091f9b98");
    const CHBString &getLabel(int i) __asm__("FUN_091fdbb8");
};

class CDABEnsembleTable : public CDABAttribute {
public:
    int isValidTag(int tag) __asm__("FUN_08c5dd90");
    unsigned short getId(int i) __asm__("FUN_091fac48");
    unsigned char getEcc(int i) __asm__("FUN_091fac7c");
    int hasLabel(int i) __asm__("FUN_091facb0");
    unsigned short getLabelMask(int i) __asm__("FUN_091face4");
    const CHBString &getLabel(int i) __asm__("FUN_091fd9bc");
};

class CDABAudioComponentTable : public CDABAttribute {
public:
    int isValidTag(int tag) __asm__("FUN_08c5dd90");
    unsigned short getEnsembleId(int i) __asm__("FUN_091fb0a8");
    unsigned char getEcc(int i) __asm__("FUN_091fb0dc");
    unsigned getSid(int i) __asm__("FUN_091fb110");
    unsigned short getScidi(int i) __asm__("FUN_091fb144");
    int hasLabel(int i) __asm__("FUN_091fb178");
    unsigned short getLabelMask(int i) __asm__("FUN_091fb1ac");
    int isPrimary(int i) __asm__("FUN_091fb1e0");
    const CHBString &getLabel(int i) __asm__("FUN_091fd8ec");
};

class CDABFrequencyListTable : public CDABAttribute {
public:
    int getTag(int i) __asm__("FUN_08c5dd90");
    int getFrequency(int i) __asm__("FUN_091fba24");
    unsigned short getEnsembleId(int i) __asm__("FUN_091fba58");
    unsigned char getEcc(int i) __asm__("FUN_091fba8c");
    const CHBString &getLabel(int i) __asm__("FUN_091fd884");
};

class CDABAudioServiceList : public CDABAttribute {
public:
    int isValidTag(int tag) __asm__("FUN_08c5dd90");
    int hasLabel(int i) __asm__("FUN_091faec4");
    unsigned short getLabelMask(int i) __asm__("FUN_091faef8");
    const CHBByteStream &getProgramTypes(int i) __asm__("FUN_091faf60");
    const CHBString &getLabel(int i) __asm__("FUN_091fd954");
    unsigned short getEnsembleId(int i) __asm__("FUN_091fae28");
    unsigned char getEcc(int i) __asm__("FUN_091fae5c");
    unsigned getSid(int i) __asm__("FUN_091fae90");
    unsigned short getAnnouncements(int i) __asm__("FUN_091faf2c");
};

class CDABUserAppTable : public CDABAttribute {
public:
    int isValidTag(int tag) __asm__("FUN_08c5dd90");
    unsigned short getEnsembleId(int i) __asm__("FUN_091fbf3c");
    unsigned char getEcc(int i) __asm__("FUN_091fbf70");
    unsigned getSid(int i) __asm__("FUN_091fbfa4");
    unsigned short getScidi(int i) __asm__("FUN_091fbfd8");
    int getType(int i) __asm__("FUN_091fc00c");
    int hasLabel(int i) __asm__("FUN_091fc040");
    int hasComponentLabel(int i) __asm__("FUN_091fc074");
    unsigned short getLabelMask(int i) __asm__("FUN_091fc0a8");
    unsigned short getComponentLabelMask(int i) __asm__("FUN_091fc0dc");
    int getState(int i) __asm__("FUN_091fc110");
    int getDataMode(int i) __asm__("FUN_091fd6f0");
    const CHBString &getUrl(int i) __asm__("FUN_091fd74c");
    const CHBString &getComponentLabel(int i) __asm__("FUN_091fd7b4");
    const CHBString &getLabel(int i) __asm__("FUN_091fd81c");
};

class CDABColumn {
private:
    char m_0[16];
};

class CDABTable : public CDABAttribute {
protected:
    int getInt(const CDABColumn &column, int i) __asm__("FUN_08c6248c");
    unsigned short getShort(const CDABColumn &column, int i) __asm__("FUN_08c624e0");
    unsigned char getByte(const CDABColumn &column, int i) __asm__("FUN_08c625b0");
    int getBool(const CDABColumn &column, int i) __asm__("FUN_08c623bc");

    char m_424[10];
    unsigned char m_count;
    char m_435[5];
};

class CDABQualityInfoTable : public CDABTable {
public:
    int getFrequency(int i) { return getInt(m_frequency, i); }
    unsigned char get4(int i) { return getByte(m_4, i); }
    unsigned char get5(int i) { return getByte(m_5, i); }
    unsigned char get6(int i) { return getByte(m_6, i); }
    unsigned char getQuality(int i) { return getByte(m_quality, i); }
    unsigned char get8(int i) { return getByte(m_8, i); }
    int get9(int i) { return getBool(m_9, i); }

private:
    CDABColumn m_frequency;
    CDABColumn m_4;
    CDABColumn m_5;
    CDABColumn m_6;
    CDABColumn m_quality;
    CDABColumn m_8;
    CDABColumn m_9;
};

class CDABMOTTable : public CDABTable {
public:
    int count() const { return m_count; }
    int get0(int i) { return getInt(m_0, i); }
    int get1(int i) { return getInt(m_1, i); }
    int get2(int i) { return getInt(m_2, i); }
    int get3(int i) { return getInt(m_3, i); }
    int get4(int i) { return getInt(m_4, i); }
    int get5(int i) { return getInt(m_5, i); }
    int get6(int i) { return getInt(m_6, i); }
    int get7(int i) { return getInt(m_7, i); }
    int get8(int i) { return getInt(m_8, i); }
    int get9(int i) { return getInt(m_9, i); }
    int get10(int i) { return getInt(m_10, i); }
    int get11(int i) { return getInt(m_11, i); }

private:
    CDABColumn m_0;
    CDABColumn m_1;
    CDABColumn m_2;
    CDABColumn m_3;
    CDABColumn m_4;
    CDABColumn m_5;
    CDABColumn m_6;
    CDABColumn m_7;
    CDABColumn m_8;
    CDABColumn m_9;
    CDABColumn m_10;
    CDABColumn m_11;
};

class CDABCurrentAudioComponent : public CDABAttribute {
public:
    int isValidTag(int tag) __asm__("FUN_08c5dd90");
    unsigned short getEnsembleId(int i) __asm__("FUN_091f9ce0");
    unsigned char getEcc(int i) __asm__("FUN_091f9d14");
    unsigned getSid(int i) __asm__("FUN_091f9d48");
    unsigned short getScidi(int i) __asm__("FUN_091f9d7c");
    int hasLabel(int i) __asm__("FUN_091f9db0");
    unsigned short getLabelMask(int i) __asm__("FUN_091f9de4");
    int isPrimary(int i) __asm__("FUN_091f9e18");
    const CHBString &getLabel(int i) __asm__("FUN_091fdb50");
};

class CDABCurrentTunerStatus : public CDABAttribute {
public:
    int getFrequency(int i) __asm__("FUN_091fa0c8");
    const CHBString &getLabel(int i) __asm__("FUN_091fdae8");
    int getSync(int i) __asm__("FUN_091fa02c");
    unsigned short getQuality(int i) __asm__("FUN_091fa0fc");
    unsigned short getEnsembleId(int i) __asm__("FUN_091f9f5c");
    unsigned char getEcc(int i) __asm__("FUN_091f9f90");
    unsigned getSid(int i) __asm__("FUN_091f9fc4");
    unsigned short getScidi(int i) __asm__("FUN_091f9ff8");
    int getServiceValid(int i) __asm__("FUN_091fa060");
    int getMute(int i) __asm__("FUN_091fa094");
};

class CDABAnnouncementFilter : public CDABAttribute {
public:
    int setFilter(unsigned short filter) __asm__("FUN_088ad048");
    int setMask(unsigned short mask) __asm__("FUN_088ad088");
    int setActive(int active) __asm__("FUN_088ad0c8");

    CDABShortValue m_filter;
};

class CDABAnnouncementStatus : public CDABAttribute {
public:
    int isActive(int i) __asm__("FUN_091fda8c");
    unsigned short getType(int i) __asm__("FUN_091fa4a4");
};

class CDABAbortAnnouncement : public CDABAttribute {
public:
    int setType(unsigned short type) __asm__("FUN_088ad108");
};

class CDABDRC : public CDABAttribute {
public:
    int setActive(int active) __asm__("FUN_088ad148");
};

class CDABFrequencyTable : public CDABAttribute {
public:
    int setTable(int table) __asm__("FUN_088ad1a0");

    CDABIntByteValue m_table;
};

class CDABForegroundModule : public CDABAttribute {
public:
    int setModule(int module) __asm__("FUN_088ad1f8");

    CDABIntByteValue m_module;
};

class CDABLinking : public CDABAttribute {
public:
    int setMode(int mode) __asm__("FUN_088ad250");

    CDABIntByteValue m_mode;
};

class CDABLinkingDelay : public CDABAttribute {
public:
    int set0(unsigned char value) __asm__("FUN_088ad2a8");
    int set1(unsigned char value) __asm__("FUN_088ad300");
    int set2(unsigned char value) __asm__("FUN_088ad358");
    int set3(unsigned char value) __asm__("FUN_088ad3b0");
    int set4(unsigned char value) __asm__("FUN_088ad408");
    int set5(unsigned short value) __asm__("FUN_088ad460");
    int set6(unsigned short value) __asm__("FUN_088ad4b8");
    int set7(unsigned short value) __asm__("FUN_088ad510");

    int m_424;
    CDABByteValue m_0;
    CDABByteValue m_1;
    CDABByteValue m_2;
    CDABByteValue m_3;
    CDABByteValue m_4;
    CDABShortValue m_5;
    CDABShortValue m_6;
    CDABShortValue m_7;
};

class CDABLinkingTuner : public CDABAttribute {
public:
    int set0(unsigned char value) __asm__("FUN_088ad568");
    int set1(unsigned char value) __asm__("FUN_088ad5c0");
    int set2(unsigned char value) __asm__("FUN_088ad618");
    int set3(unsigned char value) __asm__("FUN_088ad670");
    int set4(unsigned char value) __asm__("FUN_088ad6c8");
    int set5(unsigned char value) __asm__("FUN_088ad720");
    int set6(unsigned char value) __asm__("FUN_088ad778");

    int m_424;
    CDABByteValue m_0;
    CDABByteValue m_1;
    CDABByteValue m_2;
    CDABByteValue m_3;
    CDABByteValue m_4;
    CDABByteValue m_5;
    CDABByteValue m_6;
};

class CDABTunerOccupiedState : public CDABAttribute {
public:
    CDABShortValue m_state;
};

class CDABTunerOccupied : public CDABAttribute {
public:
    int setOccupied(int occupied) __asm__("FUN_088ad7d0");
};

class CDABStreamValue {
public:
    const CHBByteStream &get() const __asm__("FUN_0809baa4");

private:
    char m_0[36];
};

class CDABBackgroundScan : public CDABAttribute {
public:
    char m_424[28];
    CDABIntByteValue m_count;
    CDABStreamValue m_data;
};

class CDABDevice {
public:
    static CDABDevice *create(int instance, CDABDeviceListener *listener, int blocking) __asm__("FUN_088b44c8");
    void removeListener(CDABDeviceListener *listener) __asm__("FUN_08c6f068");
    CDABSeekService &getSeekService() __asm__("FUN_091fceac");
    CDABTuneEnsemble &getTuneEnsemble() __asm__("FUN_091fcebe");
    CDABSelectAudioService &getSelectAudioService() __asm__("FUN_091fced2");
    CDABCurrentEnsemble &getCurrentEnsemble() __asm__("FUN_091fcee6");
    CDABCurrentAudioService &getCurrentAudioService() __asm__("FUN_091fcefa");
    CDABCurrentAudioComponent &getCurrentAudioComponent() __asm__("FUN_091fcf0e");
    CDABCurrentTunerStatus &getTunerStatus() __asm__("FUN_091fcf22");
    CDABAnnouncementFilter &getAnnouncementFilter() __asm__("FUN_091fcf36");
    CDABAnnouncementStatus &getAnnouncementStatus() __asm__("FUN_091fcf4a");
    CDABAbortAnnouncement &getAbortAnnouncement() __asm__("FUN_091fcf5e");
    CDABDRC &getDRC() __asm__("FUN_091fcf72");
    CDABAttribute &getRadioText() __asm__("FUN_091fcf86");
    CDABFrequencyTable &getFrequencyTable() __asm__("FUN_091fcf9a");
    CDABEnsembleTable &getEnsembleList() __asm__("FUN_091fcfae");
    CDABAudioServiceList &getAudioServiceList() __asm__("FUN_091fcfc2");
    CDABAudioComponentTable &getAudioComponentList() __asm__("FUN_091fcfd6");
    CDABQualityInfoTable &getQualityInfo() __asm__("FUN_091fcfea");
    CDABForegroundModule &getForegroundModule() __asm__("FUN_091fcffe");
    CDABLinking &getLinking() __asm__("FUN_091fd012");
    CDABLinkingDelay &getLinkingDelay() __asm__("FUN_091fd026");
    CDABFrequencyListTable &getFrequencyList() __asm__("FUN_091fd03a");
    CDABLinkingTuner &getLinkingTuner() __asm__("FUN_091fd04e");
    CDABMOTTable &getMOTDecoder() __asm__("FUN_091fd062");
    CDABUserAppTable &getUserAppList() __asm__("FUN_091fd076");
    CDABSelectUserApp &getSelectUserApp() __asm__("FUN_091fd08a");
    CDABTunerOccupiedState &getTunerOccupiedState() __asm__("FUN_091fd09e");
    CDABTunerOccupied &getTunerOccupied() __asm__("FUN_091fd0b2");
    CDABBackgroundScan &getBackgroundScanData() { return m_backgroundScan; }
    CDABAttribute &getBackgroundScan() __asm__("FUN_091fd0c6");
    static unsigned char getFBlockId() __asm__("FUN_091fd0da");
    unsigned short getInstance() const { return m_instanceHigh << 8 | m_instanceId; }
    unsigned char getInstanceHigh() const { return m_instanceHigh; }
    unsigned char getInstanceId() const { return m_instanceId; }
    unsigned short getQueueId() const { return m_queueId; }
    int getSelectUserAppError(unsigned short handle) { return m_selectUserApp.getError(handle); }

private:
    char m_0[4];
    unsigned char m_instanceHigh;
    unsigned short m_queueId;
    char m_8[64 - 8];
    unsigned char m_instanceId;
    char m_65[13032 - 65];
    CDABSelectUserApp m_selectUserApp;
    char m_13456[14524 - 13032 - sizeof(CDABSelectUserApp)];
    CDABBackgroundScan m_backgroundScan;
};

class CFollowingMasterControl : public CDABAttribute {
public:
    virtual void reset() __asm__("FUN_0920edb4");
    int setActive(int active) __asm__("FUN_088ad828");
    int setSource(int source) __asm__("FUN_088ad880");
    int setInstance(unsigned short instance) __asm__("FUN_088ad8d8");
    int setData(const CHBByteStream &data) __asm__("FUN_088ad930");

    int m_424;
    CDABBoolValue m_active;
    CDABIntByteValue m_source;
    char m_472[656 - 92 - 472];
};

class CFollowingMasterState : public CDABAttribute {
public:
    virtual void reset() __asm__("FUN_0920f044");
    int m_424;
    CDABBoolValue m_fm;
    char m_448[1672 - 656 - 448];
};

class CFollowingMasterSettings : public CDABAttribute {
public:
    virtual void reset() __asm__("FUN_0920f57c");
    int setEnforcedSource(unsigned short source) __asm__("FUN_088ad988");
    int setQualityLinkingThreshold(unsigned char threshold) __asm__("FUN_088ad9e0");
    int setLinkBackDelay(unsigned char delay) __asm__("FUN_088ada38");
    int setFMMinQualityThreshold(unsigned char threshold) __asm__("FUN_088ada90");
    int set7(unsigned char value) __asm__("FUN_088adae8");

    int m_424;
    CDABShortValue m_enforcedSource;
    CDABByteValue m_qualityLinkingThreshold;
    CDABByteValue m_linkBackDelay;
    CDABByteValue m_fmMinQualityThreshold;
    CDABByteValue m_7;
};

class CFollowingMasterFMQuality : public CDABTable {
public:
    virtual void reset() __asm__("FUN_0920f8d4");
    int count() const { return m_count; }
    int getFrequency(int i) { return getInt(m_frequency, i); }
    unsigned short getQuality(int i) { return getShort(m_quality, i); }

private:
    CDABColumn m_frequency;
    CDABColumn m_quality;
};

class CFollowingMasterDABQuality : public CDABTable {
public:
    virtual void reset() __asm__("FUN_0920f7d4");
    int count() const { return m_count; }
    unsigned short getEnsembleId(int i) { return getShort(m_ensembleId, i); }
    unsigned char getEcc(int i) { return getByte(m_ecc, i); }
    unsigned char getQuality(int i) { return getByte(m_quality, i); }
    int getSid(int i) { return getInt(m_sid, i); }
    int getFrequency(int i) { return getInt(m_frequency, i); }

private:
    CDABColumn m_ensembleId;
    CDABColumn m_ecc;
    CDABColumn m_quality;
    CDABColumn m_sid;
    CDABColumn m_frequency;
};

class CFollowingMasterDevice {
public:
    static CFollowingMasterDevice *create(int instance, CDABDeviceListener *listener, int blocking) __asm__("FUN_087e0da8");
    void removeListener(CDABDeviceListener *listener) __asm__("FUN_08c6f068");
    unsigned short getInstance() const { return m_instanceHigh << 8 | m_instanceId; }
    const CFollowingMasterFMQuality &getFMQualityTable() const __asm__("FUN_0920f5d4");
    const CFollowingMasterDABQuality &getDABQualityTable() const __asm__("FUN_0920f5e8");
    CFollowingMasterControl &getControl() { return m_control; }
    CFollowingMasterState &getState() { return m_state; }
    CFollowingMasterSettings &getSettings() { return m_settings; }
    CFollowingMasterFMQuality &getFMQuality() { return m_fmQuality; }
    CFollowingMasterDABQuality &getDABQuality() { return m_dabQuality; }

    char m_0[4];
    unsigned char m_instanceHigh;
    char m_5[64 - 5];
    unsigned char m_instanceId;
    char m_65[92 - 65];
    CFollowingMasterControl m_control;
    CFollowingMasterState m_state;
    CFollowingMasterSettings m_settings;
    CFollowingMasterFMQuality m_fmQuality;
    CFollowingMasterDABQuality m_dabQuality;
};

class CAudioManagementListener;

class CAudioManagementProxy {
public:
    static CAudioManagementProxy *getProxy(const char *roleName) __asm__("FUN_0839075c");
    static void releaseProxy(const char *roleName) __asm__("FUN_083907e4");
    void addListener(unsigned id, CAudioManagementListener *listener) __asm__("FUN_0839085c");
    void removeListener(unsigned id, CAudioManagementListener *listener) __asm__("FUN_08390870");
    void registerSource(const int &id, unsigned char fblock, unsigned char inst, unsigned char nr) __asm__("FUN_08390948");
    const int &getAvailable() const { return m_available; }
    int getAvailableValidity() const { return m_availableValidity; }

private:
    char m_0[100];
    int m_available;
    char m_104[0xec - 104];
    int m_availableValidity;
};

class CPersistencyAdminListener;

enum PersistencyAccess {
    PERSISTENCY_GENERAL = 1
};

enum PersistencyMode {
    PERSISTENCY_STORE = 3
};

class CPersistencyAdminProxy {
public:
    static CPersistencyAdminProxy *getProxy(const char *roleName) __asm__("FUN_0852954c");
    static void releaseProxy(const char *roleName) __asm__("FUN_085295a8");
    void addListener(const CHBString &name) __asm__("FUN_08529688");
    void removeListener(const CHBString &name) __asm__("FUN_085296cc");
    int requestStore(CPersistencyAdminListener *listener, const CHBString &name, int version, const CInterfaceVersion &interfaceVersion,
                      const CHBByteStream &data, const PersistencyAccess &access, const PersistencyMode &mode) __asm__("FUN_08529710");
};

class CHBComponent {
public:
    static CHBComponent getCurrent() __asm__("FUN_0807543c");
    const char *const &getName() const __asm__("FUN_08074a88");

private:
    int m_0;
};

class CHBComponentBase {
public:
    CHBComponentBase();
    virtual ~CHBComponentBase();
    virtual CInterfaceVersion getInterfaceVersion() = 0;

private:
    int m_4[4];
};

class CSPHDABTunerStub {
public:
    CSPHDABTunerStub();
    virtual ~CSPHDABTunerStub();
    virtual void processEvent(const CHBNotificationEvent &event);
    virtual CInterfaceVersion getInterfaceVersion() = 0;
    virtual void updateSelectedEnsemble(const CDABEnsemble &ensemble);
    virtual void updateSelectedService(const CDABService &service);
    virtual void updateSelectedComponent(const CDABComponent &component);
    virtual void updateSelectedFrequency(const CDABFrequency &frequency);
    virtual void updateEnsembleList(const void *list);
    virtual void updateServiceList(const void *list);
    virtual void updateComponentList(const void *list);
    virtual void updateDataServiceList(const void *list);
    virtual void updateFrequencyList(const void *list);
    virtual void updateRadioText(const CDABRadioText &text);
    virtual void updateSyncStatus(const int &status) __asm__("FUN_09169a44");
    virtual void updateQuality(unsigned short quality);
    virtual void updateDRCSwitchStatus(int status);
    virtual void updateLinkingSwitchStatus(const int &status);
    virtual void updateFrequencyTableSwitchStatus(const int &status);
    virtual void updateAnnouncementFilterSwitchStatus(unsigned short filter);
    virtual void updateAnnouncementStatus(const int &status);
    virtual void updateLinkingStatus(const int &status);
    virtual void updateLinkingUsageStatus(int status);
    virtual void updateAudioStatus(const int &status);
    virtual void updateDetectedDevice(const int &device);
    virtual void updateQualityInfo(const CHBString &info);
    virtual void requestSelectService(const int &mode, const unsigned &sid, const unsigned short &ensembleId, const unsigned char &ecc,
                                      const unsigned short &scidi, const unsigned char &index) = 0;
    virtual void requestSeekService(const int &mode) = 0;
    virtual void requestTuneEnsemble(const int &mode, const unsigned short &ensembleId, const unsigned char &ecc, const unsigned &frequency,
                                     const CHBString &label) = 0;
    virtual void requestSelectDataService(const unsigned short &ensembleId, const unsigned char &ecc, const unsigned &sid,
                                          const unsigned short &scidi) = 0;
    virtual void requestReset() = 0;
    virtual void requestSwitchDRC(const int &mode) = 0;
    virtual void requestSwitchLinking(const int &mode) = 0;
    virtual void requestSwitchLinkingDeviceUsage(const int &usage) = 0;
    virtual void requestSwitchFrequencyTable(const int &table) = 0;
    virtual void requestSwitchAnnouncementFilter(const unsigned short &filter) = 0;
    virtual void requestAbortAnnouncement() = 0;
    virtual void responseSelectServiceStatus(const int &status);
    virtual void responseSeekServiceStatus(const int &status);
    virtual void responseTuneEnsembleStatus(const int &status);
    virtual void responseSelectDataServiceStatus(const int &status);
    virtual void onClientAttached();
    virtual void onClientDetached();
    void notify(unsigned id) __asm__("FUN_09169020");
    CDABEnsemble &getSelectedEnsemble() { return m_ensemble; }
    CDABService &getSelectedService() { return m_service; }
    CDABList<CDABEnsemble> &getEnsembleList() { return m_ensembleList; }
    CDABList<CDABService> &getServiceList() { return m_serviceList; }
    CDABList<CDABComponent> &getComponentList() { return m_componentList; }
    CDABList<CDABDataService> &getDataServiceList() { return m_dataServiceList; }
    CDABList<CDABFrequencyLabel> &getFrequencyList() { return m_frequencyList; }
    CDABComponent &getSelectedComponent() { return m_component; }
    int getSyncStatus() const { return m_syncStatus; }
    const int &getLinkingSwitchStatus() const { return m_linkingSwitchStatus; }
    CDABRadioText &getRadioText() { return m_radioText; }
    CHBString &getQualityInfo() { return m_qualityInfo; }

protected:
    int m_4[26];
    CDABEnsemble m_ensemble;
    CDABService m_service;
    CDABComponent m_component;
    CDABFrequencyLabel m_frequency;
    CDABList<CDABEnsemble> m_ensembleList;
    CDABList<CDABService> m_serviceList;
    CDABList<CDABComponent> m_componentList;
    CDABList<CDABDataService> m_dataServiceList;
    CDABList<CDABFrequencyLabel> m_frequencyList;
    CDABRadioText m_radioText;
    int m_syncStatus;
    int m_412[2];
    int m_linkingSwitchStatus;
    int m_424[16];
    CHBString m_qualityInfo;
    int m_492[22];
};

class CSPHDABTunerEngineeringStub {
public:
    CSPHDABTunerEngineeringStub();
    virtual ~CSPHDABTunerEngineeringStub();
    virtual void processEvent(const CHBNotificationEvent &event);
    virtual CInterfaceVersion getInterfaceVersion() = 0;
    virtual void updateTestMode(const int &mode);
    virtual void update20();
    virtual void update24();
    virtual void updateServiceIndex(unsigned char index);
    virtual void updateServiceCount(unsigned char count);
    virtual void updateFrequencyListActive(int active);
    virtual void update40();
    virtual void update44();
    virtual void update48();
    virtual void updateSync(int sync) __asm__("FUN_0916e15c");
    virtual void updateMute(int mute) __asm__("FUN_0916e120");
    virtual void updateServiceValid(int valid) __asm__("FUN_0916e0e4");
    virtual void updateLinkingFeature(int active);
    virtual void updateEnforcedLinkingSource(const int &source);
    virtual void update72();
    virtual void update76(int value) __asm__("FUN_0916e004");
    virtual void update80();
    virtual void update84();
    virtual void update88();
    virtual void updateForegroundModule(unsigned char module);
    virtual void updateAnnouncementFilter(unsigned short filter) __asm__("FUN_0916defc");
    virtual void updateAnnouncementStatus(const DABAnnouncementStatus &status) __asm__("FUN_0916debc");
    virtual void updateSupportedAnnouncements(unsigned short types);
    virtual void updateLinkingDeviceUsage(int used);
    virtual void updateSettings(unsigned short settings);
    virtual void update116();
    virtual void requestSetTestMode(const int &mode) = 0;
    virtual void requestTriggerDebugCommand(const int &command, const int &param1, const int &param2) = 0;
    virtual void requestSwitchFrequencyList(const int &active) = 0;
    virtual void requestSetLinkingDelay(const unsigned char &field, const int &value) = 0;
    virtual void requestSetLinkingTuner(const unsigned char &field, const int &value) = 0;
    virtual void requestSetLinkingFeature(const int &active) = 0;
    virtual void requestSetEnforcedLinkingSource(const int &source) = 0;
    virtual void requestSetFollowingMaster(const int &field, const int &value) = 0;
    virtual void request152() = 0;
    virtual void requestSetForegroundModule(const unsigned char &module) = 0;
    virtual void requestAbortAnnouncement(const unsigned short &type) = 0;
    virtual void requestSwitchAnnouncementFilter(const unsigned short &filter) = 0;
    virtual void requestSetSettings(const unsigned short &settings) = 0;
    virtual void onClientAttached();
    virtual void onClientDetached();
    void notify(unsigned id) __asm__("FUN_0916d588");
    CDABQualityInfo &getForegroundQualityInfo() { return m_foregroundQualityInfo; }
    CDABQualityInfo &getBackgroundQualityInfo() { return m_backgroundQualityInfo; }
    CDABList<CDABEngineeringFrequency> &getEngineeringFrequencyList() { return m_frequencyList; }
    CDABList<CDABMOTInfo> &getMOTList() { return m_motList; }
    CDABList<CDABFMQuality> &getFMQualityList() { return m_fmQualityList; }
    CDABList<CDABDABQuality> &getDABQualityList() { return m_dabQualityList; }
    CDABList<unsigned short> &getBackgroundScanList() { return m_backgroundScanList; }
    CDABLinkingDelayInfo &getLinkingDelayInfo() { return m_linkingDelayInfo; }
    CDABLinkingTunerInfo &getLinkingTunerInfo() { return m_linkingTunerInfo; }
    CDABFollowingMasterSettings &getFollowingMasterSettings() { return m_followingMasterSettings; }

protected:
    int m_4[27];
    CDABQualityInfo m_foregroundQualityInfo;
    CDABQualityInfo m_backgroundQualityInfo;
    int m_136[2];
    CDABLinkingDelayInfo m_linkingDelayInfo;
    CDABLinkingTunerInfo m_linkingTunerInfo;
    CDABList<CDABEngineeringFrequency> m_frequencyList;
    int m_188[5];
    CDABFollowingMasterSettings m_followingMasterSettings;
    int m_216;
    CDABList<CDABFMQuality> m_fmQualityList;
    CDABList<CDABDABQuality> m_dabQualityList;
    CDABList<CDABMOTInfo> m_motList;
    int m_324[5];
    CDABList<unsigned short> m_backgroundScanList;
    int m_360[26];
};

class CPersistence {
public:
    CPersistence();
    virtual ~CPersistence();
    virtual void processEvent(const CHBNotificationEvent &event);
    virtual CInterfaceVersion getInterfaceVersion() = 0;
    virtual void requestReset() = 0;
    virtual void requestGeneralData(const char &valid, const CInterfaceVersion &version, CHBByteStream &data) = 0;
    virtual void requestStoreGeneralPersistency(const CHBString &name) = 0;
    virtual void requestStoreGeneralData() = 0;
    virtual void responseStoreGeneralPersistency(const CHBString &name) __asm__("FUN_08527458");
    virtual void responseStoreGeneralData(const CHBString &name) __asm__("FUN_085273bc");
    virtual void onClientAttached();
    virtual void onClientDetached();

private:
    int m_4[26];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processTimerEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CDABDeviceListener {
public:
    CDABDeviceListener();
    virtual ~CDABDeviceListener();
    virtual void processLogDevInfoEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CAudioManagementListener {
public:
    CAudioManagementListener();
    virtual ~CAudioManagementListener();
    virtual void processAudioManagementNotificationEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CPersistencyAdminListener {
public:
    CPersistencyAdminListener();
    virtual ~CPersistencyAdminListener();
    virtual void processPersistencyNotificationEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CDABTunerIPCheckListener {
public:
    CDABTunerIPCheckListener();
    virtual ~CDABTunerIPCheckListener();
    virtual void processDABTunerIPCheckEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CDABTunerIPCheckThread {
public:
    virtual ~CDABTunerIPCheckThread();
    virtual int execute() __asm__("FUN_088bbda8");
    static void notifyAvailable(const int &available) __asm__("FUN_088bbd88");
    static void addListener(CDABTunerIPCheckListener *listener) __asm__("FUN_088aec84");
    static int create(const char *name) __asm__("FUN_088b3d54");

private:
    int m_4[10];
    int m_initialized;
    int m_socket;
};

class CDABTunerPresCtrl : public CHBComponentBase,
                          public CSPHDABTunerStub,
                          public CSPHDABTunerEngineeringStub,
                          public CPersistence,
                          public CHBTimerListener,
                          public CDABDeviceListener,
                          public CAudioManagementListener,
                          public CPersistencyAdminListener,
                          public CDABTunerIPCheckListener {
public:
    CDABTunerPresCtrl();
    virtual ~CDABTunerPresCtrl();
    virtual CInterfaceVersion getInterfaceVersion() __asm__("FUN_088adc50");
    virtual void processLogDevInfoEvent(const CHBNotificationEvent &event) __asm__("FUN_088b9fac");
    virtual void processTimerEvent(const CHBNotificationEvent &event) __asm__("FUN_088b8b64");
    virtual void processAudioManagementNotificationEvent(const CHBNotificationEvent &event) __asm__("FUN_088b0b54");
    virtual void processPersistencyNotificationEvent(const CHBNotificationEvent &event) __asm__("FUN_088adcb4");
    virtual void processDABTunerIPCheckEvent(const CHBNotificationEvent &event) __asm__("FUN_088b8a8c");
    virtual void requestSelectService(const int &mode, const unsigned &sid, const unsigned short &ensembleId, const unsigned char &ecc,
                                      const unsigned short &scidi, const unsigned char &index) __asm__("FUN_088ba7f8");
    virtual void requestSeekService(const int &mode) __asm__("FUN_088ba6cc");
    virtual void requestTuneEnsemble(const int &mode, const unsigned short &ensembleId, const unsigned char &ecc, const unsigned &frequency,
                                     const CHBString &label) __asm__("FUN_088ba54c");
    virtual void requestSelectDataService(const unsigned short &ensembleId, const unsigned char &ecc, const unsigned &sid,
                                          const unsigned short &scidi) __asm__("FUN_088b0080");
    virtual void requestReset() __asm__("FUN_088adf74");
    virtual void requestSwitchDRC(const int &mode) __asm__("FUN_088adf90");
    virtual void requestSwitchLinking(const int &mode) __asm__("FUN_088adffc");
    virtual void requestSwitchLinkingDeviceUsage(const int &usage) __asm__("FUN_088ae1c8");
    virtual void requestSwitchFrequencyTable(const int &table) __asm__("FUN_088ae290");
    virtual void requestSwitchAnnouncementFilter(const unsigned short &filter) __asm__("FUN_088ae358");
    virtual void requestAbortAnnouncement() __asm__("FUN_088ae43c");
    virtual void requestSetTestMode(const int &mode) __asm__("FUN_088b0924");
    virtual void requestTriggerDebugCommand(const int &command, const int &param1, const int &param2) __asm__("FUN_088b369c");
    virtual void requestSwitchFrequencyList(const int &active) __asm__("FUN_088ae5e0");
    virtual void requestSetLinkingDelay(const unsigned char &field, const int &value) __asm__("FUN_088ae6d0");
    virtual void requestSetLinkingTuner(const unsigned char &field, const int &value) __asm__("FUN_088ae7cc");
    virtual void requestSetLinkingFeature(const int &active) __asm__("FUN_088ae8b8");
    virtual void requestSetEnforcedLinkingSource(const int &source) __asm__("FUN_088ae950");
    virtual void requestSetFollowingMaster(const int &field, const int &value) __asm__("FUN_088ae988");
    virtual void request152() __asm__("FUN_088b1354");
    virtual void requestSetForegroundModule(const unsigned char &module) __asm__("FUN_088aeaf8");
    virtual void requestAbortAnnouncement(const unsigned short &type) __asm__("FUN_088aeb80");
    virtual void requestSetSettings(const unsigned short &settings) __asm__("FUN_088b8a40");
    virtual void requestReset132() __asm__("FUN_088aec20");
    virtual void requestGeneralData(const char &valid, const CInterfaceVersion &version, CHBByteStream &data) __asm__("FUN_088b7774");
    virtual void requestStoreGeneralPersistency(const CHBString &name) __asm__("FUN_088b4258");
    virtual void requestStoreGeneralData() __asm__("FUN_088aec40");

private:
    int isMethodRunning() __asm__("FUN_088add50");
    int isRadioUnit() __asm__("FUN_088afa04");
    int convertSeekMode(int mode) __asm__("FUN_088ade08");
    int convertSelectionMode(int mode) __asm__("FUN_088afb28");
    void printSeekServiceModeDsi(const char *text, int mode) __asm__("FUN_088ade38");
    void printEnsemble(int index, const CDABEnsemble &ensemble) __asm__("FUN_088ae44c");
    void printService(int index, const CDABService &service) __asm__("FUN_088ae4cc");
    void printComponent(int index, const CDABComponent &component) __asm__("FUN_088ae550");
    void responseSelectService(int status) __asm__("FUN_088adc74");
    void responseSeekService(int status) __asm__("FUN_088af27c");
    void responseTuneEnsemble(int status) __asm__("FUN_088adeb4");
    void responseSelectDataService(int status) __asm__("FUN_088adf38");
    void processProcessing(const CHBNotificationEvent &event) __asm__("FUN_088aee08");
    void processProcessingSeekService() __asm__("FUN_088aeca0");
    void processProcessingTuneEnsemble() __asm__("FUN_088aed0c");
    void processProcessingSelectAudioService() __asm__("FUN_088aed60");
    void processProcessingSelectUserAppRU() __asm__("FUN_088aedb4");
    void processStatusAnnouncementFilterRU() __asm__("FUN_088aee7c");
    void processStatusEngineeringForegroundModuleRU() __asm__("FUN_088aef5c");
    void processStatusLinkingRU() __asm__("FUN_088af030");
    void processStatusFollowingMasterControl() __asm__("FUN_088af1d8");
    void processStatusTunerOccupiedStateRU() __asm__("FUN_088af12c");
    void processStatusCurrentAudioComponent(int tag) __asm__("FUN_088af2ac");
    void processStatusCurrentTunerStatusFreq() __asm__("FUN_088af414");
    void processStatusAnnouncementStatusRU() __asm__("FUN_088af4d0");
    void updateRadioText(const CHBString &text) __asm__("FUN_088af58c");
    void processStatusLinkingTuner() __asm__("FUN_088af744");
    void processStatusLinkingDelay() __asm__("FUN_088af7f4");
    void processStatusFollowingMasterSettings() __asm__("FUN_088af910");
    void enableListNotifications() __asm__("FUN_088afa90");
    void startListUpdates() __asm__("FUN_088afa1c");
    void sendSelectAudioService(const CDABServiceRequest &request) __asm__("FUN_088afb58");
    void sendSeekService(int mode) __asm__("FUN_088afcd4");
    void sendTuneEnsemble(const CDABTuneRequest &request) __asm__("FUN_088afde8");
    void sendSelectUserApp(const CDABServiceRequest &request) __asm__("FUN_088aff4c");
    void switchTestNotifications() __asm__("FUN_088b0190");
    void switchTestListeners() __asm__("FUN_088b04c4");
    void disableNotifications() __asm__("FUN_088b024c");
    void enableNotifications() __asm__("FUN_088b03a0");
    void removeListeners() __asm__("FUN_088b05a4");
    void addListeners() __asm__("FUN_088b0774");
    void registerAudioSources() __asm__("FUN_088b0a4c");
    void updateQualityText() __asm__("FUN_088b0ba4");
    void processStatusFollowingMasterState() __asm__("FUN_088b0c30");
    void triggerNextMethodAfterAbort() __asm__("FUN_088b0d40");
    void processStatusCurrentTunerStatusSync() __asm__("FUN_088b0e70");
    void processResultSelectUserAppRU(int error) __asm__("FUN_088b1018");
    void processStatusEngineeringQualityInfoRU(int pos) __asm__("FUN_088b1110");
    void updateSupportedAnnouncementTypes() __asm__("FUN_088b1390");
    void rankTexts(const unsigned short *texts, unsigned width, unsigned char *ranks, unsigned count) __asm__("FUN_088b1470");
    void printDataService(int index, const CDABDataService &service) __asm__("FUN_088b155c");
    static void printStream(const CHBByteStream &stream) __asm__("FUN_088b160c");
    void printDataServiceList() __asm__("FUN_088b21d0");
    void printComponentList() __asm__("FUN_088b23a0");
    void printServiceList() __asm__("FUN_088b255c");
    void printEnsembleList() __asm__("FUN_088b2600");
    void writeDataServicesToStream(CHBByteStream &stream) __asm__("FUN_088b223c");
    void writeComponentsToStream(CHBByteStream &stream) __asm__("FUN_088b240c");
    void writeEnsemblesToStream(CHBByteStream &stream) __asm__("FUN_088b266c");
    void sortEnsembleList() __asm__("FUN_088b2e60");
    void sortServiceList() __asm__("FUN_088b2784");
    void sortComponentList() __asm__("FUN_088b3ae8");
    void sortDataServiceList() __asm__("FUN_088b3048");
    void removeURLs() __asm__("FUN_088b31d8");
    void updateServiceCountOfEnsemble() __asm__("FUN_088b2960");
    void updateServiceIndexInEnsemble() __asm__("FUN_088b2c28");
    void updateLists() __asm__("FUN_088b2a00");
    void processStatusCurrentEnsemble(int tag) __asm__("FUN_088b2ab8");
    int selectServiceByIndex(int index) __asm__("FUN_088b2cd8");
    void readPTYCodes(const CHBByteStream &stream, CDABList<char> &programTypes) __asm__("FUN_088b4a40");
    int convertUserAppType(int type) __asm__("FUN_088af8f0");
    void processMethodStates() __asm__("FUN_088b8590");
    void processStatusCurrentAudioService(int tag) __asm__("FUN_088b8390");
    void processStatusUserAppListRU(int pos, int tag, int timeout) __asm__("FUN_088b7990");
    void processResultSelectAudioService(int error) __asm__("FUN_088b85d0");
    void processResultTuneEnsemble(int error) __asm__("FUN_088b8744");
    void processResultSeekService(int error) __asm__("FUN_088b87f4");
    void processError(const CHBNotificationEvent &event) __asm__("FUN_088b8924");
    void processResult(const CHBNotificationEvent &event) __asm__("FUN_088b89b4");
    void processStatus(const CHBNotificationEvent &event) __asm__("FUN_088b9c64");
    void processConnected(const CHBNotificationEvent &event) __asm__("FUN_088b3d74");
    void processDisconnected(const CHBNotificationEvent &event) __asm__("FUN_088b3280");
    void processStatusFrequencyTable() __asm__("FUN_088b9ba0");
    void processStatusCurrentTunerStatus(int field) __asm__("FUN_088b80e0");
    void processStatusFollowingMasterFMQuality() __asm__("FUN_088b9148");
    void processStatusFollowingMasterDABQuality() __asm__("FUN_088b952c");
    void updateFrequencyTable(int table) __asm__("FUN_088b99cc");
    void processStatusRadioText() __asm__("FUN_088af654");
    void processStatusDRC() __asm__("FUN_088aef18");
    void processStatusBackgroundScan() __asm__("FUN_088b4b1c");
    void sendAbort(unsigned short functionId, unsigned short handle, int hasData) __asm__("FUN_088ba120");
    bool abortTuneEnsemble() __asm__("FUN_088ba250");
    bool abortSeekService() __asm__("FUN_088ba2f8");
    bool abortSelectService() __asm__("FUN_088ba3ac");
    bool abortAllMethods() __asm__("FUN_088ba460");
    int getFrequencyOfLabel(const CHBString &label) __asm__("FUN_088b3cf4");
    void readEnsemblesFromStream(CHBByteStream &stream) __asm__("FUN_088b4fac");
    void readServicesFromStream(CHBByteStream &stream) __asm__("FUN_088b5874");
    void readComponentsFromStream(CHBByteStream &stream) __asm__("FUN_088b62c8");
    void readDataServicesFromStream(CHBByteStream &stream) __asm__("FUN_088b756c");
    void writeServicesToStream(CHBByteStream &stream) __asm__("FUN_088b4144");
    void restoreCurrentEnsemble() __asm__("FUN_088b5114");
    void restoreCurrentServices() __asm__("FUN_088b5a38");
    void storeLastServices() __asm__("FUN_088b5b6c");
    void processStatusEnsembleList(int pos, int timeout) __asm__("FUN_088b5208");
    void processStatusAudioServiceList(int pos, int timeout) __asm__("FUN_088b5be4");
    void processStatusAudioComponentList(int pos, int timeout) __asm__("FUN_088b6464");
    void processStatusEngineeringFrequencyListRU(unsigned pos, int timeout) __asm__("FUN_088b6b20");
    void processStatusMOTDecoder(int pos, int timeout) __asm__("FUN_088b7050");
    void printEngineeringFrequencyList() __asm__("FUN_088b2130");
    void storeLastEnsemble() __asm__("FUN_088b2ddc");

    CDABDevice *m_device;
    CFollowingMasterDevice *m_followingMaster;
    CAudioManagementProxy *m_audioManagement;
    CPersistencyAdminProxy *m_persistencyAdmin;
    const char *m_persistencyName;
    int m_deviceType;
    int m_deviceAvailable;
    int m_followingMasterAvailable;
    int m_audioAvailable;
    CDABServiceRequest m_selectRequest;
    CDABTuneRequest m_tuneRequest;
    CDABServiceRequest m_selectDataRequest;
    int m_seekRequest;
    int m_seekMode;
    int m_linkingMode;
    int m_linkingUsage;
    int m_selectState;
    int m_seekState;
    int m_tuneState;
    int m_selectDataState;
    unsigned short m_selectHandle;
    unsigned short m_seekHandle;
    unsigned short m_tuneHandle;
    unsigned short m_selectDataHandle;
    CHBTimer m_selectTimer;
    CHBTimer m_seekTimer;
    CHBTimer m_tuneTimer;
    CHBTimer m_selectDataTimer;
    CHBTimer m_delayResponseTimer;
    int m_delayResponse;
    CHBTimer m_ensembleListTimer;
    CHBTimer m_serviceListTimer;
    CHBTimer m_componentListTimer;
    CHBTimer m_userAppListTimer;
    CHBTimer m_frequencyListTimer;
    CHBTimer m_motTimer;
    CHBTimer m_listUpdateTimer;
    CHBTimer m_listNotificationTimer;
    unsigned m_notificationTime;
    CDABFlagArray m_ensembleFlags;
    CDABFlagArray m_serviceFlags;
    CDABFlagArray m_componentFlags;
    CDABFlagArray m_userAppFlags;
    CDABFlagArray m_frequencyFlags;
    unsigned short m_ipCheckThread;
    int m_ipAvailable;
    int m_persistencyRead;
    int m_notificationTimeRead;
    int m_ensembleListReceived;
    int m_serviceListReceived;
    int m_componentListReceived;
    int m_dataServiceListReceived;
    int m_userAppListReceived;
    int m_1672;
    unsigned short m_ensembleId;
    unsigned char m_ecc;
    unsigned m_sid;
    unsigned short m_scidi;
    int m_sync;
    unsigned short m_lastEnsembleId;
    unsigned char m_lastEcc;
    unsigned m_lastSid;
    int m_testMode;
    int m_1704;
    int m_frequencyListActive;
    int m_linkingFeature;
    int m_enforcedLinkingSource;
    unsigned short m_settings;
    unsigned char m_quality;
    int m_fmActive;
    int m_ensembleTag;
    int m_serviceTag;
    int m_componentTag;
    CDABEnsemble m_storedEnsemble;
    CDABList<CDABService> m_storedServices;
};

extern const int tunerVariant __asm__("d_09a50258");
extern const char emptyText[] __asm__("s_09694810");
extern const char notText[] __asm__("s_09694808");

#endif
