/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioManager __asm__("d_09cd9550");
extern const unsigned audioChannelCount __asm__("d_094990e4");
extern const char msgFadedOut[] __asm__("s_094e1608");

bool audioMapEntry(const unsigned &index, int &connection, int &source, int &sink) __asm__("FUN_08381ea0");

class CAudioVector {
public:
    int registerSink(const int &connection, const unsigned char &fblock, const unsigned char &instance,
                     const unsigned char &channels) __asm__("FUN_0837f98c");
    int registerSource(const int &connection, const unsigned char &fblock, const unsigned char &instance,
                       const unsigned char &channels) __asm__("FUN_0837fb64");
};

class CAudioTransitionHandler {
public:
    void startNewTransition() __asm__("FUN_083874ac");
};

class AudioManager {
public:
    void registerSource(int device, unsigned char fblock, unsigned char instance, unsigned char channels)
        __asm__("FUN_08380634");
    void registerSink(int device, unsigned char fblock, unsigned char instance, unsigned char channels)
        __asm__("FUN_083806c8");
    void sendStatusRequest(int connection, const int &status) __asm__("FUN_08380800");
    void sendClientStart(int connection) __asm__("FUN_0838d6a4");
    void sendClientStop(int connection) __asm__("FUN_0838d70c");
    void sendClientPause(int connection) __asm__("FUN_0838d774");
    void sendClientSetAudible(int connection) __asm__("FUN_0838d7dc");

private:
    int m_0[4];
    CAudioVector *m_vector;
    int m_20[3];
    CAudioTransitionHandler *m_transitions;
};

void AudioManager::registerSource(int device, unsigned char fblock, unsigned char instance, unsigned char channels)
{
    unsigned index = 0;
    int connection;
    int source;
    int sink;
    while (audioMapEntry(index, connection, source, sink)) {
        if (device == source && connection < (int)audioChannelCount &&
            m_vector->registerSource(connection, fblock, instance, channels))
            m_transitions->startNewTransition();
        index++;
    }
}

void AudioManager::registerSink(int device, unsigned char fblock, unsigned char instance, unsigned char channels)
{
    unsigned index = 0;
    int connection;
    int source;
    int sink;
    while (audioMapEntry(index, connection, source, sink)) {
        if (device == sink && audioChannelCount > (unsigned)connection &&
            m_vector->registerSink(connection, fblock, instance, channels))
            m_transitions->startNewTransition();
        index++;
    }
}

void AudioManager::sendStatusRequest(int connection, const int &status)
{
    CHBTrace trace(&traceAudioManager);
    switch (status) {
    case 0:
        sendClientStart(connection);
        break;
    case 1:
        sendClientPause(connection);
        break;
    case 3:
        sendClientSetAudible(connection);
        break;
    case 2:
    case 4:
        sendClientStop(connection);
        break;
    case 5:
        trace.error(msgFadedOut);
        break;
    }
}
