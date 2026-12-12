/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioManager __asm__("d_09cd9550");
extern unsigned audioChannelCount __asm__("d_094990e4");

class CAudioTable {
public:
    int isBlackSource(unsigned index) __asm__("FUN_0837d37c");
};

class CAudioVector {
public:
    int at(const unsigned char &index) __asm__("FUN_0837e378");
};

class CAudioMixer {
public:
    void incSetting(const int &conn, const int &mode, const short &value, const int &extra) __asm__("FUN_0837b558");
    void setSetting(const int &conn, const int &feature, const short &value) __asm__("FUN_0837b7c8");
};

const char *connectionName(const int &connection) __asm__("FUN_0837627c");
void traceErrorf(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079a2c");
extern const char msgInvalidAmpFeature[] __asm__("s_094e17ec");

class CStatusForwarder {
public:
    void sendStatusSetting(const int &id, const int &feature, const short &value) __asm__("FUN_08365580");
};

class AudioManager {
public:
    void requestMode3(const int &id, short value) __asm__("FUN_08380fbc");
    void requestMode4(const int &id, short value) __asm__("FUN_08380f88");
    void requestMode5(const int &id, short value) __asm__("FUN_08381024");
    void requestMode6(const int &id, short value) __asm__("FUN_08380ff0");
    void requestMode0(const int &id, short value, int extra) __asm__("FUN_08381058");
    void send(const int &id, const int &mode, const short &value, const int &extra) __asm__("FUN_08380eec");
    void setSetting(const int &id, const int &feature, const short &value) __asm__("FUN_0838124c");
    int foregroundConnection(int mode) __asm__("FUN_08380e70");
    void sendErrorSetting(const int &id, const int &feature, const unsigned char &code,
                          const unsigned char &kind) __asm__("FUN_08380cb0");
    void sendStatusSetting(const int &id, const int &feature, const short &value) __asm__("FUN_08380d10");
    void sendVolume(const int &id, short value) __asm__("FUN_0838d23c");
    void sendBass(const int &id, short value) __asm__("FUN_0838d2dc");
    void sendTreble(const int &id, short value) __asm__("FUN_0838d37c");
    void sendBalance(const int &id, short value) __asm__("FUN_0838d41c");
    void sendFader(const int &id, short value) __asm__("FUN_0838d4bc");

private:
    char m_0[12];
    CAudioTable *m_table;
    CAudioVector *m_vector;
    CAudioMixer *m_mixer;
    int m_24;
    CStatusForwarder *m_forwarder;
};

void AudioManager::requestMode3(const int &id, short value)
{
    send(id, 3, value, 0);
}

void AudioManager::requestMode4(const int &id, short value)
{
    send(id, 4, value, 0);
}

void AudioManager::requestMode5(const int &id, short value)
{
    send(id, 5, value, 0);
}

void AudioManager::requestMode6(const int &id, short value)
{
    send(id, 6, value, 0);
}

void AudioManager::requestMode0(const int &id, short value, int extra)
{
    send(id, 0, value, extra);
}

int AudioManager::foregroundConnection(int mode)
{
    CHBTrace trace(&traceAudioManager);
    int conn = -1;
    int black = 0;
    unsigned char index = 0;
    for (;;) {
        conn = m_vector->at(index);
        black = m_table->isBlackSource(conn);
        index++;
        if (conn == -1)
            break;
        if (!black)
            break;
    }
    if (black)
        conn = -1;
    return conn;
}

void AudioManager::send(const int &id, const int &mode, const short &value, const int &extra)
{
    int conn = id;
    if (conn == -2)
        conn = foregroundConnection(mode);
    if (audioChannelCount > conn && !m_table->isBlackSource(conn))
        m_mixer->incSetting(conn, mode, value, extra);
    else
        sendErrorSetting(id, mode, 7, 2);
}

void AudioManager::setSetting(const int &id, const int &feature, const short &value)
{
    int conn = id;
    if (conn == -2)
        conn = foregroundConnection(feature);
    if (audioChannelCount > conn && !m_table->isBlackSource(conn))
        m_mixer->setSetting(conn, feature, value);
    else
        sendErrorSetting(id, feature, 7, 2);
}

void AudioManager::sendStatusSetting(const int &id, const int &feature, const short &value)
{
    CHBTrace trace(&traceAudioManager);
    switch (feature) {
    case 0:
        sendVolume(id, value);
        break;
    case 5:
        sendBass(id, value);
        break;
    case 6:
        sendTreble(id, value);
        break;
    case 3:
        sendBalance(id, value);
        break;
    case 4:
        sendFader(id, value);
        break;
    case 1:
    case 2:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
    case 20:
    case 21:
    case 22:
    case 35:
        m_forwarder->sendStatusSetting(id, feature, value);
        break;
    default:
        if (trace.isEnabled(2))
            traceErrorf(&trace, msgInvalidAmpFeature, connectionName(id));
        break;
    }
}
