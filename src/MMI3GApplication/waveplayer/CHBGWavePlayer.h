#ifndef CHBGWAVEPLAYER_H
#define CHBGWAVEPLAYER_H

#pragma interface

#include "CWaveSetUp.h"
#include "CHBString.h"

enum { PLAY_SILENCE, PLAY_ONCE, PLAY_LOOP_BEGIN, PLAY_LOOP_BODY, PLAY_LOOP_END, PLAY_END, PLAY_INIT };
enum { INDEX_SYNTHESIZER = 255 };

class CHBMutex {
public:
    CHBMutex(int count, int shared);
    ~CHBMutex();
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0;
    int m_4;
};

enum { STREAM_CLOSED, STREAM_FILL, STREAM_MEMORY, STREAM_BUFFER, STREAM_FILE };

class CHBSampleSource {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned read(void *buffer, unsigned size);
};

class CHBSampleSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned write(const void *buffer, unsigned size);
};

class CHBSampleBuffer : public CHBSampleSource, public CHBSampleSink {
public:
    unsigned get(void *buffer, unsigned size) { return read(buffer, size); }
    unsigned put(const void *buffer, unsigned size) { return write(buffer, size); }

private:
    int m_8[2];
};

class CHBWaveStream {
public:
    CHBWaveStream();
    virtual ~CHBWaveStream();
    void rewind() __asm__("FUN_0854ede8");
    unsigned fill(unsigned value, unsigned size) __asm__("FUN_0854b900");
    unsigned read(void *buffer, unsigned size) __asm__("FUN_0854ed2c");
    unsigned write(const void *buffer, unsigned size) __asm__("FUN_0854ee1c");
    void setSize(int size) { m_size = size; }
    void clear()
    {
        m_position = 0;
        m_writePos = 0;
        rewind();
    }
    int isWritable() const { return m_kind == STREAM_BUFFER || m_kind == STREAM_CLOSED; }
    static int fits(unsigned count, unsigned size) { return count != 0 && size >= count; }

    CHBSampleBuffer m_buffer;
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
    virtual CHBString resource();
    virtual int instanceId();
    virtual int v4();
    virtual int openFile(int index);
    virtual int isContinuous(int index);
    virtual int openLoopBegin(int index);
    virtual int openLoopBody(int index);
    virtual int openLoopEnd(int index);
    virtual unsigned voices();
    virtual int defaultSamplerate();
    virtual int samplerate(int index);
    virtual CHBString threadName();
    virtual int fragments();
    virtual int buffers();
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
    SWaveLimits();
    virtual ~SWaveLimits();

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
};

struct SWaveThreadId {
    SWaveThreadId(int id, int serial) : m_id(id), m_serial(serial) {}
    SWaveThreadId(const SWaveThreadId &other) : m_id(other.m_id), m_serial(other.m_serial) {}
    bool operator==(const SWaveThreadId &other) const
    {
        bool equal = false;
        if (m_id == other.m_id && m_serial == other.m_serial)
            equal = true;
        return equal;
    }
    bool operator!=(const SWaveThreadId &other) const { return !(*this == other); }
    SWaveThreadId &operator=(const SWaveThreadId &other)
    {
        m_id = other.m_id;
        m_serial = other.m_serial;
        return *this;
    }

    int m_id;
    int m_serial;
};

extern const SWaveThreadId noThread __asm__("d_09d0ad54");

class CWavePlayEvent {
public:
    CWavePlayEvent(int kind, const SWaveThreadId &threadId, unsigned char instanceId);
    CWavePlayEvent(const CWavePlayEvent &other);
    int kind() const { return m_kind; }
    int instanceId() const { return m_instanceId; }
    void send() __asm__("FUN_0854dfa0");

private:
    int m_kind;
    SWaveThreadId m_threadId;
    unsigned char m_instanceId;
};

class CHBWPLJobData {
public:
    CHBWPLJobData();
    virtual ~CHBWPLJobData();
    CHBWaveStream *getSoundData() __asm__("FUN_0854bbf0");
    void setSoundData(CHBWaveStream *stream) { m_soundData = stream; }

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

class CHBByteList {
public:
    CHBByteList();
    ~CHBByteList();

private:
    unsigned char *m_data;
    int m_count;
    int m_capacity;
    unsigned char m_default;
};

class CHBWavePlayerBase {
public:
    CHBWavePlayerBase();
    virtual ~CHBWavePlayerBase();
};

class CHBGWavePlayer : public CHBWavePlayerBase {
public:
    CHBGWavePlayer(CWaveSetUp *setUp, CHBWaveConfig *config);
    virtual ~CHBGWavePlayer();
    virtual void v2();
    virtual void v3();
    virtual void stop();
    virtual void v5();
    virtual void v6();
    virtual void setUp(const CWaveSetUp &setUp) __asm__("FUN_0854d7d8");
    virtual void setUp(CWaveSynthesizer &synthesizer) __asm__("FUN_0854d900");
    virtual int validate(CWaveSetUp &setUp) __asm__("FUN_0854dda8");
    virtual int validate(const CWaveSynthesizer &synthesizer);
    virtual void v11();
    virtual bool deallocate() __asm__("FUN_0854c0f0");

    void fadeIn(short *buffer, unsigned size) __asm__("FUN_0854ba98");
    void fadeOut(short *buffer, unsigned size) __asm__("FUN_0854bb40");
    int findTag(int fd, const char *tag) __asm__("FUN_0854bdd0");
    int checkHdr(int fd) __asm__("FUN_0854bef4");
    int validateData(const SWaveFormat &format) __asm__("FUN_0854bfe0");
    void *initHWDevice(const int &card, const int &device) __asm__("FUN_0854c068");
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
    int computeFragSize(int maxSize) __asm__("FUN_0854d110");
    bool initDevice(int samplerate, int synthesizer) __asm__("FUN_0854d1f8");
    bool allocateDevice() __asm__("FUN_0854d758");
    bool isValidIndex(int index) __asm__("FUN_0854dd48");
    void abort() __asm__("FUN_0854dfc0");
    void hardwareFailed() __asm__("FUN_0854e0e4");
    void playFinished() __asm__("FUN_0854e0cc");
    void playAborted() __asm__("FUN_0854e0b4");
    bool isRetryPossible() __asm__("FUN_0854e0fc");
    int playLoop(CWaveSetUp &setUp) __asm__("FUN_0854e22c");
    int playRemainder() __asm__("FUN_0854e450");
    void cleanUpPlayEnd() __asm__("FUN_0854e560");
    void play(const SWaveThreadId &threadId) __asm__("FUN_0854e6a0");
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
    int m_continuous;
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
    int m_watchdogEnabled;
    int m_watchdogTimeout;
    char m_scratch;
    CHBByteList m_validIndices;
};

#endif
