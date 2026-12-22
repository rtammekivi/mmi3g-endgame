#ifndef CTEMICMICROPHONEMOSTDEVICECTRL_H
#define CTEMICMICROPHONEMOSTDEVICECTRL_H

#pragma interface

#include "CMostSubSystem.h"

extern const CHBTraceInfo microphoneTrace __asm__("d_09d08d9c");

class CMicrophoneAttenuationProperty : public CMostProperty {
public:
    unsigned char index() __asm__("FUN_09003414");
    int setIndex(unsigned char index) __asm__("FUN_0900344c");
    int state() __asm__("FUN_09003430");
    int setState(int state) __asm__("FUN_090034a4");
};

class CMicrophoneMatrixProperty : public CMostProperty {
public:
    int mode() __asm__("FUN_0900371c");
    int setMode(int mode) __asm__("FUN_09003738");
};

class CMicrophoneLevelProperty : public CMostProperty {
public:
    unsigned char position() __asm__("FUN_090039d8");
    int setPosition(unsigned char position) __asm__("FUN_090039f4");
    int setLevel(int level) __asm__("FUN_09003a4c");
    int setMinimum(int minimum) __asm__("FUN_09003aa4");
    int setMaximum(int maximum) __asm__("FUN_09003afc");
};

class CMicrophoneFblock {
public:
    void registerClient(void *client) __asm__("FUN_0808eec8");

    char m_0[184];
    CMicrophoneAttenuationProperty attenuation;
    char m_272[288];
    CMicrophoneMatrixProperty matrix;
    char m_648[292];
    CMicrophoneLevelProperty level;
};

CMicrophoneFblock *getMicrophoneFblock(unsigned instance, void *device, int reserved) __asm__("FUN_089d8160");

class CtemicmicrophoneserviceProxy {
public:
    CtemicmicrophoneserviceProxy(const char *name);
    void setConnectionType(const char *type) __asm__("FUN_089eb700");
    void setPriority(unsigned priority) __asm__("FUN_089ec378");
    int SetAudioMatrix(const CtemicMostHandle &handle, const CHBString &mode, const CHBString &action) __asm__("FUN_08fe38e4");
    int GetLevel(const CtemicMostHandle &handle, unsigned char microphone) __asm__("FUN_08fe39e0");
    int SetEchoCancellation(const CtemicMostHandle &handle, const CHBString &state) __asm__("FUN_08fe3af8");

private:
    char m_0[140];
};

class CtemicmicrophoneserviceClient {
public:
    CtemicmicrophoneserviceClient();
    virtual ~CtemicmicrophoneserviceClient();
    virtual void onDisconnected();
    virtual int RespSetAudioMatrix(int result, const CtemicMostHandle &handle);
    virtual int RespGetLevel(int level, int minimum, int maximum, int result);
    virtual int RespSetEchoCancellation(int result);
};

class CtemicmicrophonemostdeviceCtrl : public CMostSubSystem, public CtemicmicrophoneserviceClient {
public:
    CtemicmicrophonemostdeviceCtrl(const char *name);
    virtual ~CtemicmicrophonemostdeviceCtrl();
    virtual int onCommand(CtemicmicrophoneserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d76fc");
    virtual void onDisconnected();
    virtual void onEchoCancellation(CtemicmicrophoneserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d77f4");
    virtual void onAudioMatrix(CtemicmicrophoneserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d7b58");
    virtual void onLevel(CtemicmicrophoneserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d7d20");
    virtual int RespSetAudioMatrix(int result, const CtemicMostHandle &handle) __asm__("FUN_089d7e34");
    virtual int RespGetLevel(int level, int minimum, int maximum, int result) __asm__("FUN_089d7f7c");
    virtual int RespSetEchoCancellation(int result) __asm__("FUN_089d8098");

private:
    CHBString modeName(const int &mode) __asm__("FUN_089d7944");

    CMicrophoneFblock *m_fblock;
    int m_requestedMode;
    int m_mode;
};

#endif
