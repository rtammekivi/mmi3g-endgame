/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "../hb/CHBTrace.h"

extern const CHBTraceInfo traceAudioManager __asm__("d_09cd9674");
extern const CHBTraceInfo traceRequest __asm__("d_09cd9680");
extern const CHBTraceInfo traceError __asm__("d_09cd965c");
extern const CHBTraceInfo traceGet __asm__("d_09cd9668");
extern const char msgStartInvalid[] __asm__("s_094e6f40");
extern const char msgStopInvalid[] __asm__("s_094e6f70");
extern const char msgPauseInvalid[] __asm__("s_094e6fa0");
extern const char msgAudibleInvalid[] __asm__("s_094e6fd0");
extern const char msgErrorInvalid[] __asm__("s_094e7008");
extern const char textNoSource[] __asm__("s_094e6bc0");
extern const char textNoSink[] __asm__("s_094e6bc8");
extern const char msgErrorLog[] __asm__("s_094e6bd0");
extern const char msgUnavailable[] __asm__("s_094e6c00");
extern const char msgGet[] __asm__("s_094e6c18");
extern const char msgRequest[] __asm__("s_094e6c48");
extern const char msgRevert[] __asm__("s_094e6ee0");
extern const char nameSendRegistrationError[] __asm__("s_094e6d70");
extern const char name_setBass[] __asm__("s_094e6dc4");
extern const char name_setTreble[] __asm__("s_094e6dcc");
extern const char name_setBalance[] __asm__("s_094e6dd8");
extern const char name_setFader[] __asm__("s_094e6de4");
extern const char name_setSurroundMode[] __asm__("s_094e6df0");
extern const char name_addBass[] __asm__("s_094e6e28");
extern const char name_addTreble[] __asm__("s_094e6e30");
extern const char name_addBalance[] __asm__("s_094e6e3c");
extern const char name_addFader[] __asm__("s_094e6e48");
extern const char name_sendVolume[] __asm__("s_094e6e54");
extern const char name_sendBass[] __asm__("s_094e6e6c");
extern const char name_sendTreble[] __asm__("s_094e6e80");
extern const char name_sendBalance[] __asm__("s_094e6e98");
extern const char name_sendSurroundMode[] __asm__("s_094e6ebc");

const char *sourceText(int id) __asm__("FUN_083816d8");
const char *sinkText(int id) __asm__("FUN_08381cb0");

class CAudioClient {
public:
    void start(int src, int sink) __asm__("FUN_0838b364");
    void stop(int src, int sink) __asm__("FUN_0838b408");
    void pause(int src, int sink) __asm__("FUN_0838b4ac");
    void setAudible(int src, int sink) __asm__("FUN_0838b550");
    void error(int src, int sink, int info) __asm__("FUN_0838b5f4");
    void volume(int src, int sink, int value) __asm__("FUN_0838b89c");
    void balance(int src, int sink, int value) __asm__("FUN_0838b944");
    void fader(int src, int sink, int value) __asm__("FUN_0838b9ec");
    void bass(int src, int sink, int value) __asm__("FUN_0838ba94");
    void treble(int src, int sink, int value) __asm__("FUN_0838bb3c");
    void surround(int src, int sink, int value) __asm__("FUN_0838bbe4");
};

class CAudioMapper {
public:
    virtual int vf0();
    virtual int lookup(int id, int *src, int *sink);
    int names(int id, const char **srcName, const char **sinkName) __asm__("FUN_0838c928");
};

const char *errorText(int code) __asm__("FUN_0838c8c0");
void logError(const char *name, CAudioMapper *mapper, int id, int err, int info) __asm__("FUN_0838c984");
void logUnavailable(const char *name, CAudioMapper *mapper, int id) __asm__("FUN_0838ca0c");
void logGet(const char *name, CAudioMapper *mapper, int id) __asm__("FUN_0838ca7c");
void logRequest(const char *name, CAudioMapper *mapper, int id, int value, int flag) __asm__("FUN_0838caec");

class CGAudioManagerBase {
public:
    void sendClientStart(int id) __asm__("FUN_0838d6a4");
    void sendClientStop(int id) __asm__("FUN_0838d70c");
    void sendClientPause(int id) __asm__("FUN_0838d774");
    void sendClientSetAudible(int id) __asm__("FUN_0838d7dc");
    void sendClientError(int id, int info) __asm__("FUN_0838d844");
    void sendRegistrationError(int id, int err, int info) __asm__("FUN_0838cf84");
    void revertToFactorySettings(int src, int sink) __asm__("FUN_0838d5fc");
    void setBass(int id, int value) __asm__("FUN_0838d03c");
    void setTreble(int id, int value) __asm__("FUN_0838d068");
    void setBalance(int id, int value) __asm__("FUN_0838d094");
    void setFader(int id, int value) __asm__("FUN_0838d0c0");
    void setSurroundMode(int id, int value) __asm__("FUN_0838d0ec");
    void addBass(int id, int value) __asm__("FUN_0838d18c");
    void addTreble(int id, int value) __asm__("FUN_0838d1b8");
    void addBalance(int id, int value) __asm__("FUN_0838d1e4");
    void addFader(int id, int value) __asm__("FUN_0838d210");
    void sendVolume(int id, int value) __asm__("FUN_0838d23c");
    void sendBass(int id, int value) __asm__("FUN_0838d2dc");
    void sendTreble(int id, int value) __asm__("FUN_0838d37c");
    void sendBalance(int id, int value) __asm__("FUN_0838d41c");
    void sendFader(int id, int value) __asm__("FUN_0838d4bc");
    void sendSurroundMode(int id, int value) __asm__("FUN_0838d55c");

private:
    int m_0;
    CAudioClient *m_client;
    CAudioMapper *m_mapper;
};

int CAudioMapper::names(int id, const char **srcName, const char **sinkName)
{
    int src, sink;
    if (!lookup(id, &src, &sink)) {
        *srcName = textNoSource;
        *sinkName = textNoSink;
        return 0;
    }
    *srcName = sourceText(src);
    *sinkName = sinkText(sink);
    return 1;
}

void logError(const char *name, CAudioMapper *mapper, int id, int err, int info)
{
    CHBTrace trace(&traceError);
    const char *srcName, *sinkName;
    mapper->names(id, &srcName, &sinkName);
    trace.error(msgErrorLog, name, srcName, sinkName, errorText(err), err, info);
}

void logUnavailable(const char *name, CAudioMapper *mapper, int id)
{
    CHBTrace trace(&traceRequest);
    const char *srcName, *sinkName;
    mapper->names(id, &srcName, &sinkName);
    trace.error(msgUnavailable, name, srcName, sinkName);
}

void logGet(const char *name, CAudioMapper *mapper, int id)
{
    CHBTrace trace(&traceGet);
    const char *srcName, *sinkName;
    mapper->names(id, &srcName, &sinkName);
    trace.error(msgGet, name, srcName, sinkName);
}

void logRequest(const char *name, CAudioMapper *mapper, int id, int value, int flag)
{
    CHBTrace trace(&traceRequest);
    const char *srcName, *sinkName;
    if (mapper->names(id, &srcName, &sinkName)) {
        if (flag)
            trace.info(msgRequest, name, srcName, sinkName, value);
    } else {
        trace.error(msgRequest, name, srcName, sinkName, value);
    }
}

void CGAudioManagerBase::sendRegistrationError(int id, int err, int info)
{
    logError(nameSendRegistrationError, m_mapper, id, err, info);
}

void CGAudioManagerBase::setBass(int id, int value)
{
    logRequest(name_setBass, m_mapper, id, value, 1);
}

void CGAudioManagerBase::setTreble(int id, int value)
{
    logRequest(name_setTreble, m_mapper, id, value, 1);
}

void CGAudioManagerBase::setBalance(int id, int value)
{
    logRequest(name_setBalance, m_mapper, id, value, 1);
}

void CGAudioManagerBase::setFader(int id, int value)
{
    logRequest(name_setFader, m_mapper, id, value, 1);
}

void CGAudioManagerBase::setSurroundMode(int id, int value)
{
    logRequest(name_setSurroundMode, m_mapper, id, value, 1);
}

void CGAudioManagerBase::addBass(int id, int value)
{
    logRequest(name_addBass, m_mapper, id, value, 1);
}

void CGAudioManagerBase::addTreble(int id, int value)
{
    logRequest(name_addTreble, m_mapper, id, value, 1);
}

void CGAudioManagerBase::addBalance(int id, int value)
{
    logRequest(name_addBalance, m_mapper, id, value, 1);
}

void CGAudioManagerBase::addFader(int id, int value)
{
    logRequest(name_addFader, m_mapper, id, value, 1);
}

void CGAudioManagerBase::sendVolume(int id, int value)
{
    logRequest(name_sendVolume, m_mapper, id, value, 0);
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink) && m_client)
        m_client->volume(src, sink, (unsigned char)value);
}

void CGAudioManagerBase::sendBass(int id, int value)
{
    logRequest(name_sendBass, m_mapper, id, value, 0);
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink) && m_client)
        m_client->bass(src, sink, (signed char)value);
}

void CGAudioManagerBase::sendTreble(int id, int value)
{
    logRequest(name_sendTreble, m_mapper, id, value, 0);
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink) && m_client)
        m_client->treble(src, sink, (signed char)value);
}

void CGAudioManagerBase::sendBalance(int id, int value)
{
    logRequest(name_sendBalance, m_mapper, id, value, 0);
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink) && m_client)
        m_client->balance(src, sink, (signed char)value);
}

void CGAudioManagerBase::sendFader(int id, int value)
{
    logRequest(name_sendBass, m_mapper, id, value, 0);
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink) && m_client)
        m_client->fader(src, sink, (signed char)value);
}

void CGAudioManagerBase::sendSurroundMode(int id, int value)
{
    logRequest(name_sendSurroundMode, m_mapper, id, value, 0);
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink) && m_client)
        m_client->surround(src, sink, value);
}

void CGAudioManagerBase::sendClientStart(int id)
{
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink)) {
        m_client->start(src, sink);
    } else {
        CHBTrace trace(&traceAudioManager);
        trace.error(msgStartInvalid);
    }
}

void CGAudioManagerBase::sendClientStop(int id)
{
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink)) {
        m_client->stop(src, sink);
    } else {
        CHBTrace trace(&traceAudioManager);
        trace.error(msgStopInvalid);
    }
}

void CGAudioManagerBase::sendClientPause(int id)
{
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink)) {
        m_client->pause(src, sink);
    } else {
        CHBTrace trace(&traceAudioManager);
        trace.error(msgPauseInvalid);
    }
}

void CGAudioManagerBase::sendClientSetAudible(int id)
{
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink)) {
        m_client->setAudible(src, sink);
    } else {
        CHBTrace trace(&traceAudioManager);
        trace.error(msgAudibleInvalid);
    }
}

void CGAudioManagerBase::sendClientError(int id, int info)
{
    int src, sink;
    if (m_mapper->lookup(id, &src, &sink)) {
        m_client->error(src, sink, info);
    } else {
        CHBTrace trace(&traceAudioManager);
        trace.error(msgErrorInvalid);
    }
}

void CGAudioManagerBase::revertToFactorySettings(int src, int sink)
{
    CHBTrace trace(&traceRequest);
    trace.error(msgRevert, sourceText(src), sinkText(sink));
}
