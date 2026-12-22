#ifndef CGWAVEPLAYERDEVIMPL_H
#define CGWAVEPLAYERDEVIMPL_H

#pragma interface

#include "CHBGWavePlayer.h"
#include "CWaveSetUp.h"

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

    const int &opType() const { return header.opType; }
    const unsigned short &funcId() const { return header.funcId; }
    const int &sender() const { return header.sender; }
};

class CMOSTProperty {
public:
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16();
    virtual int sendStatus(int receiver, int enable);
    void setOpType(int opType) __asm__("FUN_08099b74");
    void setErrorInfo(int info) __asm__("FUN_08099b90");
    void setReceiver(int receiver) __asm__("FUN_08099c64");
    int send() __asm__("FUN_08099b1a");
    int sendAs(int opType) __asm__("FUN_080ac1f0");
    int notify(int opType) __asm__("FUN_08c6fba4");
};

class CMOSTSrcActivity : public CMOSTProperty {
public:
    int activity() __asm__("FUN_08551a88");
    int setAvailable(int available) __asm__("FUN_08551aa4");
    int setActivity(unsigned char activity) __asm__("FUN_08551afc");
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
    int setAction(unsigned char action) __asm__("FUN_08552414");
};

class CMOSTWaveSynthesizer : public CMOSTProperty {
public:
    int getWaveForm() __asm__("FUN_085526dc");
    int getSamplerate() __asm__("FUN_085526f8");
    unsigned short getFrequency() __asm__("FUN_08552714");
    int setWaveForm(int form) __asm__("FUN_08552730");
    int setSamplerate(int rate) __asm__("FUN_0855278c");
    int setFrequency(unsigned short frequency) __asm__("FUN_085527e8");
};

class CGWavePlayerDevImpl;

class CGWavePlayerState {
public:
    int id() __asm__("FUN_0904ea10");
    virtual void entry(CGWavePlayerState *previous);
    virtual CGWavePlayerState *transitTo(int state);
    virtual void exit();

protected:
    int m_id;
    CGWavePlayerDevImpl *m_player;
};

class CGWavePlayerPlayStates : public CGWavePlayerState {
public:
    virtual void v3();
    virtual void v4();
    virtual void processWavePlayFinish(int reason);
    virtual void v6();
    virtual void processWavePlay(SMOSTMessage *msg);
    virtual void v8();
    virtual void v9();
    virtual void processWaveSetUp(SMOSTMessage *msg);
    virtual void processWaveSynthesizer(SMOSTMessage *msg);
    virtual void sendMOSTState();

protected:
    CMOSTWavePlay *wavePlay() __asm__("FUN_08551490");
    CMOSTSrcActivity *srcActivity() __asm__("FUN_085515cc");
};

class CGWavePlayerStateMachine {
public:
    CGWavePlayerState *current() __asm__("FUN_0904e9ac");
    CGWavePlayerPlayStates *playState() __asm__("FUN_08551764");
    int transitTo(int state) __asm__("FUN_08551700");
    virtual CGWavePlayerState *state();

private:
    CGWavePlayerState *m_current;
    char m_pad8[8];
};

struct SReceiverList {
    int count() const { return m_count; }
    int &at(int index) __asm__("FUN_08073230");
    void remove(const int &receiver) __asm__("FUN_08080bb8");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CGWavePlayerDevImpl {
public:
    void processEvent(SMOSTMessage *msg) __asm__("FUN_085472a8");
    void processSynDataInfo(SMOSTMessage *msg) __asm__("FUN_08546e08");
    void processSrcRouting(SMOSTMessage *msg) __asm__("FUN_08546ea8");
    void processSrcActivity(SMOSTMessage *msg) __asm__("FUN_08546f48");
    void processWaveSetUp(SMOSTMessage *msg) __asm__("FUN_08546d34");
    void processWaveSetUpCurrent(SMOSTMessage *msg) __asm__("FUN_08547b44");
    void processWaveSetUpNext(SMOSTMessage *msg) __asm__("FUN_085478a0");
    void processWavePlay(SMOSTMessage *msg) __asm__("FUN_08547178");
    void processWavePlayStarted() __asm__("FUN_08549010");
    void processWaveSynthesize(SMOSTMessage *msg) __asm__("FUN_08546c60");
    void processWaveSynthesizerCurrent(SMOSTMessage *msg) __asm__("FUN_0854824c");
    void processWaveSynthesizerNext(SMOSTMessage *msg) __asm__("FUN_085483b8");
    void processWaveReAction(SMOSTMessage *msg) __asm__("FUN_08547480");
    void applyNextSetUp() __asm__("FUN_08547f60");
    bool deallocate() __asm__("FUN_0854811c");
    void sendMOSTPlayState(int state) __asm__("FUN_08548e58");
    void sendMOSTPlayError(int error) __asm__("FUN_085470f8");
    void sendMOSTSetUp(const CWaveSetUp &setUp) __asm__("FUN_0854775c");
    void sendMOSTWaveSynthSetUp(const CWaveSynthesizer &synthesizer) __asm__("FUN_08547dbc");

    int transitTo(int state) __asm__("FUN_085475a4");
    CGWavePlayerState *getState(int state) __asm__("FUN_08549320");
    const char *stateName(int state) __asm__("FUN_08547648");
    void addReceiver(int receiver) __asm__("FUN_08548a60");
    void processWavePlayFinish(int reason) __asm__("FUN_0854a178");
    bool triggerSendPlayToHW() __asm__("FUN_0854a4e4");
    int savePlayState() __asm__("FUN_085475c0");
    void restorePlayState() __asm__("FUN_085475dc");

private:
    void stopPlay() __asm__("FUN_08548078");
    CWaveSynthesizer requestedSynthesizer() __asm__("FUN_085481b0");
    void setNextState(int state)
    {
        if (m_nextState != state)
            m_nextState = state;
    }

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
    char m_pad14c[0x174 - 0x14c];
    CWaveSetUp m_setUp;
    CWaveSetUp m_nextSetUp;
    CWaveSynthesizer m_synthesizer;
    CWaveSynthesizer m_nextSynthesizer;
    char m_pad1ac[0x1e8 - 0x1ac];
    SReceiverList m_receivers;
    char m_pad1f8[0x210 - 0x1f8];
    CGWavePlayerStateMachine m_stateMachine;
    int m_nextState;
    int m_requestedState;
    char m_pad228[8];
    int m_allocated;
    char m_pad234[4];
    unsigned char m_instanceId;
};

#endif
