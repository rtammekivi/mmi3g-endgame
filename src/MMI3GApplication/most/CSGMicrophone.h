#ifndef CSGMICROPHONE_H
#define CSGMICROPHONE_H

#pragma interface

#include "CMostServiceImpl.h"

extern const CHBTraceInfo microphoneDeviceTrace __asm__("d_09d08c64");

class CMostEventListener {
public:
    CMostEventListener();
    virtual ~CMostEventListener();
    virtual void onEvent(void *event);

private:
    int m_4[3];
};

class CMicrophonePreProcessingProperty {
public:
    unsigned value() __asm__("FUN_0809d03c");

private:
    int m_0[6];
};

class CMicrophoneFunctions {
public:
    char m_0[432];
    CMicrophonePreProcessingProperty preProcessing;
};

class CMostLogDevice {
public:
    CMicrophoneFunctions *functions() __asm__("FUN_090046c2");
    void connect() __asm__("FUN_08c6e434");
    void addListener(CMostEventListener *listener) __asm__("FUN_08c6f1bc");
};

class CSGMicrophoneLevel {
public:
    CSGMicrophoneLevel(unsigned char position, int level, int minimum, unsigned short maximum);
    ~CSGMicrophoneLevel();

private:
    int m_0[4];
};

class CSGMicrophoneStub {
public:
    CSGMicrophoneStub();
    virtual ~CSGMicrophoneStub();
    virtual void s2();
    virtual void s3();
    virtual void updateState(const int &state) __asm__("FUN_08fb5a64");
    virtual void updateAttenuation(const int &attenuation) __asm__("FUN_08fb5a24");
    virtual void updateMatrix(const int &matrix) __asm__("FUN_08fb59e4");
    virtual void updatePreProcessingMode(const int &mode) __asm__("FUN_08fb59a4");
    virtual void updateLevel(const CSGMicrophoneLevel &level) __asm__("FUN_08fb5944");
    virtual void requestLevel();
    virtual void requestSetAttenuation();
    virtual void requestSetMicPreProcessingMode();
    virtual void s12();
    virtual void s13();

private:
    char m_4[156];
};

class CSGMicrophone : public CHBObject, public CSGMicrophoneStub, public CMostEventListener {
public:
    CSGMicrophone();
    virtual ~CSGMicrophone();
    virtual void requestSetAttenuation();
    virtual void requestSetMicPreProcessingMode();
    virtual void requestLevel();
    virtual void onEvent(void *event);

private:
    void responseSwitchPreprocMode() __asm__("FUN_089c6cac");

    CMostLogDevice *m_device;
};

#endif
