/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const unsigned audioChannelCount __asm__("d_094990e4");
extern const CHBTraceInfo traceRelease __asm__("d_09cd9538");
extern const char msgRequestRelease[] __asm__("s_094e0c48");
extern const char msgReleaseInvalid[] __asm__("s_094e0c6c");
extern const char msgSendStatus[] __asm__("s_094e0870");
extern const CHBTraceInfo traceCAudioVector __asm__("d_09cd9544");
extern const char msgDeleteInvalid[] __asm__("s_094e0afc");
extern const char msgForeground[] __asm__("s_094e0714");
extern const char msgForegroundState[] __asm__("s_094e0750");
extern const char msgForegroundInvalid[] __asm__("s_094e0790");
extern const char msgMuted[] __asm__("s_094e07c8");
extern const char msgMode[] __asm__("s_094e080c");

const char *connectionName(const int &connection) __asm__("FUN_0837627c");
const char *statusName(const int &status) __asm__("FUN_08381604");

struct CAudioVectorEntry {
    int state;
    int m_4[7];
};

class CAudioSourceList {
public:
    int isActive(const int &conn) __asm__("FUN_08380944");
    void setStatus(const int &conn, const int &status) __asm__("FUN_08380800");
    void setForeground(const int &conn, const int &flag) __asm__("FUN_08380e28");
    void setMode(const int &conn, int mode, int extra) __asm__("FUN_0838d8b4");
};

class CAudioTable {
public:
    int isMuted(unsigned index) __asm__("FUN_0837d5a8");
    int getKind(unsigned index) __asm__("FUN_0837d5d4");
};

class CAudioVector {
public:
    int state(const int &conn) __asm__("FUN_0837dc20");
    void RequestRelease(const int &conn) __asm__("FUN_0837ee68");
    int deleteFromVector(const int &conn) __asm__("FUN_0837eb58");
    void sendStatusToSC(const int &conn, const int &status) __asm__("FUN_0837e670");
    int deleteKind1(const int &conn) __asm__("FUN_0837e9c8");
    int deleteOther(const int &conn) __asm__("FUN_0837ea8c");
    void demute(int conn) __asm__("FUN_0837dedc");
    void reject(const int &conn, const char &kind, const char &reason) __asm__("FUN_0837e5e4");
    void process() __asm__("FUN_0837e3a4");
    int at(const unsigned char &index) __asm__("FUN_0837e378");

private:
    CAudioVectorEntry *m_data;
    int m_count;
    int m_8[8];
    int m_foreground;
    int m_conn;
    int m_mode;
    CAudioSourceList *m_sources;
    CAudioTable *m_table;
};

int CAudioVector::state(const int &conn)
{
    if (audioChannelCount > (unsigned)conn)
        return m_data[conn].state;
    return 0;
}

void CAudioVector::RequestRelease(const int &conn)
{
    CHBTrace trace(&traceRelease);
    if (trace.isEnabled(64))
        trace.debug(msgRequestRelease, connectionName(conn));
    deleteFromVector(conn);
    if (audioChannelCount > (unsigned)conn) {
        switch (m_data[conn].state) {
        case 0:
        case 1:
        case 2:
            sendStatusToSC(conn, 4);
            break;
        case 3:
            m_data[conn].state = 3;
            sendStatusToSC(conn, 4);
            break;
        case 4:
            m_data[conn].state = 3;
            sendStatusToSC(conn, 4);
            break;
        case 5:
            m_data[conn].state = 3;
            sendStatusToSC(conn, 4);
            break;
        case 6:
            m_data[conn].state = 3;
            sendStatusToSC(conn, 4);
            break;
        case 7:
            m_data[conn].state = 9;
            break;
        case 8:
            m_data[conn].state = 9;
            break;
        case 9:
            if (!m_sources->isActive(conn)) {
                m_data[conn].state = 3;
                sendStatusToSC(conn, 4);
            }
            break;
        case 10:
            if (!m_sources->isActive(conn)) {
                m_data[conn].state = 3;
                sendStatusToSC(conn, 4);
            } else {
                m_data[conn].state = 9;
            }
            break;
        }
    } else {
        trace.error(msgReleaseInvalid, conn);
        reject(conn, 32, 5);
    }
    process();
}

void CAudioVector::sendStatusToSC(const int &conn, const int &status)
{
    CHBTrace trace(&traceRelease);
    if (trace.isEnabled(64)) {
        const char *name = connectionName(conn);
        trace.debug(msgSendStatus, name, statusName(status));
    }
    m_sources->setStatus(conn, status);
    process();
    if (status == 1 && m_table->isMuted(conn))
        demute(conn);
}

int CAudioVector::deleteFromVector(const int &conn)
{
    CHBTrace trace(&traceCAudioVector);
    int result = 0;
    if (audioChannelCount > (unsigned)conn) {
        if (m_table->getKind(conn) == 1)
            result = deleteKind1(conn);
        else
            result = deleteOther(conn);
    } else {
        trace.info(msgDeleteInvalid);
    }
    return result;
}

void CAudioVector::process()
{
    CHBTrace trace(&traceRelease);
    int conn = at(0);
    int mode = 0;
    if (conn != m_foreground) {
        if (audioChannelCount > (unsigned)conn) {
            switch (m_data[conn].state) {
            case 5:
            case 7:
            case 8:
                m_sources->setForeground(conn, 0);
                m_foreground = conn;
                if (trace.isEnabled(64))
                    trace.debug(msgForeground, connectionName(conn));
                break;
            default:
                if (trace.isEnabled(64))
                    trace.debug(msgForegroundState, connectionName(conn));
                break;
            }
        } else if (conn == -1) {
            m_foreground = conn;
            m_sources->setForeground(conn, 0);
            if (trace.isEnabled(64))
                trace.debug(msgForeground, connectionName(conn));
        } else {
            trace.error(msgForegroundInvalid);
        }
    }
    conn = -1;
    for (int i = 0; i < m_count; i++) {
        if (m_table->isMuted(at(i))) {
            conn = at(i);
            if (trace.isEnabled(64))
                trace.debug(msgMuted, connectionName(conn));
            switch (m_data[conn].state) {
            case 0:
            case 1:
            case 2:
                mode = 0;
                break;
            case 3:
                mode = 1;
                break;
            case 4:
                mode = 2;
                break;
            case 5:
                mode = 3;
                break;
            case 6:
                mode = 6;
                break;
            case 7:
                mode = 4;
                break;
            case 8:
                mode = 5;
                break;
            case 9:
            case 10:
                mode = 7;
                break;
            default:
                mode = 0;
                break;
            }
            break;
        }
    }
    if (conn != m_conn || mode != m_mode) {
        if (trace.isEnabled(64))
            trace.debug(msgMode, connectionName(conn));
        m_mode = mode;
        m_conn = conn;
        m_sources->setMode(conn, mode, 0);
    }
}
