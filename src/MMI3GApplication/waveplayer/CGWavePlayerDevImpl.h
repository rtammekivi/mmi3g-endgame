#ifndef CGWAVEPLAYERDEVIMPL_H
#define CGWAVEPLAYERDEVIMPL_H

#pragma interface

#include "CHBGWavePlayer.h"
#include "CWaveSetUp.h"
#include "CHBString.h"

enum { OP_SET = 0, OP_GET = 1, OP_SETGET = 2, OP_STARTRESULT = 8 };
enum { STATE_HW_ERROR = 20 };

class CGWavePlayerService;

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

class CMOSTByteList {
public:
    void append(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    int m_0[5];
};

class CMOSTPayload {
public:
    CMOSTPayload();
    ~CMOSTPayload();

    int m_0;
    CMOSTByteList m_bytes;
};

class CMOSTProperty {
public:
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16();
    virtual int sendStatus(int receiver, int enable);
    void addObserver(CGWavePlayerService *observer) __asm__("FUN_08099e90");
    void removeObserver(CGWavePlayerService *observer) __asm__("FUN_0809a75c");
    void setOpType(int opType) __asm__("FUN_08099b74");
    void setErrorInfo(int info) __asm__("FUN_08099b90");
    void setReceiver(int receiver) __asm__("FUN_08099c64");
    void setPayload(const CMOSTPayload &payload) __asm__("FUN_08099bc4");
    int send() __asm__("FUN_08099b1a");
    int sendAs(int opType) __asm__("FUN_080ac1f0");
    int notify(int opType) __asm__("FUN_08c6fba4");
};

class CMOSTSynDataInfo : public CMOSTProperty {
public:
    int setFirst(unsigned value) __asm__("FUN_08551d68");
    int setSecond(unsigned value) __asm__("FUN_08551d10");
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
    unsigned short getRepeatCount() __asm__("FUN_0855209c");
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
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    int id() __asm__("FUN_0904ea10");
    virtual void entry(CGWavePlayerState *previous);
    virtual CGWavePlayerState *transitTo(int state);
    virtual void exit();

protected:
    int m_id;
};

class CGWavePlayerErrorState : public CGWavePlayerState {
public:
    CGWavePlayerErrorState();
    virtual void entry(CGWavePlayerState *previous);
};

class CGWavePlayerPlayStates : public CGWavePlayerState {
public:
    virtual void v3();
    virtual void v4();
    virtual void processWavePlayFinish(int reason);
    virtual void v6();
    virtual void processWavePlay(SMOSTMessage *msg);
    virtual void processHWStopped(SMOSTMessage *msg);
    virtual void processHWStarted(SMOSTMessage *msg);
    virtual void processWaveSetUp(SMOSTMessage *msg);
    virtual void processWaveSynthesizer(SMOSTMessage *msg);
    virtual void sendMOSTState();

protected:
    CMOSTWavePlay *wavePlay() __asm__("FUN_08551490");
    CMOSTSrcActivity *srcActivity() __asm__("FUN_085515cc");
    CGWavePlayerDevImpl *m_player;
};

class CGWavePlayerStateMachine {
public:
    CGWavePlayerStateMachine(CGWavePlayerState *state);
    CGWavePlayerStateMachine &operator=(const CGWavePlayerStateMachine &other) __asm__("FUN_085516e0");
    CGWavePlayerState *current() __asm__("FUN_0904e9ac");
    CGWavePlayerPlayStates *playState() __asm__("FUN_08551764");
    int transitTo(int state) __asm__("FUN_08551700");
    virtual CGWavePlayerState *state();

private:
    CGWavePlayerState *m_current;
    char m_pad8[8];
};

struct SReceiverList {
    SReceiverList();
    ~SReceiverList();
    int count() const { return m_count; }
    int &at(int index) __asm__("FUN_08073230");
    void remove(const int &receiver) __asm__("FUN_08080bb8");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CWavePlayRunnable {
public:
    virtual void run();

private:
    int m_4[7];
};

class CWavePlayJob {
public:
    CWavePlayJob(CHBGWavePlayer *player);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    virtual void v0();

    CWavePlayRunnable m_runnable;

private:
    CHBGWavePlayer *m_player;
};

class CWaveThreadPool {
public:
    CWaveThreadPool(const char *name, int flags);
    ~CWaveThreadPool();
    void stop() __asm__("FUN_08c779f8");
    int join() __asm__("FUN_08c7795c");
    SWaveThreadId start(CWavePlayRunnable &job) __asm__("FUN_08305dac");
    SWaveThreadId start(CWavePlayJob &job) __asm__("FUN_08305dac");

private:
    int m_0[10];
};

struct SWaveJobIndex {
    SWaveJobIndex &operator=(const SWaveJobIndex &other) __asm__("FUN_0854a054");

    SWaveThreadId m_threadId;
    unsigned char m_index;
};

class CWaveJobIndexMap {
public:
    CWaveJobIndexMap();
    ~CWaveJobIndexMap();
    int insert(CWavePlayRunnable &job, const unsigned char &index) __asm__("FUN_0854a4a8");

private:
    int m_0[8];
};

class CGWavePlayerStateMap {
public:
    CGWavePlayerStateMap(int capacity);
    ~CGWavePlayerStateMap();
    int count() const { return m_count; }
    void clear() __asm__("FUN_0854a018");
    int find(const int &id) const __asm__("FUN_085492dc");
    CGWavePlayerState *&at(int index) __asm__("FUN_085489a0");
    int insert(const int &id, CGWavePlayerState *const &state) __asm__("FUN_0854964c");

private:
    int m_count;
    int m_4[6];
};

class CMOSTEventHandler {
public:
    CMOSTEventHandler();
    virtual void onEvent();

private:
    int m_4[3];
};

class CMOSTEventQueue {
public:
    CMOSTEventQueue(int size);
    void setOwner(CGWavePlayerDevImpl *owner) __asm__("FUN_0854b2a8");

private:
    int m_0[57];
};

class CFunctionIdList {
public:
    CFunctionIdList(int capacity);
    void append(const unsigned short &functionId) __asm__("FUN_08064768");

private:
    int m_0[4];
};

class CGWavePlayerService : public CMOSTEventHandler {
public:
    CGWavePlayerService(CGWavePlayerDevImpl *owner, int queueSize);
    ~CGWavePlayerService();
    virtual void onEvent();

private:
    CGWavePlayerDevImpl *m_owner;
    CMOSTEventQueue m_queue;
    CFunctionIdList m_functionIds;
};

class CGWavePlayerFBlock {
public:
    unsigned short address() const { return m_id << 8 | m_instance; }
    void release(CGWavePlayerService *service) __asm__("FUN_0808fecc");
    CMOSTProperty *fblockIds() { return property(632); }
    CMOSTProperty *notification() { return property(1104); }
    CMOSTProperty *notificationCheck() { return property(1484); }
    CMOSTProperty *deviceStatus() { return property(1888); }
    CMOSTProperty *functionIds() { return property(2360); }
    CMOSTSrcActivity *srcActivity() { return (CMOSTSrcActivity *)property(5060); }
    CMOSTProperty *srcRouting() { return property(5464); }
    CMOSTSynDataInfo *synDataInfo() { return (CMOSTSynDataInfo *)property(5828); }
    CMOSTWaveSetUp *waveSetUp() { return (CMOSTWaveSetUp *)property(6208); }
    CMOSTWavePlay *wavePlay() { return (CMOSTWavePlay *)property(6684); }
    CMOSTWaveSynthesizer *waveSynthesizer() { return (CMOSTWaveSynthesizer *)property(7008); }

private:
    int m_0;
    unsigned char m_id;
    unsigned char m_instance;

    CMOSTProperty *property(int offset) { return (CMOSTProperty *)((char *)this + offset); }
};

class CGWavePlayerTimer {
public:
    CGWavePlayerTimer(CGWavePlayerDevImpl *owner);
    ~CGWavePlayerTimer();

private:
    int m_0[5];
};

class MOSTHeader {
public:
    MOSTHeader();
    MOSTHeader(int transport, int fblock, int functionId, unsigned char opType, unsigned short length);
    ~MOSTHeader();
    MOSTHeader &operator=(const MOSTHeader &other) __asm__("FUN_0808d22c");

private:
    int m_0[3];
};

class CMOSTStream {
public:
    CMOSTStream();
    ~CMOSTStream();
    CMOSTStream &operator=(const CMOSTStream &other) __asm__("FUN_0807d6b4");
    unsigned size() const { return m_size; }

private:
    int m_0[4];
    unsigned m_size;
    int m_14;
};

class CMOSTByteItem {
public:
    CMOSTByteItem(int value);
    ~CMOSTByteItem();
    int writeTo(CMOSTStream *stream) __asm__("FUN_0809d9d8");

private:
    int m_0[6];
};

class CMOSTWaveAction : public CMOSTByteItem {
public:
    CMOSTWaveAction(int action) : CMOSTByteItem(action) {}
};

class CMOSTRequestEvent;

class CMOSTRequest {
public:
    CMOSTRequest(int transport, unsigned short fblock, unsigned short functionId, int receiver, int mask, int timeout);
    ~CMOSTRequest();
    CMOSTRequestEvent *createEvent() __asm__("FUN_0808f764");

private:
    int m_0[9];
};

class CMOSTStopMessage {
public:
    CMOSTStopMessage();
    ~CMOSTStopMessage();

    MOSTHeader m_header;
    CMOSTStream m_data;
    int m_retries;
    int m_priority;
};

class CGWaveStopMessage : public CMOSTStopMessage {
public:
    CGWaveStopMessage() : m_event(0) {}
    ~CGWaveStopMessage() {}
    void clear()
    {
        if (m_event)
            m_event = 0;
    }

    CMOSTRequestEvent *m_event;
};

class CGWavePlayerDevImpl {
public:
    CGWavePlayerDevImpl(int instanceId, CHBWaveConfig &config);
    virtual ~CGWavePlayerDevImpl();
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
    bool initMOSTChStates() __asm__("FUN_0854991c");
    bool initHWStates() __asm__("FUN_08549a2c");
    bool initPlayStates() __asm__("FUN_08549b40");
    bool initAllocateStates() __asm__("FUN_08549688");
    void addReceiver(int receiver) __asm__("FUN_08548a60");
    void processWavePlayFinish(int reason) __asm__("FUN_0854a178");
    void processHWEvent(SMOSTMessage *msg) __asm__("FUN_0854a5f0");
    bool triggerSendPlayToHW() __asm__("FUN_0854a4e4");
    int savePlayState() __asm__("FUN_085475c0");
    void restorePlayState() __asm__("FUN_085475dc");

private:
    void setReplyReceiver(const SMOSTMessage *msg)
    {
        const SMOSTHeader &header = msg->header;
        if (header.opType == OP_SETGET)
            m_waveSetUp->setReceiver(header.sender);
    }
    CGWavePlayerDevImpl *self() __asm__("FUN_08546b3e") __attribute__((const));
    CHBGWavePlayer *createPlayer() __asm__("FUN_08546c20");
    int initStates() __asm__("FUN_08549e80");
    void buildMOSTStopMsg() __asm__("FUN_085490b4");
    void stopPlay() __asm__("FUN_08548078");
    CWaveSynthesizer requestedSynthesizer() __asm__("FUN_085481b0");
    void setNextState(int state)
    {
        if (m_nextState != state)
            m_nextState = state;
    }

    CGWavePlayerService m_service;
    CGWavePlayerFBlock *m_fblock;
    CHBWaveConfig *m_config;
    CGWavePlayerTimer m_timer;
    CMOSTSrcActivity *m_srcActivity;
    CMOSTProperty *m_srcRouting;
    CMOSTSynDataInfo *m_synDataInfo;
    CMOSTWaveSetUp *m_waveSetUp;
    CMOSTWavePlay *m_wavePlay;
    CMOSTWaveSynthesizer *m_waveSynthesizer;
    CHBString m_name;
    int m_pendingReceiver;
    CHBGWavePlayer *m_player;
    CWaveThreadPool m_threadPool;
    CWaveSetUp m_setUp;
    CWaveSetUp m_nextSetUp;
    CWaveSynthesizer m_synthesizer;
    CWaveSynthesizer m_nextSynthesizer;
    CWaveJobIndexMap m_jobIndices;
    CGWavePlayerStateMap m_states;
    SReceiverList m_receivers;
    SReceiverList m_listeners;
    CGWavePlayerErrorState m_errorState;
    CGWavePlayerStateMachine m_stateMachine;
    int m_nextState;
    int m_requestedState;
    int m_playState;
    int m_enabled;
    int m_allocated;
    int m_retries;
    unsigned char m_instanceId;
    CGWaveStopMessage m_stopMessage;
};

#endif
