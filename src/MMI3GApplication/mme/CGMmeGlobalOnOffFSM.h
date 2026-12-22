#ifndef CGMMEGLOBALONOFFFSM_H
#define CGMMEGLOBALONOFFFSM_H

#pragma interface

class CGMmeGlobalOnOffActions {
public:
    CGMmeGlobalOnOffActions();
    virtual ~CGMmeGlobalOnOffActions();
    virtual void restart();
    virtual void shutdownAndRestart(const int &isRestart);
    virtual void enterNotConnected();
    virtual void leaveNotConnected();
    virtual void resetReadyState();
    virtual void enterInitializing();
    virtual void enterOperational();
    virtual void enterDead();
    virtual void enterShutdown();
    virtual void enterOff();
    virtual void enterDatabaseError();
    virtual void enterReadyForRestart();
    virtual void enterDisconnect();

private:
    int m_4;
};

class CHBStateMachine {
public:
    CHBStateMachine();
    virtual ~CHBStateMachine();

private:
    int m_4[3];
};

class CGMmeGlobalOnOffFSM : public CHBStateMachine {
public:
    enum ERestartMode {
        SHUTDOWN = 1,
        RESTART_WORKER = 2,
        RESTART = 3,
        RECONNECT = 4,
        INITIALIZE = 5
    };

    CGMmeGlobalOnOffFSM(CGMmeGlobalOnOffActions *actions);
    virtual ~CGMmeGlobalOnOffFSM();
    const int &restartMode() const { return m_restartMode; }
    void setRestartMode(const int &mode) { m_restartMode = mode; }
    void initialize() __asm__("FUN_083d4964");
    void start()
    {
        initialize();
        m_restartMode = INITIALIZE;
    }
    void reanimate() __asm__("FUN_083d4e18");
    void apiTimeoutOnMME(const int &newState) __asm__("FUN_083d4f7c");
    void dmsInitialized(const int &isInitialized) __asm__("FUN_083d50a4");
    void shutdownComplete() __asm__("FUN_083d51fc");
    void databaseRestarted(int isLimited) __asm__("FUN_083d5a28");
    void eventWorkerConnected() __asm__("FUN_083d5654");
    void eventWorkerConnectionLost() __asm__("FUN_083d577c");

private:
    enum { UNDEFINED = 10, HISTORY_SIZE = 10 };

    void subscribe() __asm__("FUN_083d47fc");

    CGMmeGlobalOnOffActions *m_actions;
    int m_isInitial;
    int m_history[HISTORY_SIZE];
    int m_state;
    int m_isRunning;

    int m_restartMode;
    int m_76;
};

#endif
