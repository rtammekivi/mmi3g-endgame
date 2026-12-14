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

extern const char msgSetConnection[] __asm__("s_094e3d2c");
extern const char msgSourceHas[] __asm__("s_094e3d5c");
extern const char msgFoundSink[] __asm__("s_094e3d98");
extern const char msgSinkActive[] __asm__("s_094e3dd8");
extern const char msgFoundConnection[] __asm__("s_094e3e1c");
extern const char msgFoundFree[] __asm__("s_094e3e68");
extern const char msgChannelActive[] __asm__("s_094e3ebc");
extern const char msgNoFreeChannel[] __asm__("s_094e3f04");

extern const char msgSetSourceDelayed[] __asm__("s_094e3f44");
extern const char msgDelayedFound[] __asm__("s_094e3f74");
extern const char msgDelayedNoFree[] __asm__("s_094e3fb8");

extern const char msgSetSourceActive[] __asm__("s_094e3ff8");
extern const char msgActiveSource[] __asm__("s_094e4028");
extern const char msgActiveSinkUsed[] __asm__("s_094e4068");
extern const char msgActiveFound[] __asm__("s_094e40b8");
extern const char msgActiveChanged[] __asm__("s_094e40f8");
extern const char msgActiveNoFree[] __asm__("s_094e413c");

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

void CAudioTransitionHandler::setConnection(const int &conn)
{
    CHBTrace t(&traceTransition);
    if (t.isEnabled(64))
        t.debug(msgSetConnection, connectionName(conn));
    m_table->getSinkNumbers(conn, m_sinks);
    int found = 0;
    if (m_sinks.m_count > 0) {
        for (signed char i = 0; i < 8; i++) {
            int same = m_vector->sameTransition(m_mixer->m_entries[i].m_resource, conn);
            if (same == 1) {
                if (m_mixer->m_entries[i].m_12 == -1) {
                    m_mixer->m_entries[i].m_12 = conn;
                    m_mixer->m_entries[i].m_24 = same;
                    m_mixer->m_entries[i].m_16 = 0;
                    t.info(msgSourceHas, i + 1);
                }
                found = 1;
                break;
            }
        }
        if (!found)
        for (signed char j = 0; j < m_sinks.m_count; j++) {
            signed char sink = *m_sinks.at(j);
            if (m_mixer->m_entries[sink - 1].m_resource == -1) {
                if (m_mixer->m_entries[sink - 1].m_16 != 1) {
                    m_mixer->m_entries[sink - 1].m_12 = conn;
                    m_mixer->m_entries[sink - 1].m_16 = 0;
                    if (t.isEnabled(64))
                        t.debug(msgFoundSink, sink, connectionName(conn));
                    found = 1;
                    break;
                } else {
                    if (t.isEnabled(64))
                        t.debug(msgSinkActive, sink, connectionName(m_mixer->m_entries[sink - 1].m_12));
                }
            }
        }
    } else {
        for (signed char i = 8; i < 12; i++) {
            if (conn == m_mixer->m_entries[i].m_resource) {
                m_mixer->m_entries[i].m_12 = conn;
                m_mixer->m_entries[i].m_16 = 4;
                m_vector->setAction(conn, 4);
                if (t.isEnabled(64))
                    t.debug(msgFoundConnection, connectionName(conn), i + 1);
                found = 1;
                break;
            }
        }
        if (!found)
        for (signed char k = 8; k < 12; k++) {
            if (m_mixer->m_entries[k].m_resource == -1) {
                if (m_mixer->m_entries[k].m_16 != 4) {
                    m_mixer->m_entries[k].m_12 = conn;
                    m_mixer->m_entries[k].m_16 = 4;
                    m_vector->setAction(conn, 4);
                    if (t.isEnabled(64))
                        t.debug(msgFoundFree, k + 1, connectionName(conn));
                    found = 1;
                    break;
                } else {
                    if (t.isEnabled(64))
                        t.debug(msgChannelActive, k + 1, connectionName(m_mixer->m_entries[k].m_12));
                }
            }
        }
    }
    if (!found) {
        m_4 = 1;
        t.warning(msgNoFreeChannel);
    }
}

void CAudioTransitionHandler::setSourceDelayed(const int &conn)
{
    CHBTrace t(&traceTransition);
    if (t.isEnabled(64))
        t.debug(msgSetSourceDelayed, connectionName(conn));
    m_table->getSinkNumbers(conn, m_sinks);
    int found = 0;
    for (signed char j = 0; j < m_sinks.m_count; j++) {
        signed char sink = *m_sinks.at(j);
        if (m_vector->sameTransition(m_mixer->m_entries[sink - 1].m_resource, conn) == 1
            || m_vector->sameTransition(m_mixer->m_entries[sink - 1].m_12, conn) == 1) {
            if (m_mixer->m_entries[sink - 1].m_12 == -1) {
                m_mixer->m_entries[sink - 1].m_12 = conn;
                m_mixer->m_entries[sink - 1].m_24 = 1;
                m_mixer->m_entries[sink - 1].m_16 = 3;
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        CAudioTransitions &sinks = m_sinks;
        for (signed char k = 0; k < m_sinks.m_count; k++) {
            signed char sink = *sinks.at(k);
            if (m_mixer->m_entries[sink - 1].m_resource == -1 && m_mixer->m_entries[sink - 1].m_12 == -1) {
                m_mixer->m_entries[sink - 1].m_12 = conn;
                m_mixer->m_entries[sink - 1].m_16 = 3;
                if (t.isEnabled(64))
                    t.debug(msgDelayedFound, sink, connectionName(conn));
                found = 1;
                break;
            }
        }
    }
    if (!found)
        t.info(msgDelayedNoFree);
}

void CAudioTransitionHandler::setSourceActive(const int &conn)
{
    CHBTrace t(&traceTransition);
    if (t.isEnabled(64))
        t.debug(msgSetSourceActive, connectionName(conn));
    m_table->getSinkNumbers(conn, m_sinks);
    int found = 0;
    for (signed char j = 0; j < m_sinks.m_count; j++) {
        signed char sink = *m_sinks.at(j);
        int same = m_vector->sameTransition(m_mixer->m_entries[sink - 1].m_resource, conn);
        if (same == 1) {
            if (m_mixer->m_entries[sink - 1].m_12 == -1) {
                m_mixer->m_entries[sink - 1].m_12 = conn;
                m_mixer->m_entries[sink - 1].m_24 = same;
                m_mixer->m_entries[sink - 1].m_16 = same;
                t.info(msgActiveSource, sink);
            } else
                t.warning(msgActiveSinkUsed, sink);
            found = 1;
            break;
        }
    }
    if (found != 1) {
        CAudioTransitions &sinks = m_sinks;
        for (signed char k = 0; k < m_sinks.m_count; k++) {
            signed char sink = *sinks.at(k);
            if (m_mixer->m_entries[sink - 1].m_resource == -1 && m_mixer->m_entries[sink - 1].m_12 == -1) {
                m_mixer->m_entries[sink - 1].m_12 = conn;
                m_mixer->m_entries[sink - 1].m_16 = 1;
                if (t.isEnabled(64))
                    t.debug(msgActiveFound, sink, connectionName(conn));
                found = 1;
                break;
            }
        }
    }
    if (!found)
        for (signed char k = 0; k < m_sinks.m_count; k++) {
            signed char sink = *m_sinks.at(k);
            if (m_mixer->m_entries[sink - 1].m_16 != 1) {
                m_mixer->m_entries[sink - 1].m_12 = conn;
                m_mixer->m_entries[sink - 1].m_16 = 1;
                if (t.isEnabled(64))
                    t.debug(msgActiveChanged, sink, connectionName(conn));
                found = 1;
                break;
            }
        }
    if (!found)
        t.warning(msgActiveNoFree);
}
