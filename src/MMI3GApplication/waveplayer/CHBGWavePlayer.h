#ifndef CHBGWAVEPLAYER_H
#define CHBGWAVEPLAYER_H

#pragma interface

#include "CWaveSetUp.h"

enum { PLAY_SILENCE, PLAY_ONCE, PLAY_LOOP_BEGIN, PLAY_LOOP_BODY, PLAY_LOOP_END, PLAY_END, PLAY_INIT };
enum { INDEX_SYNTHESIZER = 255 };

class CHBMutex {
public:
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0;
    int m_4;
};

class CHBWaveStream {
public:
    void rewind() __asm__("FUN_0854ede8");
    unsigned fill(unsigned char value, unsigned size) __asm__("FUN_0854b900");
    unsigned read(void *buffer, unsigned size) __asm__("FUN_0854ed2c");
    unsigned write(const void *buffer, unsigned size) __asm__("FUN_0854ee1c");
    void setSize(int size) { m_size = size; }
    void clear()
    {
        m_position = 0;
        m_writePos = 0;
        rewind();
    }

    int m_0;
    int m_4[4];
    int m_position;
    int m_seekOffset;
    int m_size;
    unsigned m_readPos;
    unsigned m_writePos;
    int m_kind;
    unsigned char m_fillValue;
    char *m_memory;
    int m_fd;
    int m_offset;
};

class CHBWaveConfig {
public:
    virtual int deviceCard();
    virtual int deviceNumber();
    virtual int v2();
    virtual int instanceId();
    virtual int v4();
    virtual int openFile(int index);
    virtual bool isContinuous(int index);
    virtual int openLoopBegin(int index);
    virtual int openLoopBody(int index);
    virtual int openLoopEnd(int index);
    virtual unsigned voices();
    virtual int defaultSamplerate();
    virtual int samplerate(int index);
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int watchdogEnabled();
    virtual int fragmentSize();
    virtual int fragmentCount();
};

struct SWaveFormat {
    int m_format;
    int m_channels;
    int m_samplerate;
    unsigned short m_blockAlign;
};

struct SWaveLimits {
    int m_0;
    int m_minRate;
    int m_maxRate;
    int m_samplerate;
    int m_minVoices;
    int m_maxVoices;
    int m_voices;
    int m_maxBufferSize;
    int m_minFragmentSize;
    int m_maxFragmentSize;
    int m_fragmentSize;
    int m_fragmentCount;
    int m_continuous;
};

struct SWaveThreadId {
    int m_id;
    int m_serial;
};

class CHBWPLJobData {
public:
    CHBWaveStream *getSoundData() __asm__("FUN_0854bbf0");
    void setSoundData(CHBWaveStream *stream) { m_soundData = stream; }

    int m_0;
    CHBWaveStream m_dummy;
    CHBWaveStream *m_soundData;
    unsigned m_state;
    unsigned m_previousState;
    int m_hasRepeatCount;
    int m_played;
    int m_total;
    int m_noPause;
    int m_filled;
    int m_repeats;
    int m_stopped;
    int m_synthesized;
    int m_continuous;
};

struct SWatchdog {
    int m_enabled;
    int m_timeout;
    char m_scratch;
};

class CHBGWavePlayer {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void stop();
    virtual void v5();
    virtual void v6();
    virtual void setUp(const CWaveSetUp &setUp);
    virtual void setUp(const CWaveSynthesizer &synthesizer);
    virtual int validate(const CWaveSetUp &setUp);
    virtual int validate(const CWaveSynthesizer &synthesizer);
    virtual void v11();
    virtual bool deallocate();

    void fadeIn(short *buffer, unsigned size) __asm__("FUN_0854ba98");
    void fadeOut(short *buffer, unsigned size) __asm__("FUN_0854bb40");
    int findTag(int fd, const char *tag) __asm__("FUN_0854bdd0");
    int checkHdr(int fd) __asm__("FUN_0854bef4");
    int validateData(const SWaveFormat &format) __asm__("FUN_0854bfe0");
    void *initHWDevice(const int &card, const int &device) __asm__("FUN_0854c068");
    bool deinitializeDevice() __asm__("FUN_0854c0f0");
    int getFile(int index) __asm__("FUN_0854c1d8");
    void getSetUp(CWaveSetUp &setUp) __asm__("FUN_0854c284");
    void synthesizer(short *buffer, int size, unsigned frequency, unsigned samplerate) __asm__("FUN_0854c2c4");
    void createSilence(unsigned short pauseTime) __asm__("FUN_0854c3e0");
    void initJobData(const CWaveSetUp &setUp) __asm__("FUN_0854c488");
    int fillStreamH(int fd, CHBWaveStream *stream) __asm__("FUN_0854c51c");
    int fillContinous(int index) __asm__("FUN_0854c6ec");
    int fillStream(int index, CHBWaveStream *stream) __asm__("FUN_0854c8bc");
    int loadSoundData(int index) __asm__("FUN_0854cb44");
    bool isPlayable(unsigned long long start, const CWaveSetUp &setUp) __asm__("FUN_0854cbac");
    void setSoundDataByState() __asm__("FUN_0854cc78");
    void changeState(CWaveSetUp &setUp) __asm__("FUN_0854cdd4");
    int computeNoOfFragments(int bufferSize) __asm__("FUN_0854d038");
    int fragmentSize() __asm__("FUN_0854d110");
    void clearThreadId() __asm__("FUN_0854b93c");
    bool needsData(const CWaveSetUp &setUp) __asm__("FUN_0854b9ac");

private:
    int m_flush;
    int m_abort;
    int m_finished;
    CWaveSetUp *m_setUp;
    CWaveSynthesizer m_synthesizer;
    void *m_pcm;
    void *m_mixer;
    int m_fragmentSize;
    int m_open;
    SWaveLimits m_limits;
    CHBMutex m_setUpMutex;
    CHBMutex m_deviceMutex;
    CHBMutex m_threadMutex;
    CHBWaveStream m_loopBegin;
    CHBWaveStream m_loopBody;
    CHBWaveStream m_loopEnd;
    CHBWaveConfig *m_config;
    CHBWaveStream m_silence;
    unsigned short m_silenceTime;
    CHBWaveStream m_once;
    unsigned char m_instanceId;
    SWaveThreadId m_threadId;
    short m_index;
    CHBWPLJobData m_job;
    char *m_buffer;
    unsigned m_bufferSize;
    SWatchdog m_watchdog;
};

#endif
