/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN13CTunerFSMBaseC2Ev=0x0808581c _ZN17CTunerFSMTriggersC2Ev=0x08351da0 _ZN14CTunerFSMTimerC1EP13CTunerFSMBase=0x08094968 _ZN13STunerStationC1Ev=0x08445f9c _ZTV18CTunerExclusiveFSM=0x09491554 _ZN18CTunerExclusiveFSMC1EP22CTunerExclusiveHandler=0x08351dc4 */
#pragma interface

class CTunerExclusiveHandler;

class CTunerFSMBase {
public:
    CTunerFSMBase();
    virtual void enter();
    virtual void exit();
    virtual void trigger();
    virtual void timeout();

private:
    int m_4[3];
};

class CTunerFSMTriggers {
public:
    CTunerFSMTriggers();
    virtual void onEvent();
    void resetInitial() __asm__("FUN_08351b24");

private:
    int m_4[3];
};

class CTunerFSMTimer {
public:
    CTunerFSMTimer(CTunerFSMBase *owner);

private:
    int m_0[4];
};

struct STunerStation {
    STunerStation();

    int m_frequency;
    unsigned short m_programId;
};

class CTunerExclusiveFSM : public CTunerFSMBase, public CTunerFSMTriggers {
public:
    CTunerExclusiveFSM(CTunerExclusiveHandler *handler);
    virtual void enter();

private:
    enum EState { STATE_INITIAL = 1, STATE_READY = 3, STATE_IDLE = 4, STATE_NONE = 17 };
    enum { STATE_COUNT = 18, DEFAULT_TIMEOUT = 500 };

    CTunerExclusiveHandler *m_handler;
    EState m_history[STATE_COUNT];
    EState m_state;
    int m_busy;
    CTunerFSMTimer m_timer;
    int m_timeout;
    int m_waveband;
    STunerStation m_switchStation;
    STunerStation m_tunedStation;
    STunerStation m_station;
    int m_stationListPending;
};

CTunerExclusiveFSM::CTunerExclusiveFSM(CTunerExclusiveHandler *handler)
    : m_handler(handler), m_state(STATE_NONE), m_busy(0), m_timer(this), m_timeout(DEFAULT_TIMEOUT)
{
    m_stationListPending = 0;
    m_history[0] = STATE_INITIAL;
    m_history[1] = STATE_NONE;
    m_history[2] = STATE_READY;
    m_history[3] = STATE_IDLE;
    m_history[4] = STATE_NONE;
    m_history[5] = STATE_NONE;
    m_history[6] = STATE_NONE;
    m_history[7] = STATE_NONE;
    m_history[8] = STATE_NONE;
    m_history[9] = STATE_NONE;
    m_history[10] = STATE_NONE;
    m_history[11] = STATE_NONE;
    m_history[12] = STATE_NONE;
    m_history[13] = STATE_NONE;
    m_history[14] = STATE_NONE;
    m_history[15] = STATE_NONE;
    m_history[16] = STATE_NONE;
    m_history[17] = STATE_NONE;
    resetInitial();
}
