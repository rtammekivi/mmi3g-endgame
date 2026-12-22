#ifndef CTVHI01ADAPTERS_H
#define CTVHI01ADAPTERS_H

#include "CTVHI01Adapter.h"

#pragma interface

class CTVTuneToMethod : public CTVMethod {
public:
    int setProgramId(unsigned id) __asm__("FUN_08fab048");
    int setStationType(int type) __asm__("FUN_08fab0a0");
    int startResult() __asm__("FUN_09021a18");

    CTVFlagParameter m_success;
};

class CTVTuneUpMethod : public CTVMethod {
public:
    int setMode(int mode) __asm__("FUN_08fab0f8");
    int startResult() __asm__("FUN_0902071c");

    CTVFlagParameter m_success;
};

class CTVTuneDownMethod : public CTVMethod {
public:
    int setMode(int mode) __asm__("FUN_08fab150");
    int startResult() __asm__("FUN_09020a28");

    CTVFlagParameter m_success;
};

class CTuneAdapter : public CTVHI01Adapter {
public:
    CTuneAdapter(CTVHI01StubBase *stub, CTVTuneToMethod *tuneTo, CTVTuneUpMethod *tuneUp, CTVTuneDownMethod *tuneDown);
    virtual void requestTuneTo(const unsigned &programId, const int &type) __asm__("FUN_08fab274");
    virtual void vf0c();
    virtual void requestTuneUpDown(const int &up, const int &mode) __asm__("FUN_08fab39c");
    virtual void requestStopTuneUpDown(const int &up) __asm__("FUN_08fab40c");
    virtual void processEventTuneTo(CTVFuncEvent *event) __asm__("FUN_08fab5c0");
    virtual void processEventTuneUp(CTVFuncEvent *event) __asm__("FUN_08fab6e8");
    virtual void processEventTuneDown(CTVFuncEvent *event) __asm__("FUN_08fab810");
    virtual int startTuneUp(const int &mode) __asm__("FUN_08fab470");
    virtual int startTuneDown(const int &mode) __asm__("FUN_08fab518");

private:
    CTVTuneToMethod *m_tuneTo;
    CTVTuneUpMethod *m_tuneUp;
    CTVTuneDownMethod *m_tuneDown;
    unsigned m_programId;
    unsigned char m_type;
};

class CTVProgramListProperty : public CTVRecordArrayProperty {
public:
    CTVArrayParameter m_id;
    CTVArrayParameter m_name;
    CTVArrayParameter m_type;
    CTVArrayParameter m_area;
};

class CHBMessageStream {
public:
    CHBMessageStream();
    ~CHBMessageStream();
    CHBMessageStream &operator=(const CHBMessageStream &stream) __asm__("FUN_0807d6b4");
    void clear() __asm__("FUN_0807a1cc");
    int readByte(unsigned char &value) __asm__("FUN_0805e960");
    int readShort(unsigned short &value) __asm__("FUN_0805e99c");
    int readInt(int &value) __asm__("FUN_0805e9d8");
    unsigned available() const { return m_size > m_position ? m_size - m_position : 0; }

private:
    int m_0[4];
    unsigned m_size;
    unsigned m_position;
};

class CProgramListAdapter : public CTVHI01Adapter {
public:
    CProgramListAdapter(CTVHI01StubBase *stub, CTVProgramListProperty *programs, CTVStreamProperty *ews);
    virtual void processEventBrowserListHybridTV(CTVFuncEvent *event) __asm__("FUN_08faa57c");
    virtual void processEventEWSList(CTVFuncEvent *event) __asm__("FUN_08faa620");
    virtual void handleBrowserListHybridTVStatus(CTVFuncEvent *event) __asm__("FUN_08faaa20");
    virtual void handleEWSListStatus(CTVFuncEvent *event) __asm__("FUN_08faad4c");

private:
    CTVProgramListProperty *m_programs;
    CTVStreamProperty *m_ews;
    CTVProgramList m_programList;
    CTVEwsList m_ewsList;
};

class CFixModeAdapter : public CTVHI01Adapter {
public:
    CFixModeAdapter(CTVHI01StubBase *stub, CTVFlagProperty *fixMode);
    virtual void vf08();
    virtual void processEventFixMode(CTVFuncEvent *event) __asm__("FUN_08faa3c4");

private:
    CTVFlagProperty *m_fixMode;
};

class CTVTunedProgramProperty : public CTVProperty {
public:
    int m_424;
    CTVIdParameter m_id;
    CTVStringParameter m_name;
    CTVStringParameter m_channelName;
    CTVByteParameter m_type;
    CTVByteParameter m_muteStatus;
    CTVByteParameter m_normArea;
    CTVByteParameter m_videoFormat;
    CTVByteParameter m_availableAudio;
    CTVByteParameter m_selectedAudio;
    CTVFlagParameter m_epg;
    CTVFlagParameter m_teletext;
    CTVFlagParameter m_db1;
    CTVFlagParameter m_db2;
    CTVFlagParameter m_db3;
    CTVByteParameter m_genre;
    CTVByteParameter m_rating;
    CTVByteParameter m_language;
    CTVByteParameter m_format;
    CTVByteParameter m_startHour;
    CTVByteParameter m_startMinute;
    CTVByteParameter m_endHour;
    CTVByteParameter m_endMinute;
    CTVStringParameter m_eventName;
    CTVByteParameter m_casInfo;
};

class CChannelAdapter : public CTVHI01Adapter {
public:
    CChannelAdapter(CTVHI01StubBase *stub, CTVProperty *tuner, CTVTunedProgramProperty *program);
    virtual void processEventTunedProgramHybridTV(CTVFuncEvent *event) __asm__("FUN_08fa9d58");
    virtual void handleTunedProgramHybridTVStatus(CTVFuncEvent *event) __asm__("FUN_08fa9de0");

private:
    CTVProperty *m_tuner;
    CTVTunedProgramProperty *m_program;
};

class CTVNormAreaAdapter : public CTVHI01Adapter {
public:
    CTVNormAreaAdapter(CTVHI01StubBase *stub, CTVByteProperty *normArea, CTVStreamProperty *normAreaSubList, CTVStreamProperty *normList);
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void processEventTVNormArea(CTVFuncEvent *event) __asm__("FUN_08fa9988");
    virtual void processEventTVNormAreaSubList(CTVFuncEvent *event) __asm__("FUN_08fa9a68");
    virtual void processEventTVNormList(CTVFuncEvent *event) __asm__("FUN_08fa9b34");

private:
    CTVByteProperty *m_normArea;
    CTVStreamProperty *m_normAreaSubList;
    CTVStreamProperty *m_normList;
};

class CTVSwitchSourceMethod : public CTVMethod {
public:
    CTVByteParameter m_source;
};

class CSourceAdapter : public CTVHI01Adapter {
public:
    CSourceAdapter(CTVHI01StubBase *stub, CTVSwitchSourceMethod *switchSource, CTVByteProperty *source,
        CTVByteProperty *audioFormat, CTVByteProperty *avNorm);
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void processEventSwitchSource(CTVFuncEvent *event) __asm__("FUN_08fa9318");
    virtual void processEventSource(CTVFuncEvent *event) __asm__("FUN_08fa9404");
    virtual void processEventAudioFormatTV(CTVFuncEvent *event) __asm__("FUN_08fa94d0");
    virtual void processEventAVNorm(CTVFuncEvent *event) __asm__("FUN_08fa959c");

private:
    CTVSwitchSourceMethod *m_switchSource;
    CTVByteProperty *m_source;
    CTVByteProperty *m_audioFormat;
    CTVByteProperty *m_avNorm;
};

class CTVTerminalModeProperty : public CTVProperty {
public:
    CTVByteParameter m_status;
    CTVByteParameter m_screenMode;
};

class CTVKeyPressProperty : public CTVProperty {
public:
    int setPanel(int panel) __asm__("FUN_08fa8454");
    int setKey(unsigned char key) __asm__("FUN_08fa84a0");
    int setKeyEvent(int event) __asm__("FUN_08fa84ec");

    CTVByteParameter m_panel;
    CTVByteParameter m_key;
    CTVByteParameter m_event;
};

class CTVDDATurnProperty : public CTVProperty {
public:
    CTVByteParameter m_panel;
    CTVByteParameter m_key;
    CTVSignedByteParameter m_steps;
};

class CTerminalAdapter : public CTVHI01Adapter {
public:
    CTerminalAdapter(CTVHI01StubBase *stub, CTVTerminalModeProperty *terminalMode, CTVByteProperty *keyPanelStatus, CTVKeyPressProperty *keyPress, CTVDDATurnProperty *ddaTurn, CTVByteProperty *presetKeyPanel);
    virtual void vf08();
    virtual void vf0c();
    virtual void requestSetTVKeyPress(const CTVKeyPress &key) __asm__("FUN_08fa8804");
    virtual void vf14();
    virtual void vf18();
    virtual void processEventTVTerminalMode(CTVFuncEvent *event) __asm__("FUN_08fa89d0");
    virtual void processEventTVKeyPanelStatus(CTVFuncEvent *event) __asm__("FUN_08fa8aec");
    virtual void processEventTVKeyPress(CTVFuncEvent *event) __asm__("FUN_08fa8bd0");
    virtual void processEventTVDDATurn(CTVFuncEvent *event) __asm__("FUN_08fa8d10");
    virtual void processEventTVPresetKeyPanelFBlock(CTVFuncEvent *event) __asm__("FUN_08fa8e50");

private:
    CTVTerminalModeProperty *m_terminalMode;
    CTVByteProperty *m_keyPanelStatus;
    CTVKeyPressProperty *m_keyPress;
    CTVDDATurnProperty *m_ddaTurn;
    CTVByteProperty *m_presetKeyPanel;
};

class CTVEpgModeProperty : public CTVFlagProperty {
public:
    int setMode(int mode) __asm__("FUN_08fa7554");
    int setGet() __asm__("FUN_09022ebc");
};

class CTVEpgListProperty : public CTVRecordArrayProperty {
public:
    CTVArrayParameter m_id;
    CTVArrayParameter m_type;
    CTVArrayParameter m_station;
    CTVArrayParameter m_currentName;
    CTVArrayParameter m_currentStartHour;
    CTVArrayParameter m_currentStartMinute;
    CTVArrayParameter m_currentEndHour;
    CTVArrayParameter m_currentEndMinute;
    CTVArrayParameter m_nextName;
    CTVArrayParameter m_nextStartHour;
    CTVArrayParameter m_nextStartMinute;
    CTVArrayParameter m_nextEndHour;
    CTVArrayParameter m_nextEndMinute;
};

struct CTVEpgDetailParameters {
    CTVStringParameter m_name;
    CTVByteParameter m_startHour;
    CTVByteParameter m_startMinute;
    CTVByteParameter m_endHour;
    CTVByteParameter m_endMinute;
    CTVByteParameter m_rating;
    CTVByteParameter m_format;
    CTVByteParameter m_genre;
    CTVStringParameter m_title;
    CTVStringParameter m_subtitle;
    CTVStringParameter m_description;
    CTVStringParameter m_extended;
};

class CTVEpgDetailsProperty : public CTVProperty {
public:
    int setProgramId(unsigned id) __asm__("FUN_08fa75a0");
    int setStationType(int type) __asm__("FUN_08fa75e0");
    int setGet() __asm__("FUN_09023940");

    CTVIdParameter m_id;
    CTVByteParameter m_type;
    CTVEpgDetailParameters m_current;
    CTVEpgDetailParameters m_next;
};

class CEpgAdapter : public CTVHI01Adapter {
public:
    CEpgAdapter(CTVHI01StubBase *stub, CTVEpgModeProperty *mode, CTVByteProperty *progress, CTVEpgListProperty *list, CTVEpgDetailsProperty *details);
    virtual void requestSetTVEpgMode(const int &mode) __asm__("FUN_08fa76bc");
    virtual void requestGetTVEpgDetailData(const unsigned &programId, const int &type) __asm__("FUN_08fa7754");
    virtual void processEventTVEpgMode(CTVFuncEvent *event) __asm__("FUN_08fa7818");
    virtual void processEventTVEpgProgress(CTVFuncEvent *event) __asm__("FUN_08fa78e8");
    virtual void processEventTVEpgDataList(CTVFuncEvent *event) __asm__("FUN_08fa798c");
    virtual void processEventTVEpgDetailData(CTVFuncEvent *event) __asm__("FUN_08fa7a14");
    virtual void handleTVEpgListDataStatus(CTVFuncEvent *event) __asm__("FUN_08fa7ffc");
    virtual void handleTVEpgDetailDataStatus(CTVFuncEvent *event) __asm__("FUN_08fa7ac4");

private:
    CTVEpgModeProperty *m_mode;
    CTVByteProperty *m_progress;
    CTVEpgListProperty *m_list;
    CTVEpgDetailsProperty *m_details;
};

class CTVAutostoreMethod : public CTVMethod {
public:
    CTVByteParameter m_mode;
    CTVFlagParameter m_success;
};

class CMemorylistAdapter : public CTVHI01Adapter {
public:
    CMemorylistAdapter(CTVHI01StubBase *stub, CTVAutostoreMethod *autostore);
    virtual void vf08();
    virtual void vf0c();
    virtual void processEventAutostore(CTVFuncEvent *event) __asm__("FUN_08fa733c");

private:
    CTVAutostoreMethod *m_autostore;
};

class CTunerInfoAdapter : public CTVHI01Adapter {
public:
    CTunerInfoAdapter(CTVHI01StubBase *stub, unsigned short address);
    virtual ~CTunerInfoAdapter();
};

#endif
