#ifndef CTVTUNERPRESCTRL_H
#define CTVTUNERPRESCTRL_H

#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"
#include "GLayermanagerClient.h"

struct CTVTime {
    CTVTime &operator=(const CTVTime &other)
    {
        if (&other != this) {
            m_hour = other.m_hour;
            m_minute = other.m_minute;
        }
        return *this;
    }
    int hour() const { return m_hour; }
    int minute() const { return m_minute; }

    unsigned char m_hour;
    unsigned char m_minute;
};

struct CTVProgram {
    CTVProgram();
    ~CTVProgram();
    CTVProgram &operator=(const CTVProgram &other) __asm__("FUN_0907c5a4");
    void setInfo(const CHBString &info) { m_info = info; }
    void setStart(const CTVTime &start) { m_start = start; }
    void setStop(const CTVTime &stop) { m_stop = stop; }

    CHBString m_info;
    CTVTime m_start;
    CTVTime m_stop;
};

class CTVEpgEntry {
public:
    CTVEpgEntry();
    ~CTVEpgEntry();
    void set(int pid, int type, const CHBString &station, const CTVProgram &now, const CTVProgram &next) __asm__("FUN_089b2f20");

private:
    int m_0[7];
};

class CTVEpgList {
public:
    CTVEpgList();
    ~CTVEpgList();
    void add(const CTVEpgEntry &entry) __asm__("FUN_089b4978");

private:
    int m_0[10];
};

class CTVServiceList {
public:
    CTVServiceList();
    ~CTVServiceList();
    CTVServiceList &operator=(const CTVServiceList &other) __asm__("FUN_089b4644");

private:
    int m_0[7];
};

class CTVNormAreaList {
public:
    CTVNormAreaList();
    ~CTVNormAreaList();
    int count() const { return m_count; }
    const int &at(int index) const __asm__("FUN_080a0610");
    void add(const int &area) __asm__("FUN_0806dfe8");

private:
    int m_count;
    int m_4[3];
};

class CTVEwsText {
public:
    CTVEwsText &operator=(const CTVEwsText &other) __asm__("FUN_0808ab5c");

private:
    int m_0[4];
};

struct CTVEwsTime {
    CTVEwsTime &operator=(const CTVEwsTime &other)
    {
        if (&other != this) {
            m_hour = other.m_hour;
            m_minute = other.m_minute;
            m_second = other.m_second;
        }
        return *this;
    }

    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
};

struct CTVEwsEntry {
    CTVEwsEntry();
    ~CTVEwsEntry();
    void setTime(const CTVEwsTime &time) { m_time = time; }

    int m_id;
    CTVEwsTime m_time;
    int m_severity;
    int m_category;
    CTVEwsText m_text;
};

class CTVEwsList {
public:
    CTVEwsList();
    ~CTVEwsList();
    void add(const CTVEwsEntry &entry) __asm__("FUN_089b50cc");

private:
    int m_0[11];
};

struct CTVEwsData {
    int m_id;
    int m_time;
    int m_severity;
    int m_category;
    CTVEwsText m_text;
};

class CTVEwsDataVector {
public:
    int count() const { return m_count; }
    CTVEwsData &at(int index) __asm__("FUN_089b43c0");

private:
    int m_count;
    int m_4[10];
};

struct CTVEpgTime {
    unsigned char m_bcd[3];
};

struct CTVService {
    CTVService();
    ~CTVService();
    CTVService &operator=(const CTVService &other) __asm__("FUN_0907c56c");
    void set(const CHBString &name, int pid, int type, int scrambled) __asm__("FUN_089b2ef0");
    int norm() const { return m_norm; }

    int m_pid;
    int m_type;
    CHBString m_name;
    int m_norm;
};

struct CTVTunedProgram {
    CTVTunedProgram();
    ~CTVTunedProgram();
    int audio() const { return m_audio; }
    void setAudio(int audio) { m_audio = audio; }
    void setGenre(int genre) { m_genre = genre; }
    void setRating(unsigned char rating) { m_rating = rating; }
    void setStart(const CTVTime &start) { m_start = start; }
    void setStop(const CTVTime &stop) { m_stop = stop; }

    CTVService m_service;
    CHBString m_info;
    int m_format;
    unsigned char m_stereo;
    int m_audio;
    int m_videotext;
    int m_subtitle;
    int m_epg;
    int m_radio;
    int m_ews;
    int m_audioChannel;
    int m_audioChannels;
    int m_language;
    int m_genre;
    unsigned char m_44;
    unsigned char m_rating;
    CTVTime m_start;
    CTVTime m_stop;
    CHBString m_audioName;
};

struct CTVTunedProgramData {
    CTVTunedProgramData(const CTVTunedProgramData &other);
    ~CTVTunedProgramData();

    int m_pid;
    CHBString m_name;
    CHBString m_info;
    int m_type;
    unsigned char m_scrambled;
    int m_14;
    int m_format;
    int m_1c;
    unsigned char m_stereo;
    unsigned char m_audio[3];
    int m_videotext;
    int m_subtitle;
    int m_epg;
    int m_radio;
    int m_ews;
    int m_language;
    CHBString m_audioName;
    CTVEpgTime m_start;
    CTVEpgTime m_stop;
    unsigned char m_audioChannel;
    unsigned char m_audioChannels;
    unsigned char m_genre;
    unsigned char m_rating;
};

struct CTVProgramDetail {
    CTVProgramDetail();
    ~CTVProgramDetail();
    CTVProgramDetail &operator=(const CTVProgramDetail &other) __asm__("FUN_0907c604");
    void setGenre(int genre) { m_genre = genre; }
    void setRating(unsigned char rating) { m_rating = rating; }
    void setAudio(unsigned char audio) { m_audio = audio; }
    void setScrambled(int scrambled) { m_scrambled = scrambled; }
    void setTitle(const CHBString &title) { m_title = title; }
    void setText(const CHBString &text) { m_text = text; }
    void setLanguage(const CHBString &language) { m_language = language; }
    void setExtra(const CHBString &extra) { m_extra = extra; }

    CTVProgram m_program;
    int m_genre;
    unsigned char m_rating;
    unsigned char m_audio;
    int m_scrambled;
    CHBString m_title;
    CHBString m_text;
    CHBString m_language;
    CHBString m_extra;
};

struct CTVEpgDetail {
    CTVEpgDetail();
    ~CTVEpgDetail();
    void setService(int pid, int type)
    {
        m_pid = pid;
        m_type = type;
    }

    int m_pid;
    int m_type;
    CTVProgramDetail m_now;
    CTVProgramDetail m_next;
};

struct CTVProgramDetailData {
    CHBString m_info;
    CTVEpgTime m_start;
    CTVEpgTime m_stop;
    char m_scrambled;
    unsigned char m_genre;
    unsigned char m_rating;
    unsigned char m_audio;
    CHBString m_title;
    CHBString m_text;
    CHBString m_language;
    CHBString m_extra;
};

struct CTVEpgDetailData {
    CTVEpgDetailData(const CTVEpgDetailData &other);
    ~CTVEpgDetailData();

    int m_pid;
    int m_type;
    CTVProgramDetailData m_now;
    CTVProgramDetailData m_next;
};

class CTVTunerProxy {
public:
    CTVTunerProxy();
    virtual ~CTVTunerProxy();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void updateTunedProgram(const CTVTunedProgram &program);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void updateNormAreas(const CTVNormAreaList &areas);
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void sendEpgList(const CTVEpgList &list);
    virtual void sendEpgDetail(const CTVEpgDetail &detail);
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void sendEwsList(const CTVEwsList &list);
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void responseSelectNextService(const int &result);
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();

    const int &state() const { return m_state; }
    const int &avSource() const { return m_avSource; }

protected:
    char m_4[104];
    int m_state;
    CTVServiceList m_services;
    char m_8c[80];
    int m_avSource;
    char m_e0[8];
    int m_pictureFormat;
    char m_ec[356];
};

class CTVTunerListener {
public:
    CTVTunerListener();
    virtual ~CTVTunerListener();
    virtual void v2();

private:
    char m_4[12];
};

class CVideoManagementListener {
public:
    CVideoManagementListener();
    virtual ~CVideoManagementListener();
    virtual void v2();

private:
    char m_4[12];
};

class CTVTunerSubSystem {
public:
    CTVTunerSubSystem();
    virtual ~CTVTunerSubSystem();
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

private:
    char m_4[104];
};

class CPersistence {
public:
    CPersistence();
    virtual ~CPersistence();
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

private:
    char m_4[104];
};

class CPersistenceClient {
public:
    CPersistenceClient();
    virtual ~CPersistenceClient();
    virtual void v2();

private:
    char m_4[12];
};

class CPresCtrlBase {
public:
    CPresCtrlBase();
    virtual ~CPresCtrlBase();

private:
    int m_4[4];
};

class CTVTunerDevCtrl;
class CVideoManagementDevCtrl;
class CPersistenceBroker;
class CClientRegistry;
class CDisplayManagementPresCtrl;

void removeTVTunerListener(CTVTunerDevCtrl *ctrl, unsigned id, CTVTunerListener *listener) __asm__("FUN_08478000");
void addTVTunerListener(CTVTunerDevCtrl *ctrl, unsigned id, CTVTunerListener *listener) __asm__("FUN_08477fec");
CTVTunerDevCtrl *getTVTuner(const char *name) __asm__("FUN_08477f60");
void startTVTuner(CTVTunerDevCtrl *ctrl, int enabled) __asm__("FUN_08478068");
void releaseTVTuner(const char *name) __asm__("FUN_08477f8c");
void removeVideoListener(CVideoManagementDevCtrl *ctrl, unsigned id, CVideoManagementListener *listener) __asm__("FUN_0847dcc0");
void addVideoListener(CVideoManagementDevCtrl *ctrl, unsigned id, CVideoManagementListener *listener) __asm__("FUN_0847dcac");
CVideoManagementDevCtrl *getVideoManagement(const char *name) __asm__("FUN_0847dc20");
void releaseVideoManagement(const char *name) __asm__("FUN_0847dc4c");
const char **getProgramName() __asm__("FUN_0804d424");
void removeClient(CClientRegistry *registry, const CHBString &name) __asm__("FUN_085296cc");
void addClient(CClientRegistry *registry, const CHBString &name) __asm__("FUN_08529688");
CClientRegistry *getClientRegistry(const char *name) __asm__("FUN_0852954c");
void releaseClientRegistry(CClientRegistry *registry) __asm__("FUN_085295c0");
void removePersistenceClient(CPersistenceBroker *broker, unsigned id, CPersistenceClient *client) __asm__("FUN_08719604");
void addPersistenceClient(CPersistenceBroker *broker, unsigned id, CPersistenceClient *client) __asm__("FUN_087195f0");
CPersistenceBroker *getPersistence(const char *name) __asm__("FUN_0871951c");
void releasePersistence(const char *name) __asm__("FUN_08719578");
CDisplayManagementPresCtrl *getDisplayManagement(const char *name) __asm__("FUN_0917b38c");

enum {
    TVTUNER_DISPLAYABLE = 26,
    AUX1_DISPLAYABLE = 29,
    AUX2_DISPLAYABLE = 30,
    VIDEOTEXT_DISPLAYABLE = 31
};

struct CTVEpgData {
    int m_pid;
    int m_type;
    CHBString m_station;
    CHBString m_nowInfo;
    CTVEpgTime m_nowStart;
    CTVEpgTime m_nowStop;
    CHBString m_nextInfo;
    CTVEpgTime m_nextStart;
    CTVEpgTime m_nextStop;
};

class CTVEpgDataVector {
public:
    CTVEpgDataVector();
    ~CTVEpgDataVector();
    int count() const { return m_count; }
    CTVEpgData &at(int index) __asm__("FUN_089b4544");

private:
    int m_count;
    int m_4[2];
};

struct CTVTunerEvent {
    char m_0[24];
    int m_type;
    unsigned m_id;
};

class CTVTunerPresCtrl : public CTVTunerProxy, public CTVTunerListener, public CVideoManagementListener,
                         public CTVTunerSubSystem, public CPersistence, public CPersistenceClient, public CPresCtrlBase {
public:
    CTVTunerPresCtrl();
    virtual ~CTVTunerPresCtrl();
    void createDisplayables() __asm__("FUN_089b1cdc");
    void sendEpgData() __asm__("FUN_089b4994");
    int convertType(const int &type) __asm__("FUN_089b5c88");
    CTVTime convertTime(const CTVEpgTime &time) __asm__("FUN_089b611c");
    int findService(CTVEpgEntry &entry, const CTVServiceList &services) __asm__("FUN_089b45b4");
    void selectNextService(const int &direction, const int &mode) __asm__("FUN_089b6664");
    void setNormAreas(const CTVNormAreaList &areas) __asm__("FUN_089b7178");
    void processNormAreas() __asm__("FUN_089b4684");
    void processEwsData() __asm__("FUN_089b50e8");
    CTVEwsTime convertEwsTime(const int &time) __asm__("FUN_089b622c");
    int convertSeverity(const int &severity) __asm__("FUN_089b61f4");
    int convertCategory(const int &category) __asm__("FUN_089b62b4");
    void traceEwsEntry(const CTVEwsEntry &entry) __asm__("FUN_089b43f8");
    void processEpgDetail() __asm__("FUN_089b3f04");
    void processTunedProgram() __asm__("FUN_089b38f0");
    int convertGenre(const unsigned char &genre) __asm__("FUN_089b61bc");
    int convertAudio(const unsigned char *audio) __asm__("FUN_089b5e20");
    int getNorm(int norm) __asm__("FUN_089b2438");
    void setNorm(const int &norm) __asm__("FUN_089b2324");
    void setPictureFormat(int format) __asm__("FUN_089b6820");
    void responseTuneTo() __asm__("FUN_089b2f6c");
    void responseTuneUpDown() __asm__("FUN_089b2ff4");
    void responseSwitchSource() __asm__("FUN_089b307c");
    void responseEpgDetail() __asm__("FUN_089b3104");
    void processDeviceAvailable() __asm__("FUN_089b3608");
    void processDeviceActivated() __asm__("FUN_089b318c");
    void processProgramList() __asm__("FUN_089b4d6c");
    void processMuteState() __asm__("FUN_089b3bb8");
    void processFixMode() __asm__("FUN_089b3218");
    void processSource() __asm__("FUN_089b3794");
    void processNormArea() __asm__("FUN_089b32a8");
    void processAudioFormat() __asm__("FUN_089b3874");
    void processAVNorm() __asm__("FUN_089b3c34");
    void processTerminalMode() __asm__("FUN_089b3cf4");
    void processKeyPanelStatus() __asm__("FUN_089b3d90");
    void processEpgMode() __asm__("FUN_089b3318");
    void processEpgProgress() __asm__("FUN_089b3394");
    void processEpgDataList() __asm__("FUN_089b4d04");
    void processPresetKeyPanel() __asm__("FUN_089b3404");
    void processTunerInfo() __asm__("FUN_089b423c");
    void responseStartAutostore() __asm__("FUN_089b3484");
    void responseStopAutostore() __asm__("FUN_089b350c");
    void processAutostoreStatus() __asm__("FUN_089b3594");
    void processEvent(const CTVTunerEvent &event) __asm__("FUN_089b5260");
    int convertVideoFormat(const int &status) __asm__("FUN_089b5ddc");
    void stopVideo() __asm__("FUN_089b22c4");

private:
    CTVTunerDevCtrl *m_tvTuner;
    CVideoManagementDevCtrl *m_video;
    CPersistenceBroker *m_persistence;
    CClientRegistry *m_registry;
    CDisplayManagementPresCtrl *m_displayManagement;
    CHBString m_name;
    char m_384;
    char m_385;
    CTVEpgDataVector m_epgData;
    int m_394[9];
    int m_videoRunning;
    int m_width;
    int m_height;
    int m_epgState;
};

#endif
