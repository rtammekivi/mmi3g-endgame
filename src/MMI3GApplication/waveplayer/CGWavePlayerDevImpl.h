#ifndef CGWAVEPLAYERDEVIMPL_H
#define CGWAVEPLAYERDEVIMPL_H

#pragma interface

enum { OP_SET = 0, OP_GET = 1, OP_SETGET = 2, OP_STARTRESULT = 8 };
enum { STATE_HW_ERROR = 20 };

struct SMOSTHeader {
    int opType;
    unsigned short fblock;
    unsigned short funcId;
    int m_8;
    int m_12;
    int sender;
};

struct SMOSTMessage {
    char m_pad0[20];
    SMOSTHeader header;
};

class CMOSTProperty {
public:
    void setOpType(int opType) __asm__("FUN_08099b74");
    void setErrorInfo(int info) __asm__("FUN_08099b90");
    void setReceiver(int receiver) __asm__("FUN_08099c64");
    int send() __asm__("FUN_08099b1a");
    int sendAs(int opType) __asm__("FUN_080ac1f0");
};

class CMOSTSrcActivity : public CMOSTProperty {
public:
    int activity() __asm__("FUN_08551a88");
};

class CMOSTWaveSetUp : public CMOSTProperty {
public:
    int getIndex() __asm__("FUN_08552080");
    int getRepeatCount() __asm__("FUN_0855209c");
    int getPulsTime() __asm__("FUN_085520b8");
    int getPauseTime() __asm__("FUN_085520d4");
    int setIndex(unsigned char index) __asm__("FUN_085520f0");
    int setRepeatCount(unsigned short count) __asm__("FUN_08552148");
    int setPulsTime(unsigned char time) __asm__("FUN_085521a0");
    int setPauseTime(unsigned short time) __asm__("FUN_085521f8");
};

class CMOSTWavePlay : public CMOSTProperty {
public:
    unsigned action() __asm__("FUN_085523f8");
};

class CMOSTWaveSynthesizer : public CMOSTProperty {
public:
    int setWaveForm(int form) __asm__("FUN_08552730");
    int setSamplerate(int rate) __asm__("FUN_0855278c");
    int setFrequency(unsigned short frequency) __asm__("FUN_085527e8");
};

class CGWavePlayerState {
public:
    int id() __asm__("FUN_0904ea10");
};

class CGWavePlayerPlayStates {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void processWavePlay(SMOSTMessage *msg);
    virtual void v8();
    virtual void v9();
    virtual void processWaveSetUp(SMOSTMessage *msg);
    virtual void processWaveSynthesizer(SMOSTMessage *msg);
};

class CGWavePlayerStateMachine {
public:
    CGWavePlayerState *current() __asm__("FUN_0904e9ac");
    CGWavePlayerPlayStates *playState() __asm__("FUN_08551764");

private:
    char m_pad0[20];
};

struct SWaveSetUp {
    void *m_vptr;
    unsigned char index;
    unsigned short repeatCount;
    unsigned short pulsTime;
    unsigned short pauseTime;
};

class CHBGWavePlayer;

class CGWavePlayerDevImpl {
public:
    void processEvent(SMOSTMessage *msg) __asm__("FUN_085472a8");
    void processSynDataInfo(SMOSTMessage *msg) __asm__("FUN_08546e08");
    void processSrcRouting(SMOSTMessage *msg) __asm__("FUN_08546ea8");
    void processSrcActivity(SMOSTMessage *msg) __asm__("FUN_08546f48");
    void processWaveSetUp(SMOSTMessage *msg) __asm__("FUN_08546d34");
    void processWavePlay(SMOSTMessage *msg) __asm__("FUN_08547178");
    void processWaveSynthesize(SMOSTMessage *msg) __asm__("FUN_08546c60");
    void processWaveReAction(SMOSTMessage *msg) __asm__("FUN_08547480");
    void sendMOSTPlayState(int state) __asm__("FUN_085470f8");

private:
    char m_pad0[0x128];
    CMOSTSrcActivity *m_srcActivity;
    CMOSTProperty *m_srcRouting;
    CMOSTProperty *m_synDataInfo;
    CMOSTWaveSetUp *m_waveSetUp;
    CMOSTWavePlay *m_wavePlay;
    CMOSTWaveSynthesizer *m_waveSynthesizer;
    char m_pad140[4];
    int m_pendingReceiver;
    CHBGWavePlayer *m_player;
    char m_pad14c[0x210 - 0x14c];
    CGWavePlayerStateMachine m_stateMachine;
    int m_playAction;
    char m_pad228[8];
    int m_230;
    char m_pad234[4];
    unsigned char m_instanceId;
};

#endif
