/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CNdlFileJobC1EPKciiitx=0x08237960 _ZN11CNdlFileKeyC1EPKviiitx=0x08237404 */
#include "CNavTrace.h"
#include "CNdlFileKey.h"

extern const CNavTraceChannel *ndlLoadTrace __asm__("d_09a32a7c");
extern const char s_jobActive[] __asm__("s_0942622c");
extern const char s_startJob[] __asm__("s_0942624c");
extern const char s_newJob[] __asm__("s_094261ac");
extern const char s_load[] __asm__("s_0942637c");
extern const char s_loadFailed[] __asm__("s_09426398");
extern const char s_queueFile[] __asm__("s_09426138");

class CNdlMessageQueue;

extern const char s_initLoader[] __asm__("s_09426188");
extern const char s_queueName[] __asm__("s_09426198");
extern char messageStorage[480] __asm__("d_09befe00");

extern CNdlMessageQueue ndlMessages __asm__("d_09befdc4");
extern void *volatile cdmLoaderThread __asm__("d_09a32a80");

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");
int getMessageState(int type, int *state) __asm__("FUN_08e8bcc0");
int initMessageQueue(CNdlMessageQueue *queue, void *storage, unsigned int size, const char *name, int id,
                     void (*handler)()) __asm__("FUN_081fb630");
void initLoaderQueue() __asm__("FUN_082373b8");
int receiveMessage(CNdlMessageQueue *queue, void *data, int size, int *received) __asm__("FUN_081fbd2c");
int sendMessage(CNdlMessageQueue *queue, const void *data, int size) __asm__("FUN_081fc020");
int sleepMilliseconds(int milliseconds) __asm__("FUN_08e880d8");
void wakeLoader(void *thread) __asm__("FUN_082372a0");

class CNdlJobQueue {
public:
    int process() __asm__("FUN_082376d0");
    void start() __asm__("FUN_082375dc");
    int load(const void *key, int position, int time, int callback, unsigned short type, long long size)
        __asm__("FUN_08237458");


private:
    int m_value;
    int m_header[5];
    int m_position;
    int m_priority;
    void *m_listener;
    unsigned short m_type;
    long long m_size;
    int m_reserved;
    int m_currentPriority;
    volatile int m_isActive;
    volatile int m_errorCount;
    char m_buffer[0x11200];
    char *m_start;
    int m_offset;
};

void initLoaderQueue()
{
    navTrace(ndlTrace, s_initLoader);
    int result = initMessageQueue(&ndlMessages, messageStorage, sizeof(messageStorage), s_queueName, 0, 0);
    if (result) return;
}

int CNdlJobQueue::process()
{
    if (m_isActive) {
        navTrace(*ndlLoadTrace, s_jobActive);
        return 2;
    }
    int state;
    int result = getMessageState(7, &state);
    if (result == 2 || result == 3)
        assertFailed(0, s_queueFile, 221);
    int received;
    if (receiveMessage(&ndlMessages, m_header, 48, &received) || !received)
        return 1;
    m_isActive = 1;
    navTrace(*ndlLoadTrace, s_startJob);
    m_currentPriority = m_priority;
    start();
    return 0;
}

int CNdlJobQueue::load(const void *key, int position, int time, int callback, unsigned short type, long long size)
{
    int isLoaded = 0;
    if (!size)
        size = position;
    CNdlFileKey file(key, position, time, callback, type, size);
    if (file.isValid()) {
        navTrace(*ndlLoadTrace, s_newJob);
        if (!sendMessage(&ndlMessages, &file, sizeof(file))) {
            while (!cdmLoaderThread)
                sleepMilliseconds(10);
            wakeLoader(cdmLoaderThread);
            isLoaded = 1;
        }
    }
    return isLoaded;
}

class CNdlFileLoader {
public:
    int load(const char *path, int position, int time, int callback, unsigned short type, long long size)
        __asm__("FUN_08237a40");
};

class CNdlFileJob {
public:
    CNdlFileJob(const char *path, int position, int time, int callback, unsigned short type, long long size);

    int isValid() __asm__("FUN_08237290");

private:
    int m_values[12];
};

int CNdlFileLoader::load(const char *path, int position, int time, int callback, unsigned short type, long long size)
{
    int isLoaded = 0;
    if (!size)
        size = position;
    CNdlFileJob file(path, position, time, callback, type, size);
    if (file.isValid()) {
        if (!sendMessage(&ndlMessages, &file, sizeof(file))) {
            while (!cdmLoaderThread)
                sleepMilliseconds(10);
            wakeLoader(cdmLoaderThread);
            isLoaded = 1;
        }
        navTrace(ndlTrace, s_load, path, position, time);
    }
    if (!isLoaded)
        navTrace(ndlErrorTrace, s_loadFailed, path, position, time);
    return isLoaded;
}
