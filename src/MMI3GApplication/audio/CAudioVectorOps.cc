/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCAudioVector __asm__("d_09cd9544");
extern const char msgStaticRemoved[] __asm__("s_094e0a64");
extern const char msgStaticNotFound[] __asm__("s_094e0a88");
extern const char msgVectorRemoved[] __asm__("s_094e0ab0");
extern const char msgStaticAdded[] __asm__("s_094e0eb8");
extern const char msgStaticStill[] __asm__("s_094e0ef4");
extern const char msgAddInvalid[] __asm__("s_094e13a0");
extern const unsigned audioChannelCount __asm__("d_094990e4");
extern const char msgInitVector[] __asm__("s_094e0e84");
extern const char msgDumpVector[] __asm__("s_094e06c0");
extern const char msgDumpEntry[] __asm__("s_094e06d8");
extern const char msgDumpStatic[] __asm__("s_094e06e0");
extern const char msgDumpEnd[] __asm__("s_094e06fc");
extern const CHBTraceInfo traceStatus __asm__("d_09cd9538");
extern const char msgFadedIn[] __asm__("s_094e08dc");
extern const char msgFadedInInvalid[] __asm__("s_094e0900");
extern const char msgStatusError[] __asm__("s_094e0bdc");
extern const char msgStatusErrorInvalid[] __asm__("s_094e0c0c");
void traceErrorf(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079a2c");
extern const char msgReject[] __asm__("s_094e0b34");
extern const char msgRejectInvalid[] __asm__("s_094e0b70");
extern const char msgRejectNotFound[] __asm__("s_094e0ba4");
extern const char msgVerify[] __asm__("s_094e0f30");
extern const char msgVerifyInvalid[] __asm__("s_094e0f5c");
extern const char msgVerifyAdded[] __asm__("s_094e0f98");
extern const char msgVerifyDefault[] __asm__("s_094e0fdc");
void traceNoticef(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");
extern const char msgCleanupStart[] __asm__("s_094e0e4c");
extern const char msgCleanupDone[] __asm__("s_094e0e68");
extern const char msgDelay[] __asm__("s_094e0cb0");
extern const char msgDelayInvalid[] __asm__("s_094e0cd0");
extern const char msgStop[] __asm__("s_094e0d0c");
extern const char msgStopOnVector[] __asm__("s_094e0d2c");
extern const char msgStopInvalid[] __asm__("s_094e0d64");
extern const char msgVectorNotFound[] __asm__("s_094e0ad4");
extern const char msgStart[] __asm__("s_094e093c");
extern const char msgReqSource[] __asm__("s_094e13d4");
extern const char msgReqSourceInvalid[] __asm__("s_094e13f8");
extern const char msgReqSourceRevoked[] __asm__("s_094e142c");
extern const char msgAddPrioInvalid[] __asm__("s_094e1220");
extern const char msgAddPrio[] __asm__("s_094e1270");
extern const char msgAddStill[] __asm__("s_094e12ac");
extern const char msgAddPrioOf[] __asm__("s_094e12f8");
extern const char msgAddSamePrio[] __asm__("s_094e1330");
extern const char msgAddAt[] __asm__("s_094e1364");
extern const char msgFadeIn[] __asm__("s_094e0d9c");
extern const char msgFadeInBlack[] __asm__("s_094e0dc0");
extern const char msgFadeInInvalid[] __asm__("s_094e0e10");
extern const char msgStartInvalid[] __asm__("s_094e095c");
extern const char msgStartFadingIn[] __asm__("s_094e0990");
extern const char msgStartActive[] __asm__("s_094e09c4");
extern const char msgStartReleased[] __asm__("s_094e09f4");
extern const char msgStartRejected[] __asm__("s_094e0a28");
extern const char msgRegSink[] __asm__("s_094e1040");
extern const char msgRegNew[] __asm__("s_094e1070");
extern const char msgRegKnown[] __asm__("s_094e10ac");
extern const char msgRegSinkBadState[] __asm__("s_094e10e4");
extern const char msgRegSource[] __asm__("s_094e112c");
extern const char msgRegSourceNew[] __asm__("s_094e115c");
extern const char msgRegSourceKnown[] __asm__("s_094e1198");
extern const char msgRegSourceBadState[] __asm__("s_094e11d4");

const char *connectionName(const int &connection) __asm__("FUN_0837627c");

struct CAudioVectorEntry {
    unsigned state;
    int m_4;
    int m_8[6];
};

class CAudioConnList {
public:
    int find(const int &conn) __asm__("FUN_08080b28");
    void remove(const int &conn) __asm__("FUN_08080bb8");
    void add(const int &conn) __asm__("FUN_0806dfe8");
    void removeRange(int first, int last) __asm__("FUN_08080b58");
    const int &at(int index) __asm__("FUN_08073230");
    void insert(int index, int n, const int *values) __asm__("FUN_0806dee8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CAudioSourceList {
public:
    int isActive(const int &conn) __asm__("FUN_08380944");
    void update() __asm__("FUN_0838092c");
    void connect(const int &conn, const char &a, const char &b, const char &c, const char &d, const char &e, const char &f) __asm__("FUN_083807d4");
    void refuse(const int &conn, const char &kind, const char &reason) __asm__("FUN_083807e4");
};

class CAudioTable {
public:
    int getKind(unsigned index) __asm__("FUN_0837d5d4");
    unsigned char getPriority(unsigned index) __asm__("FUN_0837d1e0");
    int isBlocked(const int &index) __asm__("FUN_0837d600");
    int isBlackSource(unsigned index) __asm__("FUN_0837d37c");
    int getStaticFlag(unsigned index) __asm__("FUN_0837d2f4");
    int getDefaultSource(const int &index) __asm__("FUN_0837d408");
};

class CAudioVector {
public:
    int deleteFromStaticVector(const int &conn) __asm__("FUN_0837e9c8");
    int deleteFromAudioVector(const int &conn) __asm__("FUN_0837ea8c");
    void dump() __asm__("FUN_0837e284");
    int addToStaticVector(const int &conn) __asm__("FUN_0837f7e0");
    int addToAudioVector(const int &conn) __asm__("FUN_0837fd3c");
    int addToVector(const int &conn) __asm__("FUN_0837feec");
    void initAudioVector() __asm__("FUN_0837f714");
    void process() __asm__("FUN_0837e3a4");
    void sendStatusToSC(const int &conn, const int &status) __asm__("FUN_0837e670");
    int deleteFromVector(const int &conn) __asm__("FUN_0837eb58");
    void reject(const int &conn, const char &kind, const char &reason) __asm__("FUN_0837e5e4");
    void StatusFadedIn(const int &conn) __asm__("FUN_0837e728");
    void ResourceReject(const int &conn) __asm__("FUN_0837ebe4");
    int verifyStaticConnection(const int &conn) __asm__("FUN_0837f89c");
    void StatusStop(const int &conn) __asm__("FUN_0837f1bc");
    void StatusDelay(const int &conn) __asm__("FUN_0837f060");
    void cleanup() __asm__("FUN_0837f5e0");
    void StatusStart(const int &conn) __asm__("FUN_0837e840");
    void RequestSource(const int &conn) __asm__("FUN_0837ff78");
    void RequestFadeIn(const int &conn) __asm__("FUN_0837f3a4");
    void StatusError(const int &conn, const int &error) __asm__("FUN_0837eda0");
    int RegisterSink(const int &conn, const unsigned char &a, const unsigned char &b, const unsigned char &c) __asm__("FUN_0837f98c");
    int RegisterSource(const int &conn, const unsigned char &a, const unsigned char &b, const unsigned char &c) __asm__("FUN_0837fb64");

private:
    CAudioVectorEntry *m_data;
    CAudioConnList m_vector;
    CAudioConnList m_static;
    int m_36;
    int m_foreground;
    int m_conn;
    int m_mode;
    CAudioSourceList *m_sources;
    CAudioTable *m_table;
};

int CAudioVector::deleteFromStaticVector(const int &conn)
{
    CHBTrace t(&traceCAudioVector);
    int ok = 0;
    if (m_static.find(conn) != -1) {
        m_static.remove(conn);
        ok = 1;
        if (t.isEnabled(64))
            t.debug(msgStaticRemoved, connectionName(conn));
    } else if (t.isEnabled(64))
        t.debug(msgStaticNotFound, connectionName(conn));
    dump();
    return ok;
}

int CAudioVector::deleteFromAudioVector(const int &conn)
{
    CHBTrace t(&traceCAudioVector);
    int ok = 0;
    m_data[conn].m_4 = 0;
    if (m_vector.find(conn) != -1) {
        m_vector.remove(conn);
        ok = 1;
        if (t.isEnabled(64))
            t.debug(msgVectorRemoved, connectionName(conn));
    } else if (t.isEnabled(64))
        t.debug(msgVectorNotFound, connectionName(conn));
    dump();
    return ok;
}

int CAudioVector::addToStaticVector(const int &conn)
{
    CHBTrace t(&traceCAudioVector);
    if (m_static.find(conn) == -1) {
        m_static.add(conn);
        if (t.isEnabled(64))
            t.debug(msgStaticAdded, connectionName(conn));
    } else if (t.isEnabled(64))
        t.debug(msgStaticStill, connectionName(conn));
    dump();
    return 1;
}

int CAudioVector::addToVector(const int &conn)
{
    CHBTrace t(&traceCAudioVector);
    int ok = 0;
    if (audioChannelCount > (unsigned)conn) {
        if (m_table->getKind(conn) == 1)
            ok = addToStaticVector(conn);
        else
            ok = addToAudioVector(conn);
    } else
        t.info(msgAddInvalid);
    return ok;
}

void CAudioVector::dump()
{
    unsigned char i = 0;
    CHBTrace t(&traceCAudioVector);
    t.info(msgDumpVector);
    for (; i < m_vector.count(); i++)
        if (t.isEnabled(64))
            t.debug(msgDumpEntry, i, connectionName(m_vector.at(i)));
    t.info(msgDumpStatic);
    for (i = 0; i < m_static.count(); i++)
        if (t.isEnabled(64))
            t.debug(msgDumpEntry, i, connectionName(m_static.at(i)));
    t.info(msgDumpEnd);
}

void CAudioVector::initAudioVector()
{
    CHBTrace t(&traceCAudioVector);
    t.info(msgInitVector);
    dump();
    while (m_vector.count() > 0)
        m_vector.removeRange(0, 0);
    while (m_static.count() > 0)
        m_static.removeRange(0, 0);
    for (unsigned i = 0; i < audioChannelCount; i++) {
        m_data[i].state = 0;
        m_data[i].m_4 = 0;
    }
    dump();
    m_foreground = -1;
    m_conn = -1;
    m_mode = 0;
    process();
}

void CAudioVector::StatusFadedIn(const int &conn)
{
    CHBTrace t(&traceStatus);
    if (t.isEnabled(64))
        t.debug(msgFadedIn, connectionName(conn));
    if (audioChannelCount > (unsigned)conn) {
        switch (m_data[conn].state) {
        case 4:
            m_data[conn].state = 8;
            sendStatusToSC(conn, 3);
            break;
        case 5:
            m_data[conn].state = 8;
            sendStatusToSC(conn, 3);
            break;
        case 6:
            m_data[conn].state = 8;
            sendStatusToSC(conn, 3);
            break;
        case 7:
            m_data[conn].state = 8;
            sendStatusToSC(conn, 3);
            break;
        }
    } else
        t.error(msgFadedInInvalid);
}

void CAudioVector::StatusError(const int &conn, const int &error)
{
    CHBTrace t(&traceStatus);
    if (t.isEnabled(2))
        traceErrorf(&t, msgStatusError, connectionName(conn), error);
    deleteFromVector(conn);
    if (audioChannelCount > (unsigned)conn) {
        if (m_data[conn].state > 3) {
            m_data[conn].state = 3;
            reject(conn, 32, error);
        }
    } else
        t.error(msgStatusErrorInvalid);
}

void CAudioVector::ResourceReject(const int &conn)
{
    CHBTrace t(&traceStatus);
    if (t.isEnabled(64))
        t.debug(msgReject, connectionName(conn));
    if (!(audioChannelCount > (unsigned)conn)) {
        t.error(msgRejectInvalid);
        return;
    }
    if (!deleteFromVector(conn) && !deleteFromStaticVector(conn) && t.isEnabled(32))
        traceNoticef(&t, msgRejectNotFound, connectionName(conn));
    switch (m_data[conn].state) {
    case 4:
        m_data[conn].state = 3;
        reject(conn, 32, 3);
        break;
    case 5:
        m_data[conn].state = 3;
        reject(conn, 32, 3);
        break;
    case 6:
        m_data[conn].state = 3;
        reject(conn, 32, 3);
        break;
    case 7:
        m_data[conn].state = 10;
        break;
    case 8:
        m_data[conn].state = 10;
        break;
    case 9:
        if (!m_sources->isActive(conn)) {
            m_data[conn].state = 3;
            sendStatusToSC(conn, 4);
        }
        break;
    }
    process();
}

int CAudioVector::verifyStaticConnection(const int &conn)
{
    CHBTrace t(&traceStatus);
    if (t.isEnabled(64))
        t.debug(msgVerify, connectionName(conn));
    int ok = 0;
    if (!(audioChannelCount > (unsigned)conn)) {
        t.error(msgVerifyInvalid);
        return 0;
    }
    if (m_data[conn].state == 3 && m_table->getStaticFlag(conn) == 1) {
        if (m_table->getDefaultSource(conn) == conn) {
            t.info(msgVerifyAdded);
            addToStaticVector(conn);
            ok = 1;
        } else
            t.info(msgVerifyDefault);
    }
    return ok;
}

void CAudioVector::cleanup()
{
    CHBTrace t(&traceCAudioVector);
    t.info(msgCleanupStart);
    for (unsigned i = 0; i < audioChannelCount; i++) {
        if (m_36 == 0) {
            if (m_data[i].state > 3)
                reject(i, 32, 4);
        } else {
            if (m_data[i].m_4 == 0) {
                if (m_data[i].state > 3) {
                    deleteFromVector(i);
                    StatusStop(i);
                }
            } else if (m_data[i].m_4 == 2) {
                deleteFromVector(i);
                if (!m_sources->isActive(i))
                    StatusStop(i);
            } else if (m_data[i].m_4 == 3) {
                if (m_data[i].state == 4)
                    StatusDelay(i);
            }
        }
    }
    t.info(msgCleanupDone);
}

void CAudioVector::StatusDelay(const int &conn)
{
    CHBTrace t(&traceStatus);
    if (t.isEnabled(64))
        t.debug(msgDelay, connectionName(conn));
    if (audioChannelCount > (unsigned)conn) {
        switch (m_data[conn].state) {
        case 4:
            m_data[conn].state = 6;
            sendStatusToSC(conn, 1);
            break;
        case 5:
            m_data[conn].state = 6;
            sendStatusToSC(conn, 1);
            break;
        case 7:
            m_data[conn].state = 6;
            sendStatusToSC(conn, 1);
            break;
        case 8:
            m_data[conn].state = 6;
            sendStatusToSC(conn, 1);
            break;
        case 10:
            m_data[conn].state = 3;
            deleteFromVector(conn);
            reject(conn, 32, 3);
            break;
        }
    } else
        t.error(msgDelayInvalid);
}

void CAudioVector::StatusStop(const int &conn)
{
    CHBTrace t(&traceStatus);
    if (audioChannelCount > (unsigned)conn) {
        if (m_data[conn].m_4 == 3)
            StatusDelay(conn);
        else {
            if (t.isEnabled(64))
                t.debug(msgStop, connectionName(conn));
            if (m_vector.find(conn) != -1) {
                if (t.isEnabled(32))
                    traceNoticef(&t, msgStopOnVector, connectionName(conn));
            } else {
                switch (m_data[conn].state) {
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
                    m_data[conn].state = 3;
                    sendStatusToSC(conn, 4);
                    break;
                case 8:
                    m_data[conn].state = 3;
                    sendStatusToSC(conn, 4);
                    break;
                case 9:
                    m_data[conn].state = 3;
                    sendStatusToSC(conn, 4);
                    break;
                case 10:
                    m_data[conn].state = 3;
                    reject(conn, 32, 3);
                    break;
                }
            }
        }
    } else
        t.error(msgStopInvalid);
}

void CAudioVector::StatusStart(const int &conn)
{
    CHBTrace t(&traceStatus);
    if (t.isEnabled(64))
        t.debug(msgStart, connectionName(conn));
    if (audioChannelCount <= (unsigned)conn) {
        t.error(msgStartInvalid);
        return;
    }
    {
        switch (m_data[conn].state) {
        case 4:
            m_data[conn].state = 5;
            sendStatusToSC(conn, 0);
            break;
        case 5:
            break;
        case 6:
            m_data[conn].state = 5;
            sendStatusToSC(conn, 0);
            break;
        case 7:
            if (t.isEnabled(2))
                traceErrorf(&t, msgStartFadingIn, connectionName(conn));
            break;
        case 8:
            if (t.isEnabled(32))
                traceNoticef(&t, msgStartActive, connectionName(conn));
            break;
        case 9:
            if (t.isEnabled(32))
                traceNoticef(&t, msgStartReleased, connectionName(conn));
            break;
        case 10:
            if (t.isEnabled(32))
                traceNoticef(&t, msgStartRejected, connectionName(conn));
            break;
        }
    }
}

void CAudioVector::RequestFadeIn(const int &conn)
{
    CHBTrace t(&traceStatus);
    if (t.isEnabled(64))
        t.debug(msgFadeIn, connectionName(conn));
    if (audioChannelCount > (unsigned)conn) {
        if (m_table->isBlackSource(conn) == 1 || m_table->getKind(conn) == 1) {
            t.error(msgFadeInBlack);
            deleteFromVector(conn);
            m_data[conn].state = 3;
            reject(conn, 32, 2);
        } else {
            switch (m_data[conn].state) {
            case 0:
            case 1:
            case 2:
            case 3:
                deleteFromVector(conn);
                reject(conn, 32, 2);
                break;
            case 4:
                m_data[conn].state = 3;
                deleteFromVector(conn);
                reject(conn, 32, 2);
                break;
            case 5:
                m_data[conn].state = 7;
                break;
            case 6:
                m_data[conn].state = 6;
                sendStatusToSC(conn, 1);
                break;
            case 7:
                m_data[conn].state = 7;
                break;
            case 8:
                m_data[conn].state = 8;
                sendStatusToSC(conn, 3);
                break;
            case 9:
                m_data[conn].state = 9;
                deleteFromVector(conn);
                reject(conn, 32, 2);
                break;
            case 10:
                m_data[conn].state = 3;
                deleteFromVector(conn);
                reject(conn, 32, 3);
                break;
            }
        }
    } else
        t.error(msgFadeInInvalid);
    process();
}

int CAudioVector::addToAudioVector(const int &conn)
{
    CHBTrace t(&traceCAudioVector);
    unsigned char i = 0;
    int other = -1;
    unsigned char n = m_vector.count();
    unsigned char prio = m_table->getPriority(conn);
    if (prio == 0xff) {
        if (t.isEnabled(64))
            t.debug(msgAddPrioInvalid, connectionName(conn));
        return 0;
    }
    if (t.isEnabled(64))
        t.debug(msgAddPrio, connectionName(conn), prio);
    if (m_vector.find(conn) != -1) {
        t.info(msgAddStill);
        m_vector.remove(conn);
        n = m_vector.count();
    }
    for (; i < n; i++) {
        other = m_vector.at(i);
        unsigned char p = m_table->getPriority(other);
        if (t.isEnabled(64))
            t.debug(msgAddPrioOf, connectionName(other), p);
        if (prio < p)
            break;
        if (prio == p) {
            if (t.isEnabled(64))
                t.debug(msgAddSamePrio, connectionName(other));
            break;
        }
    }
    m_vector.insert(i, 1, &conn);
    if (t.isEnabled(64))
        t.debug(msgAddAt, connectionName(conn), i);
    dump();
    return 1;
}

void CAudioVector::RequestSource(const int &conn)
{
    CHBTrace t(&traceStatus);
    if (t.isEnabled(64))
        t.debug(msgReqSource, connectionName(conn));
    if (audioChannelCount <= (unsigned)conn) {
        t.error(msgReqSourceInvalid);
        return;
    }
    addToVector(conn);
    switch (m_data[conn].state) {
    case 0:
    case 1:
    case 2:
        if (m_table->isBlocked(conn)) {
            deleteFromVector(conn);
            reject(conn, 32, 1);
        } else
            m_data[conn].state = 4;
        break;
    case 3:
        m_data[conn].state = 4;
        break;
    case 4:
        break;
    case 5:
        sendStatusToSC(conn, 0);
        break;
    case 6:
        sendStatusToSC(conn, 1);
        break;
    case 7:
        break;
    case 8:
        m_sources->update();
        sendStatusToSC(conn, 3);
        break;
    case 9:
        m_data[conn].state = 4;
        break;
    case 10:
        deleteFromVector(conn);
        t.error(msgReqSourceRevoked);
        break;
    }
    process();
}

int CAudioVector::RegisterSink(const int &conn, const unsigned char &a, const unsigned char &b, const unsigned char &c)
{
    CHBTrace t(&traceStatus);
    if (t.isEnabled(64))
        t.debug(msgRegSink, connectionName(conn), a, b, c);
    int ok = 0;
    bool valid = false;
    if (audioChannelCount > (unsigned)conn) {
        switch (m_data[conn].state) {
        case 0:
            t.info(msgRegNew);
            m_data[conn].state = 1;
            valid = true;
            break;
        case 2:
            t.info(msgRegKnown);
            m_data[conn].state = 3;
            valid = true;
            break;
        case 1:
            t.info(msgRegNew);
            valid = true;
            break;
        case 3:
            t.info(msgRegKnown);
            valid = true;
            break;
        default:
            if (t.isEnabled(2))
                traceErrorf(&t, msgRegSinkBadState, connectionName(conn));
            break;
        }
    }
    if (valid) {
        m_data[conn].m_8[3] = a;
        m_data[conn].m_8[4] = b;
        m_data[conn].m_8[5] = c;
        m_sources->connect(conn, m_data[conn].m_8[0], m_data[conn].m_8[1], m_data[conn].m_8[2], m_data[conn].m_8[3],
                           m_data[conn].m_8[4], m_data[conn].m_8[5]);
        ok = verifyStaticConnection(conn);
    } else {
        m_sources->refuse(conn, 32, 2);
    }
    return ok;
}

int CAudioVector::RegisterSource(const int &conn, const unsigned char &a, const unsigned char &b, const unsigned char &c)
{
    CHBTrace t(&traceStatus);
    if (t.isEnabled(64))
        t.debug(msgRegSource, connectionName(conn), a, b, c);
    int ok = 0;
    bool valid = false;
    if (audioChannelCount > (unsigned)conn) {
        switch (m_data[conn].state) {
        case 0:
            t.info(msgRegSourceNew);
            m_data[conn].state = 2;
            valid = true;
            break;
        case 2:
            t.info(msgRegSourceNew);
            valid = true;
            break;
        case 1:
            t.info(msgRegSourceKnown);
            m_data[conn].state = 3;
            valid = true;
            break;
        case 3:
            t.info(msgRegSourceKnown);
            valid = true;
            break;
        default:
            if (t.isEnabled(2))
                traceErrorf(&t, msgRegSourceBadState, connectionName(conn));
            break;
        }
    }
    if (valid) {
        m_data[conn].m_8[0] = a;
        m_data[conn].m_8[1] = b;
        m_data[conn].m_8[2] = c;
        m_sources->connect(conn, m_data[conn].m_8[0], m_data[conn].m_8[1], m_data[conn].m_8[2], m_data[conn].m_8[3],
                           m_data[conn].m_8[4], m_data[conn].m_8[5]);
        ok = verifyStaticConnection(conn);
    } else {
        m_sources->refuse(conn, 32, 2);
    }
    return ok;
}
