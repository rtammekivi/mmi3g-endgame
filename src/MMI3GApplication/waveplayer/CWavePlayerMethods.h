#ifndef CWAVEPLAYERMETHODS_H
#define CWAVEPLAYERMETHODS_H

#pragma interface

#include "CSpeechSyncStates.h"

class CMostWordItem : public CMostItem {
public:
    CMostWordItem(int value, const CMostRange &range);
    ~CMostWordItem();
};

class CMostNotificationError {
public:
    void set(int code, int info) __asm__("FUN_0809b69c");

private:
    int m_0[2];
};

struct CMostMethodState {
    int m_0;
    int m_valid;
    int m_pending;
    int m_enabled;
    int m_error;
    int m_14[6];
};

class CMostNotification : public CMostPropertyBase {
public:
    CMostNotification();
    ~CMostNotification();
    virtual void p0();

protected:
    CMostItemList m_status;
    CMostItemList m_a0;
    CMostNotificationError m_error;
    CMostMethodState m_state;
    CMostItemList m_result;
    CMostItemList m_get;
    CMostItemList m_set;
    int m_124[10];
};

extern const CMostRange wordRange __asm__("d_09a6b9f8");
extern const CMostRange activityRange __asm__("d_09ce0070");
extern const CMostRange setUpModeRange __asm__("d_09ce0060");
extern const CMostRange setUpChannelRange __asm__("d_09ce0050");
extern const CMostRange waveFormRange __asm__("d_09ce0010");
extern const CMostRange samplerateRange __asm__("d_09ce0000");
extern const CMostRange frequencyRange __asm__("d_09cdfff0");
extern const CMostRange synthesizerChannelRange __asm__("d_09cdffe0");
extern const CMostRange voiceRange __asm__("d_09cdffd0");

class CSrcActivityMethod : public CMostPropertyCtl {
public:
    CSrcActivityMethod();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_activity;
    CMostSource m_source;
};

class CSynDataInfoProperty : public CMostNotification {
public:
    CSynDataInfoProperty();
    virtual void p0();

private:
    CMostSource m_first;
    CMostSource m_second;
};

class CWaveSetUpProperty : public CMostNotification {
public:
    CWaveSetUpProperty();
    virtual void p0();

private:
    CMostSource m_mode;
    CMostSource m_channel;
    CMostSource m_index;
    CMostWordItem m_repeatCount;
    CMostWordItem m_pauseTime;
    CMostSource m_pulsTime;
};

class CWaveSynthesizerProperty : public CMostNotification {
public:
    CWaveSynthesizerProperty();
    virtual void p0();

private:
    CMostSource m_waveForm;
    CMostSource m_samplerate;
    CMostWordItem m_frequency;
    CMostSource m_channel;
    CMostSource m_voice;
};

class CWavePlayerFblock {
public:
    void init(unsigned char id, int alreadyRegistered) __asm__("FUN_08552840");

private:
    int setRegistered(int registered) __asm__("FUN_0808fa64");
    void setRoles(const bool &source, const bool &notification, const bool &sink)
    {
        m_isSource = source;
        m_hasNotification = notification;
        m_isSink = sink;
    }
    void addMethod(void *method) __asm__("FUN_08091478");

    int m_0;
    unsigned char m_id;
    char m_5[167];
    bool m_isSource;
    bool m_hasNotification;
    bool m_isSink;
    char m_175[4885];
    CSrcActivityMethod m_srcActivity;
    char m_srcRouting[364];
    CSynDataInfoProperty m_synDataInfo;
    CWaveSetUpProperty m_setUp;
    char m_wavePlay[324];
    CWaveSynthesizerProperty m_synthesizer;
};

#endif
