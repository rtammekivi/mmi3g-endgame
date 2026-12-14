/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct CConn {
    int m_id;
};

const char *connectionName(const CConn &conn) __asm__("FUN_087e41e4");

class CCCBase {
public:
    virtual ~CCCBase();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();

    char m_4[104];
};

class CCCAudioManagement {
public:
    virtual ~CCCAudioManagement();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void stopConnection(const CConn &conn);
};

class CCCAudioManagement2 : public CCCAudioManagement {
public:
    virtual void pauseConnection(const CConn &conn);
    virtual void startConnection(const CConn &conn);
    virtual void errorConnection(const CConn &conn, const int &error);
};

class CCCOwner : public CCCBase, public CCCAudioManagement2 {
public:
    bool updateMixerControl(const CConn &conn, const signed char &mode, bool start) __asm__("FUN_087e86c4");
};

class CCCProxy {
public:
    void requestConnection(const int &sink, const int &source) __asm__("FUN_08390ab4");
    void releaseConnection(const int &sink, const int &source) __asm__("FUN_08390af4");
};

struct CChannelMapEntry {
    int m_id;
    int m_route;
    unsigned char m_variant;
    int m_12;
    int m_cluster;
};

struct CRouteEntry {
    int m_route;
    int m_output;
    int m_input;
};

struct CMuEntry {
    int m_id;
    int m_mu1;
    int m_mu2;
    int m_12;
};

extern CChannelMapEntry g_channelMap[] __asm__("d_09a3aa30");
extern CRouteEntry g_routes[] __asm__("d_09a39e9c");
extern CMuEntry g_muMap[] __asm__("d_09a39d7c");

bool clusterSameAmp(const CConn &input, const CConn &conn) __asm__("FUN_087f27e8");
bool clusterSameMu(const CConn &old, const signed char &input, const CConn &conn) __asm__("FUN_087f28d4");
bool clusterAmpPair(const CConn &conn, int &sink, int &source) __asm__("FUN_087f270c");
bool clusterFindConn(const int &source, const int &sink, CConn &conn) __asm__("FUN_087f2570");
bool clusterMuPair(const CConn &conn, const signed char &input, int &sink, int &source) __asm__("FUN_087f2774");

extern const char msgStartCluster[] __asm__("s_096355e0");
extern const char msgCurrentInputs[] __asm__("s_09635600");
extern const char msgInput1SameAmp[] __asm__("s_09635628");
extern const char msgInput2SameAmp[] __asm__("s_09635658");
extern const char msgNoInputFree[] __asm__("s_09635688");
extern const char msgInput1Free[] __asm__("s_096356b0");
extern const char msgInput2Free[] __asm__("s_096356c4");
extern const char msgSameMu[] __asm__("s_096356d8");
extern const char msgDifferentMu[] __asm__("s_096356ec");
extern const char msgReleaseOldMu[] __asm__("s_09635708");
extern const char msgBuildNewMu[] __asm__("s_09635728");
extern const char msgStopCluster[] __asm__("s_09635748");
extern const char msgInput1Active[] __asm__("s_09635764");
extern const char msgReleaseAmp[] __asm__("s_0963577c");
extern const char msgInput2Active[] __asm__("s_09635794");
extern const char msgClusterNotActive[] __asm__("s_096357ac");

const char *sourceName(int source) __asm__("FUN_083816d8");
const char *sinkName(int sink) __asm__("FUN_08381cb0");
extern const char msgStartClusterConn[] __asm__("s_096357e4");
extern const char msgSameMuInput1[] __asm__("s_09635818");
extern const char msgSameMuInput2[] __asm__("s_09635844");
extern const char msgDifferentMuCluster[] __asm__("s_09635870");
extern const char msgBuildNextAmp[] __asm__("s_096358ac");
extern const char msgSuccessInput1[] __asm__("s_096358c8");
extern const char msgSuccessInput2[] __asm__("s_09635900");
extern const char msgMixerError[] __asm__("s_09635938");
extern const char msgStopClusterConn[] __asm__("s_09635970");
extern const char msgResponseStop[] __asm__("s_096359a0");
extern const char msgStopInput1[] __asm__("s_096359c0");
extern const char msgStopInput2[] __asm__("s_096359cc");
extern const char msgAmpNotFound[] __asm__("s_096359d8");
extern const char msgUndefinedCluster[] __asm__("s_09635a04");
extern const char msgStopMixer[] __asm__("s_09635a28");
extern const char msgReleaseMu[] __asm__("s_09635a34");

extern const char msgErrorClusterConn[] __asm__("s_09635a48");
extern const char msgResponseError[] __asm__("s_09635a7c");

enum { TRACE_DEBUG = 64 };

class CPClusterConnection {
public:
    void requestConnection(const CConn &conn) __asm__("FUN_087ee188");
    void releaseConnection(const CConn &conn) __asm__("FUN_087ee400");
    void startClusterConnection(const int &source, const int &sink) __asm__("FUN_087ee528");
    void stopClusterConnection(const int &source, const int &sink) __asm__("FUN_087ee7e0");
    void errorClusterConnection(const int &source, const int &sink, const unsigned &error) __asm__("FUN_087eeab8");

    void *m_vptr;
    CCCProxy *m_proxy;
    CCCOwner *m_owner;
    CConn m_input1;
    CConn m_input2;
};

void CPClusterConnection::requestConnection(const CConn &conn)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb2e8);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgStartCluster, connectionName(conn));
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgCurrentInputs, connectionName(m_input1), connectionName(m_input2));
    if (conn.m_id == 0)
        return;
    signed char input;
    CConn old;
    int sink = -2;
    int source = -2;
    old.m_id = 0;
    input = 0;
    if (m_input1.m_id != 0 && clusterSameAmp(m_input1, conn)) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgInput1SameAmp, connectionName(m_input1));
        old = m_input1;
        m_input1 = conn;
        input = 1;
    } else if (m_input2.m_id != 0 && clusterSameAmp(m_input2, conn)) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgInput2SameAmp, connectionName(m_input1));
        old = m_input2;
        m_input2 = conn;
        input = 2;
    } else if (m_input1.m_id != 0 && m_input2.m_id != 0) {
        trace.info(msgNoInputFree);
        m_owner->stopConnection(conn);
        return;
    } else if (m_input1.m_id == 0) {
        trace.info(msgInput1Free);
        m_input1 = conn;
        input = 1;
    } else if (m_input2.m_id == 0) {
        trace.info(msgInput2Free);
        m_input2 = conn;
        input = 2;
    }
    if (old.m_id != 0) {
        if (clusterSameMu(old, input, conn)) {
            trace.info(msgSameMu);
            if (clusterAmpPair(conn, sink, source))
                m_proxy->requestConnection(sink, source);
            return;
        }
        trace.info(msgDifferentMu);
        if (clusterMuPair(old, input, sink, source)) {
            trace.info(msgReleaseOldMu);
            m_proxy->releaseConnection(sink, source);
        }
    }
    if (clusterMuPair(conn, input, sink, source)) {
        trace.info(msgBuildNewMu);
        m_proxy->requestConnection(sink, source);
    }
}

void CPClusterConnection::releaseConnection(const CConn &conn)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb2e8);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgStopCluster, connectionName(conn));
    if (conn.m_id == 0)
        return;
    int sink = -2;
    int source = -2;
    if (m_input1.m_id != 0 && m_input1.m_id == conn.m_id) {
        trace.info(msgInput1Active);
        if (clusterAmpPair(m_input1, sink, source)) {
            trace.info(msgReleaseAmp);
            m_proxy->releaseConnection(sink, source);
        }
    } else if (m_input2.m_id != 0 && m_input2.m_id == conn.m_id) {
        trace.info(msgInput2Active);
        if (clusterAmpPair(m_input2, sink, source)) {
            trace.info(msgReleaseAmp);
            m_proxy->releaseConnection(sink, source);
        }
    } else {
        trace.info(msgClusterNotActive);
        m_owner->stopConnection(conn);
    }
}

void CPClusterConnection::startClusterConnection(const int &source, const int &sink)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb2e8);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgStartClusterConn, sourceName(source), sinkName(sink));
    int a = -2;
    int b = -2;
    CConn conn;
    signed char input;
    conn.m_id = 0;
    switch (sink) {
    case 9:
    case 11: {
        signed char in1 = 1;
        int same1 = clusterMuPair(m_input1, in1, a, b) && a == source && b == sink;
        if (same1) {
            trace.info(msgSameMuInput1);
            conn = m_input1;
        } else {
            int same = clusterMuPair(m_input2, 2, a, b) && a == source && b == sink;
            if (same) {
                trace.info(msgSameMuInput2);
                conn = m_input2;
            } else {
                trace.info(msgDifferentMuCluster);
                return;
            }
        }
        if (conn.m_id != 0 && clusterAmpPair(conn, a, b)) {
            trace.info(msgBuildNextAmp);
            m_proxy->requestConnection(a, b);
        }
        break;
    }
    case 1: {
        input = 0;
        if (clusterAmpPair(m_input1, a, b) && a == source && b == sink) {
            trace.info(msgSuccessInput1);
            conn = m_input1;
            input = 1;
        } else if (clusterAmpPair(m_input2, a, b) && a == source && b == sink) {
            trace.info(msgSuccessInput2);
            conn = m_input2;
            input = 2;
        } else {
            trace.info(msgDifferentMuCluster);
            return;
        }
        if (m_owner->updateMixerControl(conn, input, true)) {
            m_owner->startConnection(conn);
        } else {
            trace.info(msgMixerError);
            m_owner->errorConnection(conn, 7);
            m_proxy->releaseConnection(a, b);
            if (clusterMuPair(conn, input, a, b))
                m_proxy->releaseConnection(a, b);
            if (conn.m_id == m_input1.m_id)
                m_input1.m_id = 0;
            else if (conn.m_id == m_input2.m_id)
                m_input2.m_id = 0;
        }
        break;
    }
    }
}

void CPClusterConnection::stopClusterConnection(const int &source, const int &sink)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb2e8);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgStopClusterConn, sourceName(source), sinkName(sink));
    int a = -2;
    int b = -2;
    CConn conn;
    signed char input;
    conn.m_id = 0;
    switch (sink) {
    case 9:
    case 11: {
        CConn &in = m_input1;
        signed char in1 = 1;
        int same1 = clusterMuPair(in, in1, a, b) && a == source && b == sink;
        if (same1) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgResponseStop, connectionName(m_input1));
            m_owner->stopConnection(m_input1);
            m_input1.m_id = 0;
        } else {
            int same = clusterMuPair(m_input2, 2, a, b) && a == source && b == sink;
            if (same) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(msgResponseStop, connectionName(m_input2));
                m_owner->stopConnection(m_input2);
                m_input2.m_id = 0;
            } else {
                trace.info(msgDifferentMuCluster);
            }
        }
        break;
    }
    case 1: {
        input = 0;
        if (clusterAmpPair(m_input1, a, b) && a == source && b == sink) {
            trace.info(msgStopInput1);
            conn = m_input1;
            input = 1;
        } else if (clusterAmpPair(m_input2, a, b) && a == source && b == sink) {
            trace.info(msgStopInput2);
            conn = m_input2;
            input = 2;
        } else {
            trace.info(msgAmpNotFound);
            if (clusterFindConn(source, sink, conn) && conn.m_id != 0) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(msgResponseStop, connectionName(conn));
                m_owner->stopConnection(conn);
            }
            return;
        }
        if (conn.m_id == 0) {
            trace.info(msgUndefinedCluster);
            return;
        }
        if (m_owner->updateMixerControl(conn, input, false))
            trace.info(msgStopMixer);
        if (clusterMuPair(conn, input, a, b)) {
            trace.info(msgReleaseMu);
            m_proxy->releaseConnection(a, b);
        }
        break;
    }
    }
}

void CPClusterConnection::errorClusterConnection(const int &source, const int &sink, const unsigned &error)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb2e8);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgErrorClusterConn, sourceName(source), sinkName(sink));
    int a = -2;
    int b = -2;
    CConn conn;
    signed char input;
    conn.m_id = 0;
    switch (sink) {
    case 9:
    case 11: {
        CConn &in = m_input1;
        signed char in1 = 1;
        int same1 = clusterMuPair(in, in1, a, b) && a == source && b == sink;
        if (same1) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgResponseError, connectionName(m_input1), error);
            m_owner->errorConnection(m_input1, error);
            m_input1.m_id = 0;
        } else {
            int same = clusterMuPair(m_input2, 2, a, b) && a == source && b == sink;
            if (same) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(msgResponseError, connectionName(m_input2), error);
                m_owner->errorConnection(m_input2, error);
                m_input2.m_id = 0;
            } else {
                trace.info(msgDifferentMuCluster);
            }
        }
        break;
    }
    case 1: {
        input = 0;
        if (clusterAmpPair(m_input1, a, b) && a == source && b == sink) {
            trace.info(msgStopInput1);
            conn = m_input1;
            m_input1.m_id = 0;
            input = 1;
        } else if (clusterAmpPair(m_input2, a, b) && a == source && b == sink) {
            trace.info(msgStopInput2);
            conn = m_input2;
            m_input2.m_id = 0;
            input = 2;
        } else {
            trace.info(msgAmpNotFound);
            if (clusterFindConn(source, sink, conn) && conn.m_id != 0) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(msgResponseError, connectionName(conn), error);
                m_owner->errorConnection(conn, error);
            }
            return;
        }
        if (m_owner->updateMixerControl(conn, input, false))
            trace.info(msgStopMixer);
        if (clusterMuPair(conn, input, a, b)) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgResponseError, connectionName(conn), error);
            m_owner->errorConnection(conn, error);
            m_proxy->releaseConnection(a, b);
        }
        break;
    }
    }
}

bool clusterSameAmp(const CConn &input, const CConn &conn)
{
    int a = -2;
    int b = -2;
    for (unsigned char i = 0; i < 167; i++) {
        const CChannelMapEntry &e = g_channelMap[i];
        if (e.m_id == input.m_id && e.m_cluster == 1 && e.m_variant == 2) {
            int route = e.m_route;
            for (unsigned char j = 0; j < 167; j++) {
                if (g_routes[j].m_route == route) {
                    a = g_routes[j].m_input;
                    break;
                }
            }
            break;
        }
    }
    for (unsigned char i = 0; i < 167; i++) {
        const CChannelMapEntry &e = g_channelMap[i];
        if (e.m_id == conn.m_id && e.m_cluster == 1 && e.m_variant == 2) {
            int route = e.m_route;
            for (unsigned char j = 0; j < 167; j++) {
                if (g_routes[j].m_route == route) {
                    b = g_routes[j].m_input;
                    break;
                }
            }
            break;
        }
    }
    return b == a;
}

bool clusterSameMu(const CConn &old, const signed char &input, const CConn &conn)
{
    int a = 0;
    int b = 0;
    if (input == 1) {
        for (unsigned char i = 0; i < 18; i++) {
            if (g_muMap[i].m_id == old.m_id) {
                a = g_muMap[i].m_mu1;
                break;
            }
        }
        for (unsigned char i = 0; i < 18; i++) {
            if (g_muMap[i].m_id == conn.m_id) {
                b = g_muMap[i].m_mu1;
                break;
            }
        }
    } else {
        for (unsigned char i = 0; i < 18; i++) {
            if (g_muMap[i].m_id == old.m_id) {
                a = g_muMap[i].m_mu2;
                break;
            }
        }
        for (unsigned char i = 0; i < 18; i++) {
            if (g_muMap[i].m_id == conn.m_id) {
                b = g_muMap[i].m_mu2;
                break;
            }
        }
    }
    return a == b;
}
