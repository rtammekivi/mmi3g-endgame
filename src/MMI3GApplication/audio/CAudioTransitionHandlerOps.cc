/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceTransition __asm__("d_09cd95e4");
extern const char msgHigherPrio[] __asm__("s_094e3aa8");
extern const char msgInvalidCross[] __asm__("s_094e3b04");
extern const char msgIgnoreDelay[] __asm__("s_094e3b58");
extern const char msgGetCurrent[] __asm__("s_094e3ba8");
extern const char msgFoundOnVector[] __asm__("s_094e3bdc");
extern const char msgNotOnVector[] __asm__("s_094e3c2c");
extern const char msgActionChanged[] __asm__("s_094e3c78");
extern const char msgStartNew[] __asm__("s_094e423c");
extern const char msgMixerBusy[] __asm__("s_094e4268");
extern const char msgCheckAction[] __asm__("s_094e42b0");
extern const char msgAllJobsDone[] __asm__("s_094e42f0");
extern const char msgNoAmplifier[] __asm__("s_094e4338");
extern const char msgTriggerReceived[] __asm__("s_094e4374");
extern const char msgTriggerStart[] __asm__("s_094e43a8");
extern const char msgTriggerWaiting[] __asm__("s_094e43e0");
extern const char msgTriggerNothing[] __asm__("s_094e443c");
extern const char msgCalculateNewState[] __asm__("s_094e417c");
extern const char msgBlackSourceFound[] __asm__("s_094e41a8");
extern const char msgNoValidCrossAction[] __asm__("s_094e41f0");

const char *connectionName(const int &connection) __asm__("FUN_0837627c");
void traceNotice(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

class CAudioVector {
public:
    unsigned char size() __asm__("FUN_0837dbfc");
    int at(const unsigned char &index) __asm__("FUN_0837e378");
    int action(const int &conn) __asm__("FUN_0837dc70");
    void setAction(const int &conn, const int &action) __asm__("FUN_0837dc48");
    int ampAvailable() __asm__("FUN_0837dbec");
    int sameTransition(const int &a, const int &b) __asm__("FUN_0837ddcc");
    void StatusStart(const int &conn) __asm__("FUN_0837e840");
    int connection(const unsigned char &index) __asm__("FUN_0837e258");
    unsigned char connectionCount() __asm__("FUN_0837dc0e");
};

class CAudioTransitions {
public:
    char *at(int index) __asm__("FUN_0835cd80");
    int m_count;
    int m_4[3];
};

class CAudioTable {
public:
    void getSinkNumbers(int conn, CAudioTransitions &sinks) __asm__("FUN_0837d794");
    int isMuted(unsigned index) __asm__("FUN_0837d5a8");
    int getCrossAction(int other, int conn) __asm__("FUN_0837d044");
    int isBlackSource(unsigned index) __asm__("FUN_0837d37c");
};

struct CMixerEntry {
    int m_resource;
    int m_state;
    int m_volume;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_active;
    int m_32;
};

class CAudioMixer {
public:
    CMixerEntry m_entries[12];
    int isMixerBusy() __asm__("FUN_08379e84");
    int startMixer(const int &mode) __asm__("FUN_0837ccd4");
    int needsUpdate(const int &conn) __asm__("FUN_08379694");
};

class CAudioTransitionHandler {
public:
    int calculateSourceAction(const int &pos, const int &conn) __asm__("FUN_08386934");
    int getCurrentSourceAction(const int &conn) __asm__("FUN_08386a74");
    void calculate() __asm__("FUN_08387470");
    void startNewTransition() __asm__("FUN_083874ac");
    void TriggerMixer() __asm__("FUN_08387564");
    void calculateNewState() __asm__("FUN_083872a4");
    void setSourceStop(const int &conn) __asm__("FUN_083868d4");
    void setConnection(const int &conn) __asm__("FUN_08386c94");
    void setSourceDelayed(const int &conn) __asm__("FUN_08386f28");
    void setSourceActive(const int &conn) __asm__("FUN_083870a8");

private:
    int m_0;
    int m_4;
    CAudioTransitions m_sinks;
    CAudioVector *m_vector;
    CAudioTable *m_table;
    CAudioMixer *m_mixer;
};

int CAudioTransitionHandler::calculateSourceAction(const int &pos, const int &conn)
{
    int result = 1;
    int stopped = 0;
    int k = 0;
    CHBTrace t(&traceTransition);
    int other = -1;
    for (; k < pos; k++) {
        other = m_vector->at(k);
        if (other == 21 && m_vector->action(other) == 1 && m_table->isMuted(conn))
            stopped = 1;
        int cross;
        if (m_vector->action(other) == 2) {
            if (t.isEnabled(32))
                traceNotice(&t, msgHigherPrio, connectionName(other));
            cross = 1;
        } else
            cross = m_table->getCrossAction(other, conn);
        switch (cross) {
        case 1:
            break;
        case 3:
            if (result == 1)
                result = 3;
            break;
        case 2:
            result = 2;
            break;
        default:
            result = 2;
            t.error(msgInvalidCross);
            break;
        }
    }
    if (stopped)
        if (result == 3) {
            t.info(msgIgnoreDelay);
            result = 1;
        }
    return result;
}

int CAudioTransitionHandler::getCurrentSourceAction(const int &conn)
{
    CHBTrace t(&traceTransition);
    if (t.isEnabled(64))
        t.debug(msgGetCurrent, connectionName(conn));
    int n = m_vector->size();
    int action = 2;
    int i = 0;
    for (; i < n; i++) {
        if (conn == m_vector->at(i)) {
            t.info(msgFoundOnVector, i);
            action = calculateSourceAction(i, conn);
            break;
        }
        t.info(msgNotOnVector, i);
    }
    if (action != m_vector->action(conn)) {
        t.warning(msgActionChanged);
        m_vector->setAction(conn, action);
    }
    return action;
}

void CAudioTransitionHandler::startNewTransition()
{
    CHBTrace t(&traceTransition);
    t.info(msgStartNew);
    if (m_mixer->isMixerBusy() == 1) {
        m_4 = 1;
        t.info(msgMixerBusy);
    } else {
        m_4 = 0;
        t.info(msgCheckAction);
        calculate();
        if (m_vector->ampAvailable() == 1) {
            if (m_mixer->startMixer(m_0) != 1)
                t.info(msgAllJobsDone);
        } else
            t.warning(msgNoAmplifier);
    }
}

void CAudioTransitionHandler::TriggerMixer()
{
    CHBTrace t(&traceTransition);
    t.info(msgTriggerReceived);
    t.info(msgTriggerStart);
    if (m_mixer->startMixer(m_0) == 0) {
        if (m_4 == 1) {
            t.info(msgTriggerWaiting);
            startNewTransition();
        } else
            t.info(msgTriggerNothing);
    }
}

void CAudioTransitionHandler::calculateNewState()
{
    CHBTrace t(&traceTransition);
    t.info(msgCalculateNewState);
    int n = m_vector->size();
    int conn = -1;
    int action = 1;
    m_0 = -1;
    for (signed char k = 0; k < 12; k++) {
        conn = m_mixer->m_entries[k].m_resource;
        if (m_mixer->needsUpdate(conn) == 1)
            m_vector->setAction(conn, 1);
    }
    for (int i = 0; i < n; i++) {
        conn = m_vector->at(i);
        if (i == 0)
            m_0 = conn;
        action = calculateSourceAction(i, conn);
        m_vector->setAction(conn, action);
        switch (action) {
        case 1:
            if (m_table->isBlackSource(conn) == 1) {
                m_vector->setAction(conn, 1);
                m_vector->StatusStart(conn);
                t.info(msgBlackSourceFound);
            } else {
                setSourceActive(conn);
            }
            break;
        case 3:
            setSourceDelayed(conn);
            break;
        case 2:
            setSourceStop(conn);
            break;
        default:
            t.error(msgNoValidCrossAction);
        }
    }
    for (int j = 0; j < m_vector->connectionCount(); j++)
        setConnection(m_vector->connection(j));
}
