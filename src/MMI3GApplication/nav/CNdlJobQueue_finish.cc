/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const CNavTraceChannel *ndlLoadTrace __asm__("d_09a32a7c");
extern const char s_queueFile[] __asm__("s_09426138");
extern const char s_jobFailed[] __asm__("s_09426264");
extern const char s_checkDatabase[] __asm__("s_0942628c");
extern const char s_unknownError[] __asm__("s_094262c4");
extern const char s_notAccepted[] __asm__("s_094262e8");
extern const char s_notified[] __asm__("s_09426310");
extern const char s_noJob[] __asm__("s_09426328");

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");
int getMessageState(int type, int *state) __asm__("FUN_08e8bcc0");
int getErrorCode(int error) __asm__("FUN_082375a8") __attribute__((const));

extern const char s_readError[] __asm__("s_09426200");

int readMessage(int type, const void *header, int position, void *data, int size, void *callback, void *context)
    __asm__("FUN_08e8bbd0");
int formatHeader(const void *header, char *text, int size) __asm__("FUN_08e8c1a8");
extern char loadFinished[] __asm__("FUN_0823792c");

class INdlLoadListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int onData(int type, const char *data, int size, long long position);
    virtual int onFinished(int type);
    virtual void onError(int type, int error);
};

class CNdlJobQueue {
public:
    void finishRead() __asm__("FUN_0823777c");
    void start() __asm__("FUN_082375dc");

private:
    int m_value;
    int m_header[5];
    int m_position;
    int m_priority;
    INdlLoadListener *m_listener;
    unsigned short m_type;
    long long m_size;
    int m_reserved;
    int m_currentPriority;
    volatile int m_isActive;
    int m_errorCount;
    char m_buffer[0x11200];
    char *m_start;
    int m_offset;
};

void CNdlJobQueue::finishRead()
{
    if (!m_isActive)
        assertFailed(0, s_queueFile, 306);
    int state;
    int result = getMessageState(7, &state);
    if (result == 5) {
        if (!state)
            assertFailed(0, s_queueFile, 313);
        navTrace(ndlErrorTrace, s_jobFailed, m_type, ++m_errorCount);
        navTrace(ndlErrorTrace, s_checkDatabase);
        m_listener->onError(m_type, getErrorCode(state));
        m_isActive = 0;
        return;
    }
    if (m_listener) {
        if (!m_start || !m_listener->onData(m_type, m_start + m_offset, m_priority, m_size)) {
            navTrace(ndlErrorTrace, s_unknownError);
            m_listener->onError(m_type, 5);
        }
        if (m_currentPriority) {
            m_position += m_priority;
            m_size += m_priority;
            start();
            return;
        }
        if (!m_listener->onFinished(m_type)) {
            navTrace(ndlErrorTrace, s_notAccepted);
            m_listener->onError(m_type, 5);
        }
        m_isActive = 0;
        navTrace(*ndlLoadTrace, s_notified);
        if (result == 2 || result == 3)
            assertFailed(0, s_queueFile, 359);
    } else {
        navTrace(ndlErrorTrace, s_noJob);
    }
}

void CNdlJobQueue::start()
{
    int position = m_position & -2048;
    m_offset = m_position - position;
    int maximum = ((m_offset + 0x10800) & -2048) - m_offset;
    int size = m_currentPriority;
    if (m_currentPriority > maximum) {
        size = maximum;
        m_currentPriority -= maximum;
    } else {
        m_currentPriority = 0;
    }
    m_priority = size;
    int length = (size + m_offset + 2047) & -2048;
    int error = readMessage(7, m_header, position, m_start, length, loadFinished, this);
    if (error) {
        char text[80];
        formatHeader(m_header, text, sizeof(text));
        text[sizeof(text) - 1] = 0;
        navTrace(ndlErrorTrace, s_readError, text, error);
        m_errorCount++;
        m_listener->onError(m_type, getErrorCode(error));
        m_isActive = 0;
    }
}
