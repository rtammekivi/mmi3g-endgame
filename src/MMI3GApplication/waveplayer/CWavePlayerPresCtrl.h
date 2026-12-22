#ifndef CWAVEPLAYERPRESCTRL_H
#define CWAVEPLAYERPRESCTRL_H

#pragma interface

#include "CSGMicrophone.h"

struct CWavePlayerEvent {
    int reason() const { return m_reason; }

    char m_0[20];
    int m_reason;
    unsigned short m_18;
    unsigned short m_functionId;
};

class CWavePlayerSetUpProperty {
public:
    int setWave(int wave) __asm__("FUN_089b76dc");
    int setChannel(unsigned char channel) __asm__("FUN_089b7690");
    int setPriority(int priority) __asm__("FUN_089b7774");
    int setMode(int mode) __asm__("FUN_089b7728");
    int send() __asm__("FUN_08c6d43a");
};

class CWavePlayerPlayProperty {
public:
    int setCommand(int command) __asm__("FUN_089b77c0");
    int send() __asm__("FUN_08c6d43a");
};

class CWavePlayerLogDevice : public CMostLogDevice {
public:
    CWavePlayerSetUpProperty *setUp() __asm__("FUN_0904fc84");
    CWavePlayerPlayProperty *play() __asm__("FUN_0904fc98");
};

class CWavePlayerPresCtrl {
public:
    void processEvent(const CWavePlayerEvent &event) __asm__("FUN_089b7f80");
    void playWave(int channel, unsigned wave) __asm__("FUN_089b8040");

private:
    void processSetUp() __asm__("FUN_089b7ef8");
    void processPlay() __asm__("FUN_089b7d90");
    void setState(int state) __asm__("FUN_089b7d10");

    char m_0[184];
    int m_instance;
    int m_bc;
    CWavePlayerLogDevice *m_device;
    int m_state;
    short m_channel;
    unsigned short m_wave;
};

#endif
